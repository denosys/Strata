# Windows HIP / Hyper-V GPU-PV — follow-up test journal

**Session date:** 2026-12-21  
**Repository:** `denosys/Strata`  
**Working branch:** `test/dflash2-guarded-host-buffers-0.2.36.1`  
**Purpose:** shared, durable operational log for the remaining GPU-PV coverage work. Record every new test objective, source/code path, exact build/runtime configuration, command used, observed output, outcome, and next step here so both maintainers and future assistant sessions can resume from the fork rather than reconstructing chat history.

## 0. Current source and evidence baseline

- DFlash2 guarded-host-buffer patch commit: `093044231caeb537802beb4fc8b913ede8192dd5`.
- Current branch head when this journal was opened: `4b4ed377c5095d818cf509e4530c600b2a2ca9f8` (coverage-documentation commit; engine test binary was built from the branch source containing patch commit `0930442`).
- Patch file: `engine/src/core/dflash2.cpp`.
- Current branch includes the two completed reports:
  - `test-reports/windows-hip-gpu-pv-0.2.36.1.md`
  - `test-reports/windows-hip-gpu-pv-dflash2-0.2.36.1.md`
- Consolidated matrix: `test-reports/windows-hip-gpu-pv-coverage-matrix-0.2.36.1.md`.

### Proven working baseline

The 2026-12-21 DFlash2 package and inference test are a PASS:
- Windows HIP, `gfx1030`, RX 6900 XT under Hyper-V GPU-PV.
- Strata engine `0.1.88`; TheRock `10.2.0a20260930`; `q4_lite`.
- Built through the repository's `terminal/tools/hip/build_windows.bat`, not by a manually assembled CMake invocation.
- Build environment:
  - `ROCM_VENV=C:\\Strata-src\\.rocm-win`
  - `STRATA_ROCM_KEEP=1`
  - `STRATA_HIP_ARCHS=gfx1030`
  - `STRATA_VISION_HIP_ARCHS=gfx1030`
  - `STRATA_CMAKE_EXTRA=-DSTRATA_GEOMETRY=q4_lite`
  - `CMAKE_BUILD_PARALLEL_LEVEL=4`
  - `BUILD_DIR=<source>\\build-hip-win-q4-lite-dflash2-164320279`
  - `DIST_DIR=<source>\\dist-q4-lite-dflash2-164320279`
  - `STRATA_NO_VISION` and `STRATA_NO_SPLIT` were unset.
- Build command:
  `& "$src\\terminal\\tools\\hip\\build_windows.bat" 2>&1 | Tee-Object -FilePath "$src\\build-hip-win-q4-lite-dflash2-164320279.log"`
- The script reused the existing TheRock environment, initialized the MSVC/Windows SDK environment through `vcvars64.bat`, built the engine and split target, built CPU and HIP Vision readers, and packaged the ZIP.
- Package:
  - `strata-windows-x64-hip.zip`
  - size `141070092` bytes
  - SHA-256 `8F6C61E82C1090C01B2022E5609F8EAED3A89D12B63AA6DC740F7E0155E080BE`
  - extracted to `C:\\S2361\\verify-dflash2-164320279`.
- Device self-test: PASS. `strata-device.exe --selftest` ended with `strata-device selftest OK` on AMD Radeon RX 6900 XT, `gfx1030 wave32`.
- DFlash2 runtime profile:
  - `C:\\S2361\\strata-qwen4-dflash2-guarded-164320279.json`
  - engine: `C:\\S2361\\verify-dflash2-164320279\\strata.exe`
  - Vision CPU selected (`vision.gpu=false`); Vision HIP was intentionally not enabled in this DFlash2-specific run because its separate functional test had already passed.
  - DFlash2 pack: `C:\\Users\\ZenAI\\Documents\\Strata\\dflash2\\qwen4-35b-a3b-dflash2.q4_0-selq4.pack`
  - draft mode: `dflash2`; `--spec 6`; `--draft-conf 0.35`.
  - server command: `py -3.12 -m serve.server --engine strata --config "C:\\S2361\\strata-qwen4-dflash2-guarded-164320279.json" --host 127.0.0.1 --port 18093`
  - server log: `C:\\S2361\\strata-dflash2-guarded-164320279.log`
  - runtime dirs: `C:\\S2361\\runtime-dflash2-guarded-164320279` and `C:\\S2361\\draft-costs-dflash2-guarded-164320279`.
