//
// Created by Raghav Mehta on 7/2/26.
//

#include <chrono>
#include <vector>
#include <new>
#include <iostream>

#include <cstddef>

#ifdef __cpp_lib_hardware_interference_size
    #include <new>
    constexpr std::size_t CacheLineSize = std::hardware_destructive_interference_size;
#else
constexpr std::size_t CacheLineSize = 64;
#endif


auto MeasureL1CacheLatency() {
    constexpr auto EvictCacheLineSize = CacheLineSize * (2 << 12);
    constexpr  auto Trials = 20'000;
    std::vector<uint8_t> CacheLineData(CacheLineSize), CacheLineEvictData(EvictCacheLineSize);
    volatile uint64_t sink = 0;

    using namespace std::chrono;
    auto floodTime = 0.0;

    const auto startTrialing = steady_clock::now();

    for (auto trials = std::size_t{0}; trials < Trials; trials ++) {
        auto floodStart = steady_clock::now();
        for (auto i = std::size_t{0}; i < CacheLineEvictData.size(); i += CacheLineSize) {
            sink += CacheLineEvictData[i];
        }
        auto floodEnd = steady_clock::now();
        const auto iterationFloodTime = duration_cast<nanoseconds>(floodEnd - floodStart).count();
        floodTime += static_cast<double>(iterationFloodTime);

        sink += CacheLineData[0];
    }

    const auto endTrialing = steady_clock::now();
    const auto totalTrialTime = static_cast<double>(duration_cast<nanoseconds>(endTrialing - startTrialing).count());

    const auto totalReadLatency = totalTrialTime - floodTime;
    return totalReadLatency / Trials;

}


int main() {
    std::cout << MeasureL1CacheLatency();
    return 0;
}