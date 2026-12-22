# Madeira's DXMT patches

Changes to DXMT (the `dxmt` submodule) that live in this repository until
they are in DXMT's own repository. `apply.sh` applies them, in file-name
order, to the `dxmt` working tree before `build/dxmt-ios/build.sh` (the
native Direct3D 9 frontend in `libdxmt_combined.a`),
`build/wine-i386/build.sh` (the 32-bit DLLs) and
`build/windows-runtime/build.sh` (the 64-bit DLLs) build DXMT; it skips a
patch that is already applied, and `apply.sh --revert` takes them out. The
`dxmt` submodule pin does not change.

| Patch | What it fixes |
|---|---|
| `0001-d3d9-index-range-per-draw.patch` | A 32-bit Direct3D 9 indexed draw copies only the index bytes it reads, instead of the whole index buffer before every draw after a lock (Call of Duty: Black Ops drew at 2 to 20 FPS). `env.MADEIRA_D3D9_INDEX_RANGE = 0` goes back to the whole copy. Checked by `tests/host/check-d3d9-index-range.py` |
| `0002-d3d9-nfsw-batch.patch` | Optional native 32-bit D3D9 experiment for Need for Speed World. Compare synchronous calls with batches of up to eight indexed draws. Run `python3 tests/host/check-d3d9-nfsw-batch.py` from the Madeira root. |

A patch must apply on the current `dxmt` pin. When the pin moves, rebase the
patches onto it (or drop a patch the new pin already covers).

## Need for Speed World

Rebuild both the i386 shim and the native DXMT library. Select
`env.MADEIRA_D3D9 = native` and set `env.MADEIRA_NFSW_BATCH` in the
game's config. If using a launcher, use its game config and restart
between runs. Only the 32-bit `nfsw.exe` process opts in.

* Leave the key unset for the ordinary shim.
* Use `0` for the synchronous control. Look for `[nfsw-batch] control=1 enabled=0`.
* Use `1` for batching. Look for `[nfsw-batch] enabled=1` and nonzero
  `grouped` counts. A missing native acknowledgement leaves calls synchronous.

Both test modes give a new child wrapper its initial public reference to
the device. This keeps the device alive through state block teardown.
Both also release the device last and balance private references when a
back buffer and render target share a wrapper.

In a scene, the shim queues eligible triangle lists and eleven state
setters on one hardware vertex processing device. It copies float constants
into the packet. Other calls to the native side drain the queue first.
The receiver validates the packet and runs each operation in order. A
method may have returned success before an error is known. On error the
shim reports the completed prefix, drops any remaining commands and
stops batching without replay. Reset, a thread change or an unsupported
device also stops batching. Check for `disabled` messages in the log.

Every 120 Present calls, `grouped` counts indexed draws in successful
packets, `drawPackets` counts packets containing draws and `packets` also
includes state-only packets. The GPU still executes individual draws.
Compare frame times on the same route with identical settings after
warm-up. Check the garage, city and a race for rendering differences.
