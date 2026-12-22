#pragma once
#include <mutex>
#include <Preferences.h>
#include "../core/IComponent.h"

// Pairing and bearer-token auth for the HTTP API.
//
//  1. startPairing() makes a 6-digit code, valid for 2 minutes. It stays hidden until somebody
//     presses the setup button (revealCode()): only a person at the board can pair it.
//  2. confirmPairing(code) checks it and returns a random 256-bit token once.
//     Only the token's SHA-256 is kept in flash, so a flash dump can't reveal it.
//  3. Later requests send "Authorization: Bearer <token>", checked by verifyToken().
//  5 wrong codes lock pairing for 5 minutes.
//
// Used from loop() and from the web server task, hence the mutex.
class DeviceAuth : public IComponent {
public:
  enum class PairResult : uint8_t { Ok, WrongCode, LockedOut, StorageError };

  struct PairingStatus {
    bool   active = false;  // a code is waiting to be confirmed
    String code;            // empty until revealed
  };

  bool begin() override;
  const char* name() const override { return "Auth"; }

  bool          isPaired() const;
  PairingStatus pairingStatus() const;

  // Seconds the new code is valid. 0 while locked out, see retryAfterS().
  uint32_t   startPairing();
  void       revealCode();  // setup button; does nothing without an active code
  PairResult confirmPairing(const char* code, String& tokenOut);
  uint8_t    attemptsLeft() const;
  uint32_t   retryAfterS() const;  // 0 when not locked out

  bool verifyToken(const String& token) const;
  bool unpair();  // false when flash could not be written; the board is then still paired

private:
  static constexpr uint8_t MAX_FAILURES = 5;

  // Callers hold _mutex.
  bool     codeActive() const;
  uint32_t lockoutSecondsLeft() const;

  mutable std::mutex _mutex;

  Preferences   _prefs;
  String        _tokenHash;  // hex SHA-256 of the current token
  String        _code;       // current pairing code, empty when none
  bool          _revealed    = false;
  unsigned long _codeSince   = 0;
  unsigned long _lockedSince = 0;
  bool          _locked      = false;
  uint8_t       _failures    = 0;
};
