#include "voice_state.h"

namespace voice_satellite {

const char *to_string(VoiceState state) {
  switch (state) {
    case VoiceState::BOOTING:
      return "BOOTING";
    case VoiceState::DISCONNECTED:
      return "DISCONNECTED";
    case VoiceState::IDLE:
      return "IDLE";
    case VoiceState::LISTENING:
      return "LISTENING";
    case VoiceState::PROCESSING:
      return "PROCESSING";
    case VoiceState::RESPONDING:
      return "RESPONDING";
    case VoiceState::MUTED:
      return "MUTED";
    case VoiceState::ERROR:
      return "ERROR";
    default:
      return "UNKNOWN";
  }
}

}  // namespace voice_satellite