- Runtime result:
  - DFlash2 selected: `DFlash2 alone (--draft dflash2, --draft-conf 0.35)`.
  - Qwen4-35B-A3B, Q4_K_XL; context 131072.
  - Experts loaded: 19.92 GiB at 0.11 GiB/s (316 s).
  - GPU expert cache: 4914 experts, 9.56 GiB VRAM.
  - Server reached `ready`.
  - Real response: **9571 tokens at 50.3 tok/s**.
  - Previous fatal `dflash2: mapped staging` did not recur.

## 1. Follow-up target A — Q4sExpertSource::pin_tier

### Source inspection

In the current branch's `engine/src/core/expert_source.cpp`, `Q4sExpertSource::pin_tier(...)` contains a direct allocation:

```cpp
cudaHostAlloc(&host, (size_t) total, cudaHostAllocMapped | cudaHostAllocPortable)
```

On failure it returns zero with an error similar to `cudaHostAlloc of ... MiB failed`. This is a separate code path from the registered Windows page ranges used by the already-passing `ArenaExpertSource` pin-by-need test.

The previous 2026-12-20 issue #10086 checklist named this path as not exercised. The successful report of 80 registered ranges / 9.09 GiB pin-by-need coverage does not prove that `Q4sExpertSource::pin_tier` was called.

### Status

**NOT YET EXERCISED.**

### Required investigation before runtime test

1. Trace the caller of `Q4sExpertSource::pin_tier` in the current 0.2.36.1 source.
2. Identify the precise run-profile option / model artifact / runtime policy that activates this Q4S pinned tier.
3. Check whether the successful Qwen4 profile actually enters this code path. Do not assume it does merely because the Q4S route was compiled in.
4. Only then create a new isolated diagnostic profile; do not modify the working DFlash2 profile or its runtime directories.
5. Record the first allocator line, the resulting error or success, whether server reaches READY, and whether a real generation request completes.

No test command or activation variable has yet been confirmed for this path.

## 2. Follow-up target B — NativeHead mapped-host path

### Source inspection

The current branch's `engine/src/core/native_head.cpp` has distinct host-pinned allocation logic:

- `NativeHead::load(...)` checks whether `STRATA_HEAD_HOST` is present. If set, it deliberately skips the initial `cudaMalloc` and attempts `cudaHostAlloc(..., cudaHostAllocMapped | cudaHostAllocPortable)` for the output head.
- `NativeHead::to_host(std::string& err)` independently calls `cudaHostAlloc(..., cudaHostAllocMapped | cudaHostAllocPortable)`; it reports `native head: no pinned host memory for the head` when allocation fails.
- Both are distinct from the already-tested outcome where the manifest reported `head / output.weight` as `held in VRAM`.

### Status

**NOT YET EXERCISED for the mapped-pinned-host placement / OOM branch.** The VRAM-resident output-head path is already PASS and must remain marked PASS.

### Required investigation before runtime test

1. Trace the current runtime call site(s) for `NativeHead::to_host()` and distinguish them from the `STRATA_HEAD_HOST` branch in `NativeHead::load()`.
2. Determine which path corresponds to the original untested `native_head.cpp:336` checklist item in the current source revision.
3. Use a new diagnostic profile and isolated runtime directory if the path can safely be forced. Never edit the working DFlash2 profile.
4. Because `hipHostMalloc` is known to fail on this GPU-PV guest, expect that a forced mapped-host request may fail; record the exact error and startup stage. Do not describe a controlled failure as a regression of the already-working VRAM path.
5. Do not change engine source until the runtime path and failure are confirmed.

## 3. Other previously listed paths — still open

