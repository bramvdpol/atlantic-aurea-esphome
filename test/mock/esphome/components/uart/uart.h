#pragma once
#include <cstdint>
#include <cstddef>
namespace esphome { namespace uart {
struct UARTDevice {
  int available() { return 0; }
  bool read_byte(uint8_t *) { return false; }
  uint8_t read() { return 0; }
  void write_array(const uint8_t *, size_t) {}
  void write_byte(uint8_t) {}
  void flush() {}
  void check_uart_settings(uint32_t) {}
};
} }
