// Swarm-in-a-Chip: board entry point (UNO R4 WiFi).
// Bare loop, no RTOS. The cluster logic lives in lib/swarm so it can also be tested on desktop.
#include <Arduino.h>
#include "cluster.h"

static swarm::Cluster cluster(swarm::kDefaultNodes, /*seed=*/42);

void setup() {
  Serial.begin(115200);
  cluster.electLeader();
  // TODO: LED matrix faces, WiFi fault-injection page.
}

void loop() {
  static uint32_t last = 0;
  if (millis() - last >= 500) {
    last = millis();
    cluster.tick();
    Serial.print("tick ");
    Serial.print(cluster.ticks());
    Serial.print(" leader ");
    Serial.println(cluster.leader());
  }
}
