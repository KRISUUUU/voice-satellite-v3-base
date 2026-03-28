#include "led_renderer.h"
#include "esphome/core/color.h"
#include "esphome/components/light/addressable_light.h"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace voice_satellite {

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------

// Returns a 0.0–1.0 sine pulse value for the given period.
static float pulse(uint32_t now, uint32_t period_ms) {
  float t = static_cast<float>(now % period_ms) / static_cast<float>(period_ms);
  return (sinf(t * 2.0f * static_cast<float>(M_PI)) + 1.0f) / 2.0f;
}

// Creates a Color scaled by a brightness factor (0.0–1.0).
static esphome::Color scaled(uint8_t r, uint8_t g, uint8_t b, float brightness) {
  return esphome::Color(
      static_cast<uint8_t>(r * brightness),
      static_cast<uint8_t>(g * brightness),
      static_cast<uint8_t>(b * brightness));
}

// ---------------------------------------------------------------------------
// Main renderer
// ---------------------------------------------------------------------------

void render_leds(esphome::light::AddressableLight &it, int state_int, uint32_t now) {
  auto state = static_cast<VoiceState>(state_int);
  int n = it.size();

  // Clear all LEDs first
  for (int i = 0; i < n; i++) {
    it[i] = esphome::Color(0, 0, 0);
  }

  switch (state) {

    // --- BOOTING: spinning cyan dot with short trail (~1.2 s/rev) ---------
    case VoiceState::BOOTING: {
      int head = static_cast<int>((now / 100) % n);
      for (int i = 0; i < n; i++) {
        int dist = (head - i + n) % n;
        if (dist < 3) {
          float fade = 1.0f - static_cast<float>(dist) / 3.0f;
          it[i] = scaled(0, 200, 200, fade * 0.6f);
        }
      }
      break;
    }

    // --- DISCONNECTED: slow pulsing orange (all LEDs, 3 s period) ---------
    case VoiceState::DISCONNECTED: {
      float p = pulse(now, 3000);
      float brightness = 0.15f + 0.55f * p;
      for (int i = 0; i < n; i++) {
        it[i] = scaled(255, 120, 0, brightness);
      }
      break;
    }

    // --- IDLE: very subtle breathing green (4 s period) -------------------
    case VoiceState::IDLE: {
      float p = pulse(now, 4000);
      float brightness = 0.03f + 0.07f * p;
      for (int i = 0; i < n; i++) {
        it[i] = scaled(0, 180, 0, brightness);
      }
      break;
    }

    // --- LISTENING: bright blue ring with gentle pulse (1.5 s) ------------
    case VoiceState::LISTENING: {
      float p = pulse(now, 1500);
      float brightness = 0.6f + 0.4f * p;
      for (int i = 0; i < n; i++) {
        it[i] = scaled(0, 60, 255, brightness);
      }
      break;
    }

    // --- PROCESSING: fast spinning light-blue dot (~0.6 s/rev) ------------
    case VoiceState::PROCESSING: {
      int head = static_cast<int>((now / 50) % n);
      for (int i = 0; i < n; i++) {
        int dist = (head - i + n) % n;
        if (dist < 4) {
          float fade = 1.0f - static_cast<float>(dist) / 4.0f;
          it[i] = scaled(0, 120, 255, fade * 0.9f);
        }
      }
      break;
    }

    // --- RESPONDING: purple / magenta pulse (1.5 s) -----------------------
    case VoiceState::RESPONDING: {
      float p = pulse(now, 1500);
      float brightness = 0.5f + 0.5f * p;
      for (int i = 0; i < n; i++) {
        it[i] = scaled(180, 0, 255, brightness);
      }
      break;
    }

    // --- MUTED: solid dim red ---------------------------------------------
    case VoiceState::MUTED: {
      for (int i = 0; i < n; i++) {
        it[i] = scaled(255, 0, 0, 0.15f);
      }
      break;
    }

    // --- ERROR: flashing bright red (4 Hz) --------------------------------
    case VoiceState::ERROR: {
      bool on = ((now / 250) % 2) == 0;
      if (on) {
        for (int i = 0; i < n; i++) {
          it[i] = scaled(255, 0, 0, 0.9f);
        }
      }
      break;
    }

    // --- Fallback: dim white ----------------------------------------------
    default: {
      for (int i = 0; i < n; i++) {
        it[i] = scaled(255, 255, 255, 0.05f);
      }
      break;
    }
  }
}

}  // namespace voice_satellite