| Path | Status |
|---|---|
| `pinned_ring` | NOT YET EXERCISED |
| `shared_kv_pool` | NOT YET EXERCISED |
| `conversation_state` | NOT YET EXERCISED |

The activation conditions for each must be identified from source before constructing test profiles.

## 4. Generalization and application lifecycle — separate scope

Not established by the current Qwen4/DFlash2 guest tests:
- another model family or model architecture;
- other quantizations/geometries;
- other GPU architectures/cards;
- repeated controlled Vision HIP performance and independent per-process GPU utilization/kernel trace;
- Tauri Desktop App, Node host and packaged Strata Control lifecycle.

These are separate from the five concrete allocation paths above.

## 5. Operating rule for this follow-up

Every next step must be recorded here on the fork:
- source symbol and line range inspected;
- why the path is relevant and how it is activated;
- exact source branch/commit and build/package identity;
- exact profile/config and environment changes;
- exact command used;
- raw relevant output or a faithful excerpt;
- PASS / FAIL / NOT EXERCISED outcome;
- next step.

Do not ask the user to repeat a previously completed test. Do not overwrite or repurpose the known-good DFlash2 profile, package, logs, or earlier reference builds. Keep each diagnostic run isolated.


## 6. Source-level trace details (2026-12-21)

The following line references were read from the current branch source after opening this journal:

### Q4sExpertSource

- `engine/src/core/expert_source.cpp:7910`: definition of `Q4sExpertSource::pin_tier(...)`.
- `engine/src/core/expert_source.cpp:7938`: direct `cudaHostAlloc(&host, total, cudaHostAllocMapped | cudaHostAllocPortable)`.
- `engine/include/strata/core/expert_source.hpp:1543`: declaration of `pin_tier(...)`.
- The failure branch returns zero with a `cudaHostAlloc of ... MiB failed` message.
- The current caller / run-profile activation point has **not yet been located**. The previously passing 80-range `ArenaExpertSource` pin-by-need result must not be used as evidence that this Q4S tier was activated.
- Next action: locate the caller and its policy/config input before making a runtime profile.

### NativeHead

- `engine/src/core/native_head.cpp:330`: definition of `NativeHead::to_host(std::string& err)`.
- `engine/src/core/native_head.cpp:336`: the exact direct mapped/portable `cudaHostAlloc` named by the prior open-path checklist. Its failure returns `native head: no pinned host memory for the head`.
- `engine/src/core/native_head.cpp:158`: `NativeHead::load` sets `ask_host` whenever `STRATA_HEAD_HOST` is present.
- `engine/src/core/native_head.cpp:257`: `NativeHead::load` has a separate mapped/portable host allocation when `STRATA_HEAD_HOST` forces host placement. This is a distinct load-time path and must not be reported as a test of the exact `to_host()` call at line 336 unless the call chain is shown to reach it.
- `engine/src/core/native_head.cpp:603`: NativeEmbed has a separate mapped allocation; the previous runtime log already recorded `native embedding: cannot pin 272 MiB, kept in VRAM instead`, i.e. its VRAM fallback worked. This does not close the NativeHead `to_host()` item.
- The current call site(s) for `NativeHead::to_host()` still need to be identified before choosing the exact runtime trigger.

No new runtime test was launched for either source path during this source-inspection step. Both remain **NOT YET EXERCISED**.


### Call-site search status

A first source search on the current branch checked `load_main.cpp`, `weights.cpp`, `session.cpp`, `native_dense.cpp`, `expert_cache.cpp`, `layer.cpp`, the Q4Lite main/serve/model files, and the HY4 GGUF engine/serve files for `Q4sExpertSource`, `pin_tier`, and related references. It found no caller for `pin_tier()` in those files; `expert_cache.cpp` has a Q4S-related `BlobPart` comment but no `pin_tier` invocation in the inspected text.

This is **not** sufficient to conclude that the path is dead or unused: the full repository call graph has not yet been searched. The next code-inspection task is to locate all references to `Q4sExpertSource` / `pin_tier` across the full source tree and establish whether the tested Qwen4 profile can activate it. Do not invent a configuration switch or launch a speculative runtime test.
