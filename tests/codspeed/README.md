# Madeira host benchmarks

Run [CodSpeed](https://github.com/ssbert8/Madeira/actions/workflows/codspeed.yml)
with **Run workflow** on GitHub, or run these commands from the
repository root on Linux with CMake 3.20+, a C++20 compiler and Git.

```sh
git submodule update --init dxmt
python3 tests/host/check-gamepad.py
cmake -S tests/codspeed -B out/perf -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCODSPEED_MODE=off
cmake --build out/perf --parallel 3
./out/perf/check_workloads
./out/perf/madeira_bench
```

CI runs for relevant pushes to `main` or `perf/**`, pull requests and
manual dispatches. It uses CPU simulation and heap allocation tracking.
Build each instrument separately. The C++ integration warms up a simulation
run, while the memory build skips warmup. A successful Actions job only
confirms upload. Check the CodSpeed report for eight rows per instrument.
Compare the same row and the same metric across commits.
Each measurement includes one fixed workload.

| Row | Work per measurement |
| --- | --- |
| GamepadPoll | 128 reads of a connected XInput slot |
| GamepadWriteRead[0], [1] | 128 write/read pairs, held button or alternating buttons |
| CursorBurst[1], [8] | 64 snapshots, each following 1 or 8 position reports |
| D3D9Batch[32], [4096] | Reserve, fill, compact, account for and release a sparse or dense operation vector |
| DXMTCommandList | Record, execute and reset 128 commands with synthetic integer work |

The inputs are synthetic. The C transport, batch helpers and command list come
from the checked-out Madeira and DXMT sources. These single-threaded tests
exclude Swift touch handling, lock contention, Wine/FEX execution, Metal,
game assets and presentation. Check frame times and stutters on a real device.

[Results](https://app.codspeed.io/ssbert8/Madeira)
