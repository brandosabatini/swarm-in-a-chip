#pragma once
#include <stdint.h>

namespace swarm {

// Small seeded RNG (xorshift32) so every run can be repeated exactly.
class Rng {
 public:
  explicit Rng(uint32_t seed) : state_(seed ? seed : 0x9E3779B9u) {}
  uint32_t next() {
    uint32_t x = state_;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    state_ = x;
    return x;
  }
  // Value in [0, n). n must be > 0.
  uint32_t below(uint32_t n) { return next() % n; }

 private:
  uint32_t state_;
};

}  // namespace swarm
