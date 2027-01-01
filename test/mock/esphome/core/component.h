// Minimale nep-ESPHome, alleen om de regeling op de pc te testen.
#pragma once
#include <cstdint>
#include <cstddef>
#include <algorithm>
namespace esphome {
extern uint32_t test_ms;
inline uint32_t millis() { return test_ms; }
template<typename T> T clamp(T v, T lo, T hi) { return std::min(std::max(v, lo), hi); }
namespace setup_priority { constexpr float DATA = 600.0f; }
struct PollingComponent {
  virtual ~PollingComponent() = default;
  virtual void setup() {}
  virtual void loop() {}
  virtual void update() {}
  virtual void dump_config() {}
  virtual float get_setup_priority() const { return 0; }
};
}
