#include "DeviceAuth.h"
#include <mbedtls/sha256.h>
#include <esp_random.h>

namespace {
  constexpr unsigned long CODE_VALID_MS = 2UL * 60 * 1000;
  constexpr unsigned long LOCKOUT_MS    = 5UL * 60 * 1000;
  constexpr const char*   KEY_TOKEN     = "tokenHash";

  using Guard = std::lock_guard<std::mutex>;

  String toHex(const uint8_t (&bytes)[32]) {
    char hex[65];
    for (size_t i = 0; i < sizeof(bytes); i++) snprintf(hex + 2 * i, 3, "%02x", bytes[i]);
    return String(hex);
  }

  String sha256Hex(const String& text) {
    uint8_t digest[32];
    mbedtls_sha256((const uint8_t*)text.c_str(), text.length(), digest, 0);
    return toHex(digest);
  }

  // Compare without an early exit so timing doesn't leak the matching prefix.
  bool constantTimeEquals(const String& first, const String& second) {
    if (first.length() != second.length()) return false;
    uint8_t difference = 0;
    for (size_t i = 0; i < first.length(); i++) difference |= first[i] ^ second[i];
    return difference == 0;
  }
}

bool DeviceAuth::begin() {
  if (!_prefs.begin("auth", false)) return false;
  if (_prefs.isKey(KEY_TOKEN)) _tokenHash = _prefs.getString(KEY_TOKEN);
  Serial.printf("[AUTH] %s\n", isPaired() ? "paired" : "not paired");
  return true;
}

bool DeviceAuth::isPaired() const {
  Guard lock(_mutex);
  return !_tokenHash.isEmpty();
}

DeviceAuth::PairingStatus DeviceAuth::pairingStatus() const {
  Guard lock(_mutex);
  PairingStatus status;
  status.active = codeActive();
  if (status.active && _revealed) status.code = _code;
  return status;
}

uint8_t DeviceAuth::attemptsLeft() const {
  Guard lock(_mutex);
  return MAX_FAILURES - _failures;
}

uint32_t DeviceAuth::retryAfterS() const {
  Guard lock(_mutex);
  return lockoutSecondsLeft();
}

bool DeviceAuth::codeActive() const {
  return !_code.isEmpty() && millis() - _codeSince < CODE_VALID_MS;
}

uint32_t DeviceAuth::lockoutSecondsLeft() const {
  if (!_locked) return 0;
  const unsigned long elapsed = millis() - _lockedSince;
  return elapsed >= LOCKOUT_MS ? 0 : (LOCKOUT_MS - elapsed + 999) / 1000;
}

uint32_t DeviceAuth::startPairing() {
  Guard lock(_mutex);
  if (lockoutSecondsLeft() > 0) return 0;
  _locked = false;

  char code[7];
  snprintf(code, sizeof(code), "%06lu", (unsigned long)(esp_random() % 1000000));
  _code      = code;
  _codeSince = millis();
  _revealed  = false;
  Serial.println("[AUTH] pairing requested: press the setup (BOOT) button to see the code");
  return CODE_VALID_MS / 1000;
}

void DeviceAuth::revealCode() {
  Guard lock(_mutex);
  if (!codeActive()) return;
  _revealed = true;
  Serial.printf("[AUTH] pairing code: %s\n", _code.c_str());
}

DeviceAuth::PairResult DeviceAuth::confirmPairing(const char* code, String& tokenOut) {
  Guard lock(_mutex);
  if (lockoutSecondsLeft() > 0) return PairResult::LockedOut;
  _locked = false;

  if (!codeActive() || _code != code) {
    if (++_failures < MAX_FAILURES) return PairResult::WrongCode;
    _failures    = 0;
    _locked      = true;
    _lockedSince = millis();
    _code        = "";
    Serial.println("[AUTH] too many wrong codes, pairing locked");
    return PairResult::LockedOut;
  }

  uint8_t random[32];
  esp_fill_random(random, sizeof(random));
  const String token = toHex(random);
  const String hash  = sha256Hex(token);
  if (_prefs.putString(KEY_TOKEN, hash) == 0) return PairResult::StorageError;

  _tokenHash = hash;
  _code      = "";
  _failures  = 0;
  Serial.println("[AUTH] paired");
  tokenOut = token;
  return PairResult::Ok;
}

bool DeviceAuth::verifyToken(const String& token) const {
  if (token.isEmpty()) return false;
  const String hash = sha256Hex(token);
  Guard lock(_mutex);
  return !_tokenHash.isEmpty() && constantTimeEquals(hash, _tokenHash);
}

bool DeviceAuth::unpair() {
  Guard lock(_mutex);
  if (!_tokenHash.isEmpty() && !_prefs.remove(KEY_TOKEN)) return false;
  _tokenHash = "";
  Serial.println("[AUTH] unpaired");
  return true;
}
