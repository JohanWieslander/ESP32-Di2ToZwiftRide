#pragma once

#include "ZwiftRideProtocol.h"

namespace ClickV2 {
enum Side : uint8_t { Left = 0, Right = 1 };

enum class FrameType : uint8_t { Buttons, Status, Challenge, Other };

inline FrameType frameType(const uint8_t* data, size_t length) {
  if (!data || !length) return FrameType::Other;
  if (data[0] == 0x23) return FrameType::Buttons;
  if (length >= 3 && data[0] == 0xff && data[2] == 0) {
    if (data[1] == 0x05) return FrameType::Status;
    if (data[1] == 0x03) return FrameType::Challenge;
  }
  return FrameType::Other;
}

inline bool sideFromManufacturer(const uint8_t* data, size_t length, Side& side) {
  if (length < 3 || data[0] != 0x4a || data[1] != 0x09) return false;
  if (data[2] == 0x0b) side = Left;
  else if (data[2] == 0x0a) side = Right;
  else return false;
  return true;
}

inline bool buttonState(const uint8_t* data, size_t length, Side side, uint32_t& pressed) {
  if (length < 2 || data[0] != 0x23) return false;
  uint32_t released;
  if (!ZwiftRide::getObjectId(data + 1, length - 1, released)) return false;
  const uint32_t mask = side == Left ? 0x010fU : 0x10f0U;
  pressed = ~released & mask;
  return true;
}

inline uint32_t combinedReleased(uint32_t di2Released, uint32_t left, uint32_t right) {
  return di2Released & ~(left | right);
}
}
