#pragma once

#include <cstdint>
#include "voice_state.h"

// Forward declarations — full definitions are in the .cpp via esphome headers.
namespace esphome {
class Color;
namespace light {
class AddressableLight;
}  // namespace light
}  // namespace esphome

namespace voice_satellite {

// Renders the LED ring animation for the current voice state.
// Called every ~30 ms from an ESPHome addressable_lambda effect.
//
// Parameters:
//   it        – reference to the addressable LED strip
//   state_int – current value of the current_voice_state global
//   now       – millis() timestamp for animation timing
void render_leds(esphome::light::AddressableLight &it, int state_int, uint32_t now);

}  // namespace voice_satellite
