# L1 Cache Latency Benchmark

A small C++ experiment that attempts to measure memory read latency by timing cache-line accesses after flushing the cache.

## How It Works

`MeasureL1CacheLatency()` runs 20,000 trials. Each trial:

1. **Floods the cache** — strides through a 512 KB buffer (one read per cache line) to evict previously cached data.
2. **Times a single read** — reads one byte from a separate cache-line-sized buffer.

The flood time is subtracted from the total trial time, and the remainder is averaged across trials to estimate per-read latency.

A `volatile` sink accumulates every read so the compiler can't optimize the memory accesses away.

## Cache Line Size

The code checks for `std::hardware_destructive_interference_size` (C++17, `<new>` header) and falls back to a hardcoded value when it's unavailable:

```cpp
#ifdef __cpp_lib_hardware_interference_size
    constexpr std::size_t CacheLineSize = std::hardware_destructive_interference_size;
#else
    constexpr std::size_t CacheLineSize = 64;
#endif
```

Note: Apple Clang (libc++) does not implement this constant, so the fallback is used on macOS. Also note that Apple Silicon (M-series) uses 128-byte cache lines, while x86-64 uses 64 bytes.

## Building

Requires C++17 and CMake.

```bash
mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build .
./L1cache
```

## Known Limitations

- Because the cache is flushed *before* each timed read, the measured access is a cache **miss**, not an L1 hit — the result reflects L2/DRAM latency rather than L1 latency.
- `steady_clock::now()` overhead (~20–40 ns per call) is large relative to a single load (~1 ns for an L1 hit), so the timer noise dominates the signal.
- A pointer-chasing benchmark (timing millions of dependent loads and dividing by the count) is the standard approach for accurate per-level latency measurement, and is the planned next iteration.
