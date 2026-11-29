#include <unity.h>
#include "cluster.h"

using namespace swarm;

void setUp() {}
void tearDown() {}

void test_elects_lowest_alive_node() {
  Cluster c(8, 1);
  TEST_ASSERT_EQUAL_INT8(0, c.electLeader());
  c.kill(0);
  c.tick();
  TEST_ASSERT_EQUAL_INT8(1, c.leader());
}

void test_no_leader_without_majority() {
  Cluster c(8, 1);
  for (uint8_t i = 0; i < 4; ++i) c.kill(i);  // 4 of 8 alive: not a majority
  TEST_ASSERT_EQUAL_INT8(-1, c.electLeader());
}

void test_same_seed_same_cluster() {
  Cluster a(16, 7), b(16, 7);
  for (uint8_t i = 0; i < 16; ++i)
    TEST_ASSERT_EQUAL(static_cast<int>(a.node(i).strategy), static_cast<int>(b.node(i).strategy));
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_elects_lowest_alive_node);
  RUN_TEST(test_no_leader_without_majority);
  RUN_TEST(test_same_seed_same_cluster);
  return UNITY_END();
}
