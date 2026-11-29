#pragma once
#include <stdint.h>

// Compile-time limits. Everything is allocated up front: no malloc/new at runtime.
namespace swarm {
constexpr uint8_t kMaxNodes = 16;
constexpr uint8_t kDefaultNodes = 8;
}  // namespace swarm
