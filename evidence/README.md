# QNX execution evidence

Recorded on December 9, 2026, on QNX OS 8.0.0 x86_64 using QEMU software emulation with one virtual CPU. Both modes used the same build, input sequence and workload. The deadline was 80 ms; the timing trials were not traced.

| Mode | Trials | Samples | Deadline misses | Mean response | Maximum response |
| --- | ---: | ---: | ---: | ---: | ---: |
| Baseline | 3 | 36 | 32 | 129.266 ms | 470.128 ms |
| Resolved | 3 | 36 | 0 | 32.438 ms | 45.620 ms |

The baseline produced 32 snapshot mismatches; the resolved mode produced none. The Ubuntu dashboard received 72 of 72 telemetry events. Both kernel trace runs were recorded separately and were excluded from the timing table.

- [Recorded QNX results](QNX-test-results-capture.png)
- [Recorded process, trace and dashboard output](QNX-traces-and-dashboard-capture.png)

The CSVs contain the measured per-sample response times, pump states and deadline flags. These results apply to the tested emulation, not to a real-time guarantee on physical hardware.
