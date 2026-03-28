#pragma once

namespace voice_satellite {

// Central voice satellite state model.
// All state transitions must go through the set_voice_state script.
enum class VoiceState {
  BOOTING = 0,
  DISCONNECTED = 1,
  IDLE = 2,
  LISTENING = 3,
  PROCESSING = 4,
  RESPONDING = 5,
  MUTED = 6,
  ERROR = 7,
};

// Integer constants for convenient use in ESPHome YAML lambdas.
// These mirror the enum values above.
static constexpr int STATE_BOOTING      = 0;
static constexpr int STATE_DISCONNECTED = 1;
static constexpr int STATE_IDLE         = 2;
static constexpr int STATE_LISTENING    = 3;
static constexpr int STATE_PROCESSING   = 4;
static constexpr int STATE_RESPONDING   = 5;
static constexpr int STATE_MUTED        = 6;
static constexpr int STATE_ERROR        = 7;

// Returns human-readable name for a VoiceState value.
const char *to_string(VoiceState state);

}  // namespace voice_satellite
