#pragma once
#include <stdint.h>
#include "config.h"
#include "node.h"
#include "rng.h"

namespace swarm {

// The whole cluster. Fixed-size, no heap. Same code runs on the board and on desktop.
class Cluster {
 public:
  Cluster(uint8_t nodeCount, uint32_t seed);

  uint8_t size() const { return count_; }
  uint8_t aliveCount() const;
  bool hasMajority(uint8_t votes) const { return votes > count_ / 2; }

  Node& node(uint8_t i) { return nodes_[i]; }
  const Node& node(uint8_t i) const { return nodes_[i]; }

  void kill(uint8_t i) { nodes_[i].alive = false; }
  void revive(uint8_t i);

  // Placeholder election: lowest alive id wins if alive nodes form a majority.
  // Returns leader id, or -1 when there is no quorum.
  int8_t electLeader();
  int8_t leader() const { return leader_; }

  // One step of the simulation. TODO: tasks, strategies, moods.
  void tick();
  uint32_t ticks() const { return ticks_; }

 private:
  Node nodes_[kMaxNodes];
  uint8_t count_;
  int8_t leader_ = -1;
  uint8_t term_ = 0;
  uint32_t ticks_ = 0;
  Rng rng_;
};

}  // namespace swarm
