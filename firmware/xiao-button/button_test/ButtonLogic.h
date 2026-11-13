// SPDX-License-Identifier: MIT
#pragma once
#include <stdint.h>

// No input queue. Every ready session needs a stable release before a press.
class ButtonLogic {
 public:
  static constexpr uint32_t debounceMs = 30;
  static constexpr uint32_t tapMs = 60;
  static constexpr uint32_t retryMs = 10;
  static constexpr uint16_t volumeUp = 0x00e9;

  template <typename Transport>
  void update(uint32_t now, bool down, bool ready, uint32_t session,
              Transport& transport) {
    if (!ready || !ready_ || session != session_) {
      // Subscription/encryption loss during a tap must terminate that link.
      if (active_ && session == session_) transport.disconnect();
      reset(now, down, ready, session);
      return;
    }

    if (down != candidate_) {
      candidate_ = down;
      candidateSince_ = now;
    }
    const bool stable = uint32_t(now - candidateSince_) >= debounceMs;

    if (active_ && uint32_t(now - pressedAt_) >= tapMs &&
        (attempts_ == 0 || uint32_t(now - retryAt_) >= retryMs)) {
      retryAt_ = now;
      if (transport.send(0)) {
        active_ = false;
      } else if (++attempts_ == 3) {
        transport.disconnect();
        reset(now, down, false, session);
        return;
      }
    }

    if (!stable) return;
    if (!candidate_) {
      if (!active_) armed_ = true;
    } else if (armed_ && !active_) {
      armed_ = false;
      if (transport.send(volumeUp)) {
        active_ = true;
        pressedAt_ = now;
        attempts_ = 0;
      } else {
        // A failed press is never retried or saved for a later connection.
        transport.disconnect();
        reset(now, down, false, session);
      }
    }
  }

 private:
  void reset(uint32_t now, bool down, bool ready, uint32_t session) {
    candidate_ = down;
    candidateSince_ = now;
    armed_ = active_ = false;
    ready_ = ready;
    session_ = session;
    attempts_ = 0;
  }
  bool candidate_ = false;
  bool armed_ = false;
  bool active_ = false;
  bool ready_ = false;
  uint8_t attempts_ = 0;
  uint32_t candidateSince_ = 0;
  uint32_t pressedAt_ = 0;
  uint32_t retryAt_ = 0;
  uint32_t session_ = 0;
};
