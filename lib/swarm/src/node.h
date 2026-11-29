#pragma once
#include <stdint.h>

namespace swarm {

enum class Strategy : uint8_t { TitForTat, Greedy, AlwaysHelp };
enum class Mood : uint8_t { Trusting, Suspicious, Greedy, Angry, Relieved };

// One virtual server. Kept small: it lives in a fixed array in RAM.
struct Node {
  uint8_t id = 0;
  bool alive = true;
  Strategy strategy = Strategy::TitForTat;
  Mood mood = Mood::Trusting;
  uint8_t term = 0;        // election term this node has seen
  int8_t leader = -1;      // id of the leader it follows, -1 if none
};

}  // namespace swarm
