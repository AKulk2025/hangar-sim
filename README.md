# hangar-sim
![CI](https://github.com/AKulk2025/hangar-sim/actions/workflows/ci.yml/badge.svg)

A C++ discrete-event simulation of aircraft arriving at a maintenance hangar. Aircraft arrive at random times, queue for a repair bay, and are served one at a time. The simulator measures average wait.

## Validation
With one bay, arrivals at 0.8/hr, and repairs averaging 1 hr, queueing theory (M/M/1) gives an average wait of 4.0 hours. This simulator prints about 4.0 over 1,000,000 aircraft.

## Build and run
    g++ -std=c++17 -O2 src/main.cpp -o hangar && ./hangar

## Roadmap
Multiple bays (validated against Erlang C), a custom min-heap event queue, tests and CI, and a wait-vs-load plot.

![Wait vs load](docs/wait_vs_load.png)
Wait times explodes near full load as waiting list grows at faster rate with a higher load as the arrival rate creeps closer to repair rate. At areas of high traffic (when the bay is almost never free), the waiting list piles up much faster.

## Validation (Erlang-C / M/M/c)

Tested at 80% utilization ($\rho = 0.80$, repair rate $\mu = 1.0$, $1{,}000{,}000$ events, seed `42`):

| Bays ($c$) | Arrival Rate ($\lambda$) | Theory ($W_q$) | Simulated ($W_q$) | Error |
| :--- | :--- | :--- | :--- | :--- |
| 1 | 0.8 | 4.0000 | `<sim_1>` | `<err_1>%` |
| 2 | 1.6 | 1.778   | `<sim_2>` | `<err_2>%` |
| 3 | 2.4 | 1.0787 | `<sim_3>` | `<err_3>%` |