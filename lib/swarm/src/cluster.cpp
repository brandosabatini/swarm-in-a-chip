#include "cluster.h"

namespace swarm {

Cluster::Cluster(uint8_t nodeCount, uint32_t seed)
    : count_(nodeCount > kMaxNodes ? kMaxNodes : nodeCount), rng_(seed) {
  for (uint8_t i = 0; i < count_; ++i) {
    nodes_[i].id = i;
    nodes_[i].strategy = static_cast<Strategy>(rng_.below(3));
  }
}

uint8_t Cluster::aliveCount() const {
  uint8_t n = 0;
  for (uint8_t i = 0; i < count_; ++i) n += nodes_[i].alive ? 1 : 0;
  return n;
}

void Cluster::revive(uint8_t i) {
  nodes_[i].alive = true;
  nodes_[i].mood = Mood::Relieved;
}

int8_t Cluster::electLeader() {
  if (!hasMajority(aliveCount())) {
    leader_ = -1;
    return leader_;
  }
  ++term_;
  leader_ = -1;
  for (uint8_t i = 0; i < count_; ++i) {
    if (nodes_[i].alive) {
      leader_ = static_cast<int8_t>(i);
      break;
    }
  }
  for (uint8_t i = 0; i < count_; ++i) {
    if (nodes_[i].alive) {
      nodes_[i].term = term_;
      nodes_[i].leader = leader_;
    }
  }
  return leader_;
}

void Cluster::tick() {
  ++ticks_;
  if (leader_ < 0 || !nodes_[leader_].alive) electLeader();
}

}  // namespace swarm
