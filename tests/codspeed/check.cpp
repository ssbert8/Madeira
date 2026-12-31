// GPL-3.0-or-later WITH the Madeira Converter Exception, version 1.
#include "workloads.hpp"
#include <cassert>

int main() {
  using namespace perf;
  Pad pad;
  auto initial = pad.poll();
  assert(initial.buttons == 0x1000 && initial.connected);
  auto held = pad.send(false);
  assert(held.packet == initial.packet && held.buttons == initial.buttons);
  auto changed = pad.send(true);
  assert(changed.packet == held.packet + 1 && changed.buttons == 0x2000);
  auto again = pad.send(true);
  assert(again.buttons == initial.buttons && again.packet == changed.packet + 1);

  Cursor cursor;
  auto first = cursor.move(1);
  assert(first.x == 0 && first.y == 1 && cursor.notifications == 1);
  auto burst = cursor.move(8);
  assert(burst.reports == first.reports + 8 && burst.x == 7 && burst.y == 8);
  assert(cursor.notifications == 2);

  for (auto count : {32u, 4096u}) {
    Batch b(count);
    auto ops = b.capture();
    assert(ops.size() == count && b.charge(ops) == count * sizeof(Op));
    for (unsigned i = 0; i < count; ++i)
      assert(ops[i].index == i && ops[i].kind == 0);
  }

  Commands cmds;
  for (unsigned i = 0; i < 2; ++i) {
    auto sum = cmds.run();
    assert(sum == 8128 && cmds.list.isEmpty());
  }
}
