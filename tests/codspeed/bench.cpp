// GPL-3.0-or-later WITH the Madeira Converter Exception, version 1.
#include "workloads.hpp"
#include <benchmark/benchmark.h>

static void GamepadPoll(benchmark::State& state) {
  perf::Pad pad;
  for (auto _ : state) {
    for (int i = 0; i < 128; ++i) {
      auto out = pad.poll();
      benchmark::DoNotOptimize(out);
    }
  }
}
BENCHMARK(GamepadPoll);

static void GamepadWriteRead(benchmark::State& state) {
  perf::Pad pad;
  const bool alternate = state.range(0) != 0;
  for (auto _ : state) {
    for (int i = 0; i < 128; ++i) {
      auto out = pad.send(alternate);
      benchmark::DoNotOptimize(out);
    }
  }
}
BENCHMARK(GamepadWriteRead)->Arg(0)->Arg(1);

static void CursorBurst(benchmark::State& state) {
  perf::Cursor cursor;
  const int count = static_cast<int>(state.range(0));
  for (auto _ : state) {
    for (int i = 0; i < 64; ++i) {
      auto out = cursor.move(count);
      benchmark::DoNotOptimize(out);
    }
  }
}
BENCHMARK(CursorBurst)->Arg(1)->Arg(8);

static void D3D9Batch(benchmark::State& state) {
  perf::Batch batch(static_cast<unsigned>(state.range(0)));
  for (auto _ : state) {
    auto ops = batch.capture();
    auto bytes = batch.charge(ops);
    auto data = ops.data();
    benchmark::DoNotOptimize(bytes);
    benchmark::DoNotOptimize(data);
    benchmark::ClobberMemory();
  }
}
BENCHMARK(D3D9Batch)->Arg(32)->Arg(4096);

static void DXMTCommandList(benchmark::State& state) {
  perf::Commands commands;
  for (auto _ : state) {
    auto sum = commands.run();
    benchmark::DoNotOptimize(sum);
  }
}
BENCHMARK(DXMTCommandList);

BENCHMARK_MAIN();
