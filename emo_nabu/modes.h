#pragma once

#include <cstdint>

// AUTO lets main.yaml choose expressions randomly.
// Explicit values can be assigned by other project logic.
enum class FaceMode : uint8_t {
  AUTO = 0,
  NEUTRAL = 1,
  HAPPY = 2,
  SURPRISED = 3,
  SLEEPY = 4,
  CONFUSED = 5,
  WINK = 6,
};
