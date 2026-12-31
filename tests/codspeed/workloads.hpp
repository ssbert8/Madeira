// GPL-3.0-or-later WITH the Madeira Converter Exception, version 1.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <new>
#include <utility>
#include <vector>

#include "WiniosGamepad.h"
extern "C" {
#include "WiniosCursor.h"
}
#include "d3d9/d3d9_batch_budget.hpp"
#include "dxmt/dxmt_command_list.hpp"

namespace perf {
struct Pad {
  winios_gamepad sample{};

  Pad() {
    sample.connected = 1;
    sample.buttons = 0x1000;
    winios_gamepad_set_state(0, &sample);
  }
  winios_gamepad poll() const {
    winios_gamepad out{};
    winios_gamepad_get_state(0, &out);
    return out;
  }
  winios_gamepad send(bool alternate) {
    if (alternate) sample.buttons ^= 0x3000;
    winios_gamepad_set_state(0, &sample);
    return poll();
  }
};

struct Cursor {
  // One consumer reads after a burst. No UI thread or event loop is involved.
  static inline unsigned notifications;
  Cursor() {
    winios_direct_cursor_enable([] { ++notifications; });
    winios_direct_cursor_track(1);
    winios_direct_cursor_get(nullptr);
    notifications = 0;
  }
  winios_direct_cursor_state move(int count) const {
    for (int i = 0; i < count; ++i) winios_direct_cursor_pos(i, i + 1);
    winios_direct_cursor_state out{};
    winios_direct_cursor_get(&out);
    return out;
  }
};

// Same shape as D3D9 PendingOpRef. Exercise DXMT's actual reservation,
// compaction and accounting code without including the Metal device.
struct Op {
  uint8_t kind;
  uint32_t index;
};
static_assert(sizeof(Op) == 8);

struct Batch {
  std::vector<Op> input;
  explicit Batch(unsigned count) {
    for (unsigned i = 0; i < count; ++i) input.push_back({0, i});
  }
  std::vector<Op> capture() const {
    std::vector<Op> ops;
    ops.reserve(dxmt::d9BatchReserve<Op>(8192, true));
    ops.insert(ops.end(), input.begin(), input.end());
    dxmt::d9CompactBatch(ops, true, true);
    return ops;
  }
  size_t charge(const std::vector<Op>& ops) const {
    return dxmt::d9BatchCharge(ops, true);
  }
};

struct Commands {
  // The list borrows this buffer until reset. Destroy the list first.
  alignas(std::max_align_t) std::byte slots[128][64];
  dxmt::CommandList<uint64_t> list;

  uint64_t run() {
    for (unsigned i = 0; i < 128; ++i) {
      auto cmd = [i](uint64_t& total) { total += i; };
      if (list.calculateCommandSize<decltype(cmd)>() > sizeof(slots[i]))
        std::abort();
      list.emit(std::move(cmd), slots[i]);
    }
    uint64_t total = 0;
    list.execute(total);
    list.reset();
    return total;
  }
};
} // namespace perf
