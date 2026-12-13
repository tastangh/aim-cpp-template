# AIM MIL-STD-1553 C++17 Application Template

[![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](CMakeLists.txt)
[![CMake](https://img.shields.io/badge/Build-CMake%20%2B%20CTest-064F8C.svg)](CMakeLists.txt)
[![CI](https://img.shields.io/badge/CI-GitHub%20Actions-2088FF.svg)](.github/workflows/ci.yml)

CMake + CTest C++17 project template for AIM GmbH MIL-STD-1553B applications, featuring a zero-allocation fixed-capacity `RingBuffer`, an abstract `IMil1553Driver` HAL, an offline `MockAimDriver` for hardware-free CI, and an opt-in `-DAIM_USE_HARDWARE_SDK=ON` CMake flag for proprietary AIM driver linkage.

## Visual Proof

![RingBuffer Benchmark](docs/assets/ring-buffer-benchmark.png)

*Measured `MockAimDriver` + `RingBuffer<1024>` push+pop throughput (`~80–110 Mframes/s`) and mean roundtrip latency (`~9.1–12.5 ns/frame`) across 1–32 word MIL-STD-1553B frames (`-O3` Release, 200,000 frames per point).*

## System Architecture

```mermaid
flowchart LR
    APP["aim_template_app (src/main.cpp)"] --> HAL["IMil1553Driver Interface"]
    HAL --> MOCK["MockAimDriver (Default CI/Offline)"]
    HAL -. "-DAIM_USE_HARDWARE_SDK=ON" .-> SDK["AIM libaim_mil SDK (External)"]
    MOCK --> RB["RingBuffer<1024> (Zero-Allocation FIFO)"]
    RB --> CTEST["CTest Unit Tests (tests/test_channel.cpp)"]
```

## Repository Structure

```text
aim-cpp-template/
├── include/aim_template/channel.hpp  # Frame1553, RingBuffer<N>, IMil1553Driver, MockAimDriver
├── src/channel.cpp                   # MockAimDriver & CommandWord packing implementation
├── src/main.cpp                      # Sample app & --bench throughput benchmark CLI
├── tests/test_channel.cpp            # Release-safe CTest unit tests (zero external deps)
├── scripts/generate_plots.py         # Reproducible benchmark plot generator
├── docs/assets/                      # Generated ring-buffer benchmark chart
├── CMakeLists.txt                    # C++17 CMake + CTest build with optional AIM SDK flag
├── Makefile                          # Convenience wrapper around cmake + ctest
└── .github/workflows/ci.yml          # Automated build, CTest, benchmark & README link check
```

## Quick Start

### Hardware-Free Build, CTest & Benchmark

```bash
make test
./build/aim_template_app
./build/aim_template_app --bench
```

### Linking Against Proprietary AIM Hardware SDK

Place the licensed AIM GmbH headers/libraries in `deps/aim-driver` (or your system include/lib path) and enable the CMake option:

```bash
cmake -S . -B build -DAIM_USE_HARDWARE_SDK=ON
cmake --build build
```

## Verified Results & Benchmarks

Measured on Linux x86_64 (`g++ 13.3.0`, `-O3` Release, 200,000 frames per payload size):

| Payload Size | Frames | Throughput (Mframes/s) | Mean Latency (ns/frame) |
| :---: | :---: | :---: | :---: |
| `1` word | `200,000` | `80.0` | `12.5` |
| `4` words | `200,000` | `109.9` | `9.1` |
| `8` words | `200,000` | `108.6` | `9.2` |
| `16` words | `200,000` | `110.0` | `9.1` |
| `32` words | `200,000` | `109.8` | `9.1` |

`ctest --test-dir build --output-on-failure`: **1/1 passed (0 warnings under `-Wall -Wextra -Wpedantic`)**.

## Limitations

- Proprietary AIM GmbH driver headers and `libaim_mil.so` binaries are excluded from git; `-DAIM_USE_HARDWARE_SDK=ON` requires a locally installed AIM Linux BSP.
- `RingBuffer<Capacity>` is designed for single-producer/single-consumer deterministic queuing; multi-threaded access requires external synchronization or atomic head/tail indices.

## License

No explicit license file is present in this repository. All rights reserved by the author unless otherwise specified.
