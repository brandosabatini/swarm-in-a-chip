# Swarm-in-a-Chip

![Swarm-in-a-Chip: a distributed computing laboratory on a single Arduino](docs/images/cover.png)

A tiny server cluster with feelings, running inside one Arduino UNO R4 WiFi. No extra hardware.

8 to 16 virtual servers live in the board's 32 KB of RAM. They elect a leader, need a majority to agree on who does which task, and each plays a game-theory strategy (tit-for-tat, greedy or always-help). How the others treat them sets their mood: trusting, suspicious, greedy, angry or relieved. You see every node as a small face on the 12x8 LED matrix, and a web page served over WiFi lets you kill nodes, split the network or add delays, then watch the charts.

Hackster project page: https://www.hackster.io/brandomsabatini/swarm-in-a-chip-a-tiny-server-cluster-with-feelings-d0244c

## Status

Early skeleton. Leader election is a placeholder; tasks, strategies, moods, the LED faces and the web page are still to come.

## How it is built

- C++17, no operating system: one plain `loop()`, no FreeRTOS.
- All memory is fixed at compile time (no `malloc`/`new` at runtime).
- Runs are seeded, so the same seed always gives the same run.
- The cluster logic lives in `lib/swarm/` and builds both for the board and for your laptop.

```
lib/swarm/src/   cluster core (shared by board and desktop)
src/main.cpp     board entry point
test/            unit tests (run on desktop)
```

## Getting started

Install [PlatformIO](https://platformio.org/install/cli), then:

```sh
pio test -e native          # run the unit tests on your computer
pio run -e uno_r4_wifi      # build for the board
pio run -e uno_r4_wifi -t upload
pio device monitor
```

## License

Copyright (C) 2026 Brando Sabatini

This project is free software, released under the GNU General Public License v3.0 (GPL-3.0). You can use, change and share it, but anything you distribute that is based on it must also be released under GPL-3.0 with its source code. See [LICENSE](LICENSE) for the full text.
