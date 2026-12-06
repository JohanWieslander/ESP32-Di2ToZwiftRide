#include <cassert>
#include <cstdint>
#include "../Di2ToZwiftRide/ClickV2Protocol.h"

int main() {
  ClickV2::Side side;
  const uint8_t left[] = {0x4a, 0x09, 0x0b};
  const uint8_t right[] = {0x4a, 0x09, 0x0a};
  const uint8_t other[] = {0x4a, 0x09, 0x07};
  assert(ClickV2::sideFromManufacturer(left, sizeof(left), side) && side == ClickV2::Left);
  assert(ClickV2::sideFromManufacturer(right, sizeof(right), side) && side == ClickV2::Right);
  assert(!ClickV2::sideFromManufacturer(left, 2, side));
  assert(!ClickV2::sideFromManufacturer(other, sizeof(other), side));

  uint32_t pressed = 42;
  const uint8_t idle[] = {0x23, 0x08, 0xff, 0xff, 0xff, 0xff, 0x0f};
  const uint8_t held[] = {0x23, 0x08, 0xee, 0xfd, 0xff, 0xff, 0x0f};
  const uint8_t truncated[] = {0x23, 0x08, 0x80};
  assert(ClickV2::buttonState(idle, sizeof(idle), ClickV2::Left, pressed) && pressed == 0);
  assert(ClickV2::buttonState(held, sizeof(held), ClickV2::Left, pressed) && pressed == 0x101);
  assert(ClickV2::buttonState(held, sizeof(held), ClickV2::Right, pressed) && pressed == 0x10);
  assert(!ClickV2::buttonState(truncated, sizeof(truncated), ClickV2::Left, pressed));
  const uint8_t status[] = {0xff, 0x05, 0x00, 0xfa, 0x05, 0x18};
  const uint8_t otherStatus[] = {0xff, 0x05, 0x00, 0xea, 0x05};
  const uint8_t challenge[] = {0xff, 0x03, 0x00, 0x0a};
  assert(ClickV2::frameType(status, sizeof(status)) == ClickV2::FrameType::Status);
  assert(ClickV2::frameType(otherStatus, sizeof(otherStatus)) == ClickV2::FrameType::Status);
  assert(ClickV2::frameType(challenge, sizeof(challenge)) == ClickV2::FrameType::Challenge);
  assert(ClickV2::frameType(status, 2) == ClickV2::FrameType::Other);
  assert(ClickV2::frameType(idle, sizeof(idle)) == ClickV2::FrameType::Buttons);

  const uint32_t shift = 1U << 8;
  assert(!(ClickV2::combinedReleased(~shift, shift, 0) & shift));
  assert(!(ClickV2::combinedReleased(~shift, 0, 0) & shift));
  assert(!(ClickV2::combinedReleased(UINT32_MAX, shift, 0) & shift));
  assert(ClickV2::combinedReleased(UINT32_MAX, 0, 0) & shift);
}
