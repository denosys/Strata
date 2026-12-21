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

### Investigation state and next step

The source call-site and its complete runtime predicates have now been located; see section 7A. Do not create a speculative profile. First inspect the two already-existing DFlash2-run logs listed in section 7A for the Q4S mapping and page-locked-tier result. Only if those logs show that the tier was not selected or remained off should a new isolated runtime test be considered.

## 2. Follow-up target B — NativeHead mapped-host path

### Source inspection

The current branch's `engine/src/core/native_head.cpp` has distinct host-pinned allocation logic:

- `NativeHead::load(...)` checks whether `STRATA_HEAD_HOST` is present. If set, it deliberately skips the initial `cudaMalloc` and attempts `cudaHostAlloc(..., cudaHostAllocMapped | cudaHostAllocPortable)` for the output head.
- `NativeHead::to_host(std::string& err)` independently calls `cudaHostAlloc(..., cudaHostAllocMapped | cudaHostAllocPortable)`; it reports `native head: no pinned host memory for the head` when allocation fails.
- Both are distinct from the already-tested outcome where the manifest reported `head / output.weight` as `held in VRAM`.

### Status

**NOT YET EXERCISED for the mapped-pinned-host placement / OOM branch.** The VRAM-resident output-head path is already PASS and must remain marked PASS.

### Investigation state and next step

The exact `NativeHead::to_host()` call sites and single-GPU trigger are now documented in section 7B. The prior manifest proves the head stayed in VRAM, so it does not exercise this fallback. Before designing a separate isolated trigger, inspect the existing DFlash2 and base-run logs for placement/spill messages. Never edit the known-good DFlash2 profile. Any controlled failure of the mapped-host request must be recorded separately from the already-passing VRAM-resident path.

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
- The runtime caller was subsequently located in `engine/src/program/generate.cpp:12073`; its exact activation predicates and logging are recorded in section 7 below. The previously passing 80-range `ArenaExpertSource` pin-by-need result must not be used as evidence that this distinct Q4S tier was activated.
- Next action: inspect the already-existing DFlash2 run logs for the Q4S activation and tier result before considering a new test.

### NativeHead

- `engine/src/core/native_head.cpp:330`: definition of `NativeHead::to_host(std::string& err)`.
- `engine/src/core/native_head.cpp:336`: the exact direct mapped/portable `cudaHostAlloc` named by the prior open-path checklist. Its failure returns `native head: no pinned host memory for the head`.
- `engine/src/core/native_head.cpp:158`: `NativeHead::load` sets `ask_host` whenever `STRATA_HEAD_HOST` is present.
- `engine/src/core/native_head.cpp:257`: `NativeHead::load` has a separate mapped/portable host allocation when `STRATA_HEAD_HOST` forces host placement. This is a distinct load-time path and must not be reported as a test of the exact `to_host()` call at line 336 unless the call chain is shown to reach it.
- `engine/src/core/native_head.cpp:603`: NativeEmbed has a separate mapped allocation; the previous runtime log already recorded `native embedding: cannot pin 272 MiB, kept in VRAM instead`, i.e. its VRAM fallback worked. This does not close the NativeHead `to_host()` item.
- Runtime call sites were subsequently located in `engine/src/program/generate.cpp:11331` (single-GPU no-cache fallback) and `:12189` (layer-split spill fallback); exact predicates are recorded in section 7 below.

No new runtime test was launched during this source-inspection step. `Q4sExpertSource::pin_tier` remains **NOT YET VERIFIED** until the prior DFlash2 run log is checked; the NativeHead `to_host()` mapped-host path remains **NOT YET EXERCISED** (the earlier manifest established the separate VRAM-resident outcome).


### Call-site search status

A first source search checked `load_main.cpp`, `weights.cpp`, `session.cpp`, `native_dense.cpp`, `expert_cache.cpp`, `layer.cpp`, Q4Lite main/serve/model files, and HY4 GGUF engine/serve files. That search omitted `engine/src/program/generate.cpp`, where the runtime call was subsequently found. It therefore did not establish that the call-site was absent. The relevant caller is documented in section 7 below. Do not infer activation from the fact that Q4S support is compiled into the binary.


## 7. Full runtime-call-site trace (2026-12-21; branch head `0b7eb3276925627581c6f5c2d07351b664da6dce`)

This section corrects the earlier partial call-site search. Source files were fetched from the working branch itself, not inferred from the repository default branch.

### 7A. Q4S `pin_tier()`: caller found; check prior run evidence before repeating

**Source references**
- `engine/src/core/expert_source.cpp:6485`: `read_q4s_strata_path()` reads GGUF metadata key `qwen4exp.strata_experts`; a relative path is resolved against the GGUF's parent directory.
- `engine/src/core/expert_source.cpp:6578`: `check_experts_gguf()` validates the Q4S metadata/layout relation.
- `engine/src/core/expert_source.cpp:7910`: `Q4sExpertSource::pin_tier()`.
- `engine/src/core/expert_source.cpp:7938`: the mapped/portable `cudaHostAlloc` whose behavior is the target of this coverage item.
- `engine/include/strata/core/expert_source.hpp:1543`: public declaration.
- **Actual runtime call:** `engine/src/program/generate.cpp:12073`, `got = q4s_src.pin_tier(rest, budget, terr)`.

**How the source becomes Q4S**
- In `engine/src/program/generate.cpp:10436-10530`, when `expert_layout().sk` is true the engine reads `qwen4exp.strata_experts`, opens the referenced `.strata` file, assigns `srcp = &q4s_src`, and logs `Q4S experts mapped from ...`.
- A Qwen4 model name alone does not prove that this branch is selected. Runtime evidence must show the Q4S mapping message (or establish the native GGUF metadata and `sk` layout from the exact profile/model).

**Exact call predicates**
At `engine/src/program/generate.cpp:12010-12020` and following:
1. `srcp == &q4s_src`
2. `!per_layer`
3. `!multi_gpu`
4. `stages.empty()`
5. `o.serve`
6. `STRATA_Q4S_PCIE_TIER` is not exactly `0` (default is ON)
7. `want < profile.size() || !o.no_prefill_borrow`
8. The computed RAM `budget` must be greater than zero.

The candidate list is the nonresident tail of the profile plus, when prompt borrowing is enabled and `STRATA_Q4S_TIER_LENT` is not `0`, selected cold experts borrowed by the prompt path. The default keep-free amount is `max(3 GiB, 10% of the memory limit)`; `STRATA_Q4S_PCIE_TIER_KEEP_MIB` and `STRATA_Q4S_PCIE_TIER_MIB` can alter the reserve/cap. These variables must not be changed for the retrospective log check.

**Failure/success semantics**
- `pin_tier()` issues a single mapped/portable host allocation sized from the chosen blob set. On allocation failure it returns zero with a `cudaHostAlloc ... failed` error; the caller can retry with a 75%-sized budget (up to three retries), then logs the tier as off and keeps CPU-pool reads for misses. This is not a process-fatal branch.
- On success, the caller logs `Q4S page-locked tier: ... experts ...` and the amount of RAM pinned; subsequent messages describe the PCIe share.
- Therefore merely seeing server READY or successful Qwen4 generation does not establish that `pin_tier()` succeeded. Conversely, seeing the Q4S tier success line in the existing run log is direct evidence that this path ran.

**Retrospective check of the already completed DFlash2 run**
- Existing profile: `C:\\S2361\\strata-qwen4-dflash2-guarded-164320279.json`.
- Existing wrapper/server console log: `C:\\S2361\\strata-dflash2-guarded-164320279.log`.
- Profile's configured engine log: `C:\\S2361\\strata-0.1.88-dflash2-guarded-164320279.log`.
- Retrospective read-only search was completed on 2026-12-21 against all three existing logs listed below, looking for the Q4S mapping/tier messages and the NativeHead placement/spill messages. Each file returned `NO_MATCH`; exact result is recorded in section 9.
- No new inference, build, profile change, or log modification was made. The absence of matching lines means the existing logs do not establish whether the Q4S route was selected or whether `pin_tier()` ran/succeeded. It is not evidence of an allocation failure.
- Next action: do not infer PASS, FAIL, or definite non-selection from this log search. Keep this path **NOT VERIFIED**; only design a separate controlled test after the Q4S source-selection predicates and an appropriate profile can be established without altering the known-good DFlash2 artifacts.

**Status:** `Q4sExpertSource::pin_tier` caller and predicates **LOCATED**; retrospective runtime evidence **NO_MATCH / NOT VERIFIED**.

### 7B. NativeHead `to_host()`: runtime caller and trigger found

**Source references**
- `engine/src/core/native_head.cpp:158`: `STRATA_HEAD_HOST` causes `NativeHead::load()` to request host placement from the outset.
- `engine/src/core/native_head.cpp:257`: separate load-time mapped/portable host allocation after the request or a VRAM allocation fallback. This is not the `to_host()` method at line 336.
- `engine/src/core/native_head.cpp:330-350`: `NativeHead::to_host()`; mapped/portable `cudaHostAlloc` at line 336. On failure it returns false with `native head: no pinned host memory for the head`.
- **Single-GPU runtime caller:** `engine/src/program/generate.cpp:11331`. It attempts `native_head.to_host()` only when `o.expert_cache == 0`, the head is loaded and not already on host, no explicit VRAM reserve was given, not multi-GPU, no split stages, the two spill-disable environment variables are absent, and the discrete-GPU spill policy allows it. This is a late fallback when the planned expert cache has zero slots, not the normal placement path.
- **Layer-split caller:** `engine/src/program/generate.cpp:12189`; it is a separate last-stage spill path when the stage's room is below the working-cache threshold and spill is allowed. It is not expected in the current single-GPU, no-stages setup.
- A separate initial load-time host allocation in `NativeHead::load()` must not be conflated with `NativeHead::to_host()`.

**Prior evidence**
- The base runtime manifest reported `head / output.weight` as `held in VRAM`. This is a PASS for the VRAM-resident path only; it is not evidence that `to_host()` or the forced load-time host path ran.
- The DFlash2 report does not include raw placement lines for its own run.

**Status:** exact `to_host()` call sites and single-GPU activation conditions **LOCATED**; mapped-host runtime branch **NOT VERIFIED**. The read-only search of all three prior logs returned `NO_MATCH` for the NativeHead placement/spill search terms (section 9). This does not establish that the call was never reached; it means these logs provide no runtime evidence for it. Any controlled trigger must remain separate from the known-good DFlash2 profile.

### 7C. Scope and sequencing correction

The retrospective Q4S/NativeHead log search is complete and yielded NO_MATCH (section 9). Do not repeat that search, do not infer allocation failure, and do not let those unresolved paths block the more relevant PinnedRing diagnostic.

Current execution order:

1. **PinnedRing is next.** Its main single-GPU QLite prefill call sites are present in the ordinary prompt path, and opt-in instrumentation has been committed. Follow the isolated build/runtime plan in section 14 using the same Qwen4-35B-A3B Q4_K_XL plus separate DFlash2 configuration. Require a positive `h2d_pinned` count to establish successful pinned asynchronous H2D use. Keep all validated artifacts untouched.
2. Keep Q4S `pin_tier()` **NOT VERIFIED**. First establish whether its metadata/layout predicates apply to the exact model/configuration; do not substitute a different model and do not treat Q4S as a model name.
3. Keep NativeHead `to_host()` **NOT VERIFIED**. Address this separate fallback only after PinnedRing, with its own isolated trigger/profile; do not conflate it with the passing VRAM-resident output-head path.
4. Defer `shared_kv_pool` until the actual serving profile is intentionally configured with batch >= 2 and all remaining call predicates are satisfied.
5. Defer `conversation_state` until the profile and a request are shown to reach a real checkpoint event.

No runtime test, build, profile modification, or change to the known-good artifacts was performed during the source-inspection and documentation-planning steps recorded above.

## 8. Additional live-session inference — HTML/JS platform-game code generation (2026-12-21)

**Evidence source:** user-reported result from the already-running Strata chat session; no new startup, rebuild, profile change, or separate benchmark was performed.

- Runtime context: same Strata chat/server session with DFlash2 still enabled, following the previously recorded Qwen4-35B-A3B DFlash2 inference.
- Task: a small code-generation request to produce an HTML/JavaScript platform game.
- Reported generation result: **4,361 tokens at 67.8 tok/s**.
- Outcome: **PASS (user-reported real inference)** for continued text/code generation with DFlash2 in the same live session.
- Interpretation: this is additional evidence that DFlash2 remained operational for a different prompt/task after the earlier 9,571-token response. The observed 67.8 tok/s is a single reported request result, not a controlled benchmark and not directly comparable to the prior 50.3 tok/s without matching prompt/output and sampling conditions.
- Scope limitation: the generated HTML/JS game was not independently inspected or executed in a browser during this exchange. This entry records model-side code generation, not browser/runtime validation of the game.
- Existing build, ZIP, profile, logs, model files, and server session were not modified by this observation.



## 9. Retrospective search of existing runtime logs — no matching evidence (2026-12-21)

**Purpose:** recover existing evidence only; no new model run or inference was started.

A read-only filtered search was run against the three existing log files for the Q4S source-mapping/page-locked-tier messages and NativeHead placement/spill messages. All three files returned `NO_MATCH`:

```text
NO_MATCH: C:\\S2361\\strata-dflash2-guarded-164320279.log
NO_MATCH: C:\\S2361\\strata-0.1.88-dflash2-guarded-164320279.log
NO_MATCH: C:\\S2361\\strata-0.1.88-164320279.log
```

**Interpretation**
- **Q4S:** neither `Q4S experts mapped` nor `Q4S page-locked tier` was found in the searched logs. The logs do not prove that the Q4S source was selected, that `pin_tier()` was called, or that its mapped-host allocation succeeded. They also do not prove an allocation failure or definite non-selection. **Outcome: NOT VERIFIED; no PASS/FAIL assignment.**
- **NativeHead:** no matching placement/spill evidence was found. The earlier manifest's `head / output.weight` held-in-VRAM result remains a PASS only for the VRAM-resident path; it does not establish execution of `NativeHead::to_host()`. **Outcome: NOT VERIFIED.**
- The three log files were preserved. No package, profile, source, model, or existing log was changed. No rebuild or inference was performed.
- **Next step:** preserve both paths as unverified. Any future test must use a separate profile/run and must first establish the exact activation conditions; do not modify or reuse the known-good DFlash2 profile merely to force these paths.


## 10. Terminology correction — Q4S is a code path, not the tested model (2026-12-21)

A clarification was required after the retrospective-log discussion: **`Q4sExpertSource` is the name of an internal Strata expert-source implementation, not the name of the model used in this test.** Do not refer to the tested model as a “Q4S model,” and do not propose substituting or downloading a different model on that basis.

The recorded DFlash2 test configuration uses **Qwen4-35B-A3B, Q4_K_XL**, with the separate DFlash2 draft pack:
`C:\\Users\\ZenAI\\Documents\\Strata\\dflash2\\qwen4-35b-a3b-dflash2.q4_0-selq4.pack`.
The engine's `Q4sExpertSource::pin_tier()` is a conditional internal implementation whose applicability/activation must be established from the exact model metadata/layout and runtime selection. The `NO_MATCH` result in section 9 does not establish that this path applies to the recorded model, nor that it was selected, called, or failed.

**Corrected next-step rule:** do not make Q4S the next test or ask for a different model. Keep the source path listed as an unresolved code-coverage item only; before considering it relevant to this established Qwen4-35B-A3B configuration, confirm applicability from the exact model metadata/layout already in use. No model substitution, new inference, build, or profile change is authorized by the prior log search.


## 11. Prioritizing the remaining paths against the tested single-GPU Qwen4 prefill (2026-12-21)

This is a source-only trace. No runtime, model, profile, package, or build was changed.

### A. PinnedRing — first candidate for the existing workload; pinned-success still unproven

**Source identities**
- `engine/include/strata/core/pinned_ring.hpp`, blob `6e3757a7415757422a842c01731ea04d42ee8528`.
- `engine/src/prefill/prefill.cpp`, blob `69df380ef569cda9d040f2995f54a442e750126f`.

**Main single-GPU prefill ring**
- `prefill.cpp:1926`: the main `Prefill::Impl` owns `core::PinnedRing up_ring`; its comment identifies it as the ring for pageable uploads in the prompt path.
- `prefill.cpp:11411`: QSA-layer step records are uploaded through `m.up_ring.h2d(...)`.
- `prefill.cpp:7513-7514`: routing-table uploads use `m.up_ring.h2d(...)` when the mapped-group route is not used.
- `prefill.cpp:7976`: group-bounds upload uses the ring on the pageable route.
- `prefill.cpp:8036-8037`: weight-stationary tables are uploaded through the ring.
- `prefill.cpp:5211` and `10677`: PLE embedding rows use the ring on the pageable fallback.
- `prefill.cpp:7162`: a routed-IDs download uses `m.up_ring.d2h_sync(...)`.
- `prefill.cpp:5099-5107`: image embedding rows are gathered into a slot via `acquire/submit`; if no slot is available, the code uses synchronous direct copies.
- `prefill.cpp:11940-11948`: `Prefill::reserve_uploads(T)` reserves ring slots sized for the largest routing-table upload and, where needed, pageable PLE rows.
- `prefill.cpp:1592` is a separate `PeerPrefill` ring for the multi-GPU peer path; that is not the path to prioritize for this single-GPU test.

**Exact allocation/fallback semantics**
- `PinnedRing::h2d()` calls `acquire()`; when a slot is obtained, it copies into pinned staging and `submit()` queues the DMA and records the slot event.
- `acquire()` has four slots, grows each to at least 64 KiB, and uses `cudaHostAlloc(..., cudaHostAllocPortable)`. Reuse waits for the slot's event.
- It returns no slot when `STRATA_TEST_PAGEABLE=1`, device selection is unavailable/mismatched, or pinned allocation/event setup fails. The caller then falls back to `PinnedRing::direct()`, which synchronizes the stream before returning.
- The successful DFlash2 inference therefore does **not** by itself prove that the pinned allocation branch succeeded: the synchronous fallback can also return success. There is no success log emitted by this header. Nor do the existing three runtime logs provide direct proof of which branch was used.

**Assessment:** `PinnedRing` is a more relevant next investigation than the conditional shared-KV pool for a normal single-GPU prompt. Its real prefill call sites are located. Runtime entry into a particular call site and successful pinned-slot allocation are still **NOT VERIFIED**; do not mark PASS solely from the successful inference. If pursued, the diagnostic must distinguish pinned-slot success from the direct synchronous fallback, and must use a separate build/package/profile while preserving the validated DFlash2 artifacts.

### B. Shared KV pool — conditional batch feature, not the default single-request path

**Source identity:** `engine/src/program/generate.cpp`, blob `18a3684b838d62599159632cd81b6f3f4c7d7170`.

- `generate.cpp:1260`: the engine's default `o.batch` is 0.
- `generate.cpp:9035-9038`: `shared_kv_want` requires the feature enabled (or an applicable platform-specific default), `o.serve`, `o.batch >= 2`, `o.kv_resident <= 0`, no QSA elastic KV, no same-device split, and at least one QSA layer.
- Therefore, unless the DFlash2 profile explicitly configured batch >= 2 and satisfied the other predicates, this path could not have been active in that run. The report does not record a batch override.
- **Priority:** do not make Shared KV the next test until the existing profile's actual batch setting is confirmed. It is not a generic requirement for the already-passing single-request DFlash2 result.

### C. Conversation running-state checkpoints — conditional on checkpoint events

**Source identities**
- `engine/src/core/conversation_state.cpp`, blob `d6727791cd73d8c5be2603ade3c92c817e532989`.
- Activation/call logic in `engine/src/program/generate.cpp`, blob `18a3684b838d62599159632cd81b6f3f4c7d7170`.

- `generate.cpp:1330`: default `prompt_cache = 6`.
- `generate.cpp:1371-1372`: default `prompt_cache_every = 16384`; `prompt_cache_tail = false`.
- `generate.cpp:17634`: `checkpoint_at()` does nothing unless `o.prompt_cache > 0` and the checkpoint position is at least one token.
- `generate.cpp:17857-17860`: periodic checkpoints require `prompt_cache_every > 0`; the optional near-tail checkpoint additionally requires `prompt_cache_tail`.
- Consequently, a successful normal response or the reported conversation-cache capacity does not alone prove that the `conversation_state.cpp` checkpoint save/restore path ran. The request must hit a checkpoint event, and the profile can override these defaults.

**Priority:** after confirming the profile's checkpoint options and the observed prompt length, decide whether the existing run could have triggered this path. Do not equate the conversation-cache capacity with proof of a running-state checkpoint.

### Sequencing decision

1. Keep Q4S and NativeHead `to_host()` unverified; do not make either one the immediate test based on the previous NO_MATCH.
2. Prioritize a precise PinnedRing coverage decision, because its main ring is part of the ordinary prefill implementation and has concrete Q4Lite prefill call sites. Prove pinned allocation separately from the safe synchronous fallback.
3. Defer Shared KV unless the exact test profile used `--batch >= 2`.
4. Defer `conversation_state` until the prompt-cache/checkpoint trigger is established from the profile and request.
5. All diagnostic work must use separate artifacts; preserve the validated DFlash2 build, ZIP, profile, and logs.


## 12. Opt-in PinnedRing runtime instrumentation added (2026-12-21)

**Purpose:** distinguish successful use of pinned ring slots from the existing safe synchronous direct-copy fallback during the same Qwen4/DFlash2 workload. This is diagnostic instrumentation only. It does not force the pinned path and does not change model/profile defaults.

**Source edits on this branch**
- `engine/include/strata/core/pinned_ring.hpp`, final blob SHA `80caf224421417c6815cbe255117c5c22804829c`.
  - Added opt-in trace gate `STRATA_PINNED_RING_TRACE=1`.
  - Counts successful and failed `cudaHostAlloc` calls, event creation/wait failures, H2D transfers successfully queued from pinned slots, D2H transfers using a pinned slot, no-slot synchronous fallbacks, pinned-slot event-record fallback synchronizations, and transfer failures.
  - Emits one compact per-ring summary from `release()` only when tracing is enabled and at least one counter is nonzero.
- `engine/src/prefill/prefill.cpp`, final blob SHA `066180f05d9a2caea5cb56d52e6acef9b11e964e`.
  - The image-row path uses `acquire()/submit()` directly and had its own manual direct-copy fallback. That fallback now also increments the owning ring's synchronous-fallback and transfer-failure counters, so it is not omitted from the report.

**Source commits**
- Header counters/report: `30d0395bbc017b10b53fa3db7c3e9ff11d74041b`.
- Prefill image-row fallback accounting: `9e74bf8ca988d485f41d64f18685c27d25667f72`.
- Event wait failure accounting: `033627372c65ef351f831ff4c6e92fb6a822f2ba`.
- Direct-fallback transfer error accounting: header `2435d3d06dfc5762915f311ae3022ba72285360b`, prefill `bd485bc92750c8dad0b13cdb7a5ba78757c5e6f2`.

**Expected summary format**
```text
strata: PinnedRing device=N alloc_ok=N alloc_fail=N event_fail=N h2d_pinned=N d2h_pinned=N sync_fallback=N event_sync=N transfer_fail=N
```

Counter meaning:
- `h2d_pinned`: successful H2D submissions where a pinned slot existed and its completion event was successfully recorded. This is the decisive positive evidence that the ring's pinned async upload path was used.
- `sync_fallback`: the no-slot/pageable direct-copy fallback was selected (including the image-row special case).
- `alloc_ok/alloc_fail`: host pinned allocation outcomes; `event_fail`: event create/wait failures; `event_sync`: a pinned-slot copy had to use stream synchronization because event recording failed.
- `d2h_pinned`: D2H used a pinned staging slot; D2H remains synchronously drained by design.
- `transfer_fail`: a ring transfer failed, including the direct image-row fallback.

**State:** source instrumentation committed to the fork and re-read. **NOT BUILT / NOT RUNTIME-TESTED.** The trace is inactive unless the engine process starts with `STRATA_PINNED_RING_TRACE=1`. Build/package must use new, isolated output directories; preserve the validated DFlash2 package, profile, logs, and earlier builds. The first runtime validation must use the existing Qwen4-35B-A3B Q4_K_XL plus DFlash2 configuration, not a different model.


## 13. Development environment separation — mandatory workflow note (corrected 2026-12-21)

The project uses exactly **two virtual machines**. Do not introduce a third PC/workstation environment into the workflow.

1. **Linux VM — interaction, GitHub and Codespaces**
   - The user chats with ChatGPT from this VM.
   - GitHub is accessed from this VM.
   - GitHub Codespaces is used online inside GitHub for repository checkout, branch/status operations, source inspection and edits, commits, and journal/report updates.
2. **Windows VM: VM-Strata-Windows — build and runtime**
   - Contains TheRock/ROCm, the Windows toolchain, Strata installations, source/build locations, runtime profiles, models and test artifacts.
   - All Windows HIP compilation, packaging, device self-tests and Hyper-V GPU-PV runtime tests on the RX 6900 XT happen here.

**Normal transfer loop:** prepare and commit source/documentation in Codespaces on the Linux VM; transfer/download the required branch source or package from GitHub to VM-Strata-Windows using the user's established transfer method; compile and test in VM-Strata-Windows; report actual results back to the fork from Codespaces on the Linux VM.

**Command-placement rule:** label every command with its target VM/environment. GitHub/Codespaces commands belong to the Linux VM's Codespaces session. PowerShell, Windows paths, TheRock, build, packaging and runtime commands belong only to VM-Strata-Windows. Do not tell the user to run a Windows VM command in the Linux VM terminal. Do not assume a shared filesystem between the two VMs.

This corrected note supersedes the earlier inaccurate reference to a physical PC/browser as a separate environment.

## 14. PinnedRing diagnostic build and runtime test — plan recorded before execution (2026-12-21)

### Objective and boundaries

Exercise the main single-GPU QLite prefill PinnedRing using the already established **Qwen4-35B-A3B Q4_K_XL model plus its separate DFlash2 pack** on the RX 6900 XT GPU-PV guest. This is a targeted diagnostic run, not a repeat DFlash2 benchmark and not a model change.

The purpose is to determine whether the actual prefill workload obtains pinned ring slots and submits asynchronous H2D copies, or whether it completes through the existing synchronous direct-copy fallback. A successful response alone is not sufficient evidence for either path.

No changes are permitted to the validated DFlash2 source/build directories, ZIP, extracted package, runtime profile, model, DFlash2 pack, or historical logs. All source/build/package/profile/log/runtime paths for this diagnostic run are separate.

### Source and instrumentation identity

- Branch: test/dflash2-guarded-host-buffers-0.2.36.1.
- Main ring implementation: engine/include/strata/core/pinned_ring.hpp, blob SHA 80caf224421417c6815cbe255117c5c22804829c.
- Image-row direct-fallback accounting: engine/src/prefill/prefill.cpp, blob SHA 066180f05d9a2caea5cb56d52e6acef9b11e964e.
- The opt-in trace is enabled only when the engine process has STRATA_PINNED_RING_TRACE=1. The source instrumentation does not force the pinned path and does not change default behavior.
- Main single-GPU prefill owner and call sites are traced in section 11A: QSA step records, routing tables, group bounds, weight-stationary tables, pageable PLE rows, routed-ID D2H and image-row gather/fallback.
- The peer-prefill ring at prefill.cpp:1592 is a separate multi-GPU path and is not the target of this single-GPU run.

### Isolated source and build plan — Windows VM only

To preserve existing outputs, transfer the current branch source from Codespaces on the Linux VM into a fresh source root on VM-Strata-Windows:

C:\S2361\pinned-ring-trace-20261221\Strata

This fresh root also isolates the build script's hard-coded Vision build directories from any existing source/build tree.

Reuse the already installed TheRock environment without reinstalling it:

- ROCM_VENV=C:\Strata-src\.rocm-win
- STRATA_ROCM_KEEP=1
- STRATA_HIP_ARCHS=gfx1030
- STRATA_VISION_HIP_ARCHS=gfx1030
- STRATA_CMAKE_EXTRA=-DSTRATA_GEOMETRY=q4_lite
- CMAKE_BUILD_PARALLEL_LEVEL=4
- STRATA_NO_VISION and STRATA_NO_SPLIT remain unset, matching the known-good package composition.

Use new output directories:

- BUILD_DIR=C:\S2361\pinned-ring-trace-20261221\Strata\build-hip-win-q4-lite-pinned-ring-trace-20261221
- DIST_DIR=C:\S2361\pinned-ring-trace-20261221\Strata\dist-q4-lite-pinned-ring-trace-20261221
- ZIP: dist-q4-lite-pinned-ring-trace-20261221\strata-windows-x64-hip.zip
- Extracted test package: C:\S2361\pinned-ring-trace-20261221\verify-package

Use the repository's verified script, not a hand-built CMake command:

terminal\tools\hip\build_windows.bat

Build command pattern, from the isolated source root, is the previously validated invocation:

& "$src\terminal\tools\hip\build_windows.bat" 2>&1 | Tee-Object -FilePath "$src\build-hip-win-q4-lite-pinned-ring-trace-20261221.log"

Expected configuration remains Windows HIP, gfx1030, TheRock 10.2.0a20260930 and q4_lite. The expected engine version is 0.1.88; the produced package identity and SHA-256 must be recorded from the actual build, not assumed.

### Runtime profile and procedure — Windows VM only

Create a new profile by copying the known-good DFlash2 profile, never editing it in place:

- Source profile: C:\S2361\strata-qwen4-dflash2-guarded-164320279.json
- New profile: C:\S2361\strata-qwen4-dflash2-pinned-ring-trace-20261221.json
- Point the new profile to the newly extracted engine and new engine log:
  C:\S2361\strata-0.1.88-pinned-ring-trace-20261221.log
- Keep the same Qwen4-35B-A3B Q4_K_XL model, DFlash2 pack, draft mode, spec=6, draft-conf=0.35, context and CPU Vision selection. Do not alter model or DFlash2 settings to manufacture a different workload.
- Use isolated runtime directories:
  C:\S2361\runtime-pinned-ring-trace-20261221
  C:\S2361\draft-costs-pinned-ring-trace-20261221
- Use a new local server port: 18094.
- Start the engine process with STRATA_PINNED_RING_TRACE=1. Do not set STRATA_TEST_PAGEABLE; the aim is to observe the normal pinned allocation policy, not force the fallback.

Procedure:
1. Build with the verified build_windows.bat script and the isolated paths above.
2. Extract the new ZIP to the isolated package directory and run strata-device.exe --selftest. Require PASS before runtime.
3. Start the server from the branch's terminal directory with the copied diagnostic profile and port 18094. Capture combined output to the new diagnostic server log.
4. Send one ordinary, short text-generation request through the existing Qwen4/DFlash2 configuration. This request is only to exercise prefill and collect ring evidence; do not treat its speed as a benchmark or repeat the earlier 9,571-token workload.
5. Stop the server cleanly with Ctrl+C so the PinnedRing destructor/release path emits its final per-ring summary. Preserve the full build, server and engine logs.

### Evidence and result classification

Expected summary:

strata: PinnedRing device=N alloc_ok=N alloc_fail=N event_fail=N h2d_pinned=N d2h_pinned=N sync_fallback=N event_sync=N transfer_fail=N

- PASS for the pinned asynchronous H2D path requires h2d_pinned > 0. Record alloc_ok, alloc_fail, event_fail, sync_fallback, event_sync and transfer_fail as observed. A nonzero sync_fallback can coexist with PASS if at least one pinned H2D submission succeeded; describe the mixed behavior accurately.
- If h2d_pinned is zero but sync_fallback is positive, the diagnostic proves only fallback use; the pinned async path remains NOT VERIFIED unless the counters specifically establish why it was unavailable.
- alloc_fail > 0 or event_fail > 0 is evidence of a pinned allocation/event setup problem, but is not by itself proof that the synchronous fallback failed.
- transfer_fail > 0 is a transfer failure and must be recorded as FAIL for the corresponding transfer path.
- If no PinnedRing summary appears, record NOT VERIFIED; do not infer success from the inference alone.
- Record the actual commands, package size/SHA-256, self-test output, runtime output, summary counters, and PASS/FAIL/NOT YET EXERCISED result after execution.

**Current state:** source instrumentation is committed and present in the branch; this plan is documented. The diagnostic build and runtime test are **NOT YET EXERCISED**. No new build, package, profile, or inference has been created or launched in this session.


## 15. Codespaces branch preflight before PinnedRing transfer (2026-12-21)

**Environment:** Linux VM → GitHub Codespaces.

The first read-only Codespaces preflight was run before preparing the source transfer:

```text
git status --short --branch && git rev-parse HEAD
## test/windows-hip-registered-pages-0.2.36.1...origin/test/windows-hip-registered-pages-0.2.36.1
1643202790c492d4c82e0671b3e908e8ace1993e
```

- Working tree: clean (no short-status file entries).
- Checked-out branch: `test/windows-hip-registered-pages-0.2.36.1`, which is not the required PinnedRing work branch.
- Required branch: `test/dflash2-guarded-host-buffers-0.2.36.1`.
- No source edits, branch switch, archive creation, transfer, build, package, profile modification, or inference has been performed as part of this preflight.
- **Disposition:** do not prepare/transfer source from the current branch. First fetch origin and switch the Codespace checkout to the required branch, then verify its HEAD and clean status before creating the source archive.
- This preflight does not change any GPU-PV test result; PinnedRing remains **PLAN DOCUMENTED; NOT BUILT / NOT RUNTIME-TESTED**.


### 15.1 Codespaces fetch completed (2026-12-21)

**Environment:** Linux VM → GitHub Codespaces.

The user executed `git fetch origin`; it completed successfully and fetched the required remote work branch:

```text
* [new branch]          test/dflash2-guarded-host-buffers-0.2.36.1 -> origin/test/dflash2-guarded-host-buffers-0.2.36.1
```

The fetch also updated the currently checked-out branch's remote-tracking ref and `origin/main`, and discovered the listed reference/test branches. No local branch switch or source transfer has yet been performed. Next, inspect whether a local branch named `test/dflash2-guarded-host-buffers-0.2.36.1` already exists; then switch/create the tracking branch without overwriting local work.


### 15.2 Codespaces branch availability check (2026-12-21)

**Environment:** GitHub Codespaces online, terminal at `/workspaces/Strata`.

The user executed:

```text
git branch --list test/dflash2-guarded-host-buffers-0.2.36.1
```

The command returned no output. This means the target branch is not currently checked out as a local working branch inside this Codespace; the preceding `git fetch origin` confirmed that its remote-tracking ref `origin/test/dflash2-guarded-host-buffers-0.2.36.1` exists. No Windows VM or separate physical-PC Git environment is involved. Next action: create/switch the Codespace working branch to track that fetched origin branch with `git switch --track origin/test/dflash2-guarded-host-buffers-0.2.36.1`, then verify branch and HEAD in Codespaces.


### 15.3 Codespaces switched to the required work branch (2026-12-21)

**Environment:** GitHub Codespaces online, `/workspaces/Strata`.

The user executed:

```text
git switch --track origin/test/dflash2-guarded-host-buffers-0.2.36.1
Switched to a new branch 'test/dflash2-guarded-host-buffers-0.2.36.1'
```

The Codespace working branch is now the required PinnedRing work branch and tracks the fetched `origin/test/dflash2-guarded-host-buffers-0.2.36.1`. No source archive or file transfer has been prepared yet. Next, verify Codespaces working-tree status and compare local HEAD against the remote-tracking HEAD before packaging source for VM-Strata-Windows.


### 15.4 Codespaces fetched the newly advanced work branch (2026-12-21)

**Environment:** GitHub Codespaces online, `/workspaces/Strata`.

After switching to the required tracking branch, the user executed `git fetch origin`. The output confirms that the remote-tracking ref advanced from the earlier preflight documentation commit to the current work-branch commit:

```text
From https://github.com/denosys/Strata
   c102a5f37..95686e694  test/dflash2-guarded-host-buffers-0.2.36.1 -> origin/test/dflash2-guarded-host-buffers-0.2.36.1
```

This synchronized the new journal updates made during the Codespaces branch handoff. No source transfer, source edit, build, package, profile modification, or runtime test has occurred yet. Next, inspect the Codespace working-tree status and compare its checked-out HEAD with its origin-tracking ref. Since any later journal updates on GitHub advance the branch again, refetch before preparing the final source archive.


## 16. GitHub source archive downloaded to VM-Strata-Windows — checksum observed (2026-12-21)

**Environment:** `VM-Strata-Windows`, PowerShell; downloaded file located in the VM user's Downloads folder.

The user ran `Get-FileHash ... -Algorithm SHA256` on the ZIP downloaded using the GitHub archive URL for commit `bfb07e557b64bbb8224b259d11a640d832a837db`. PowerShell returned:

```text
Algorithm       Hash
SHA256          863172859E51D148D7C94918353FD28E4ED15E55500261F8E187D46246EF3288
```

**Interpretation / limitation:** this is the observed checksum of the downloaded ZIP bytes. It is expected that a GitHub-generated archive can have a different checksum from a separate ZIP made with `git archive`, because they are separately generated archive files. However, the checksum alone does **not** prove that the ZIP's extracted file contents match commit `bfb07e557b64bbb8224b259d11a640d832a837db`. That identity remains **NOT YET VERIFIED** until the archive root/listing and representative tracked source files are checked against the GitHub commit.

No extraction, build, package, profile modification, or runtime test has been performed yet. The known-good DFlash2 artifacts remain untouched. Next step: inspect the archive listing in Downloads, confirm its top-level directory, then extract into the dedicated isolated path from section 14 and verify the source identities before compiling.



### 16.1 Downloaded archive listing inspected (2026-12-21)

**Environment:** `VM-Strata-Windows`, PowerShell; archive in the VM user's Downloads folder.

The user inspected the first entries with `tar -tf ... | Select-Object -First 8`. The output began:

```text
Strata-bfb07e557b64bbb8224b259d11a640d832a837db/
Strata-bfb07e557b64bbb8224b259d11a640d832a837db/.gitattributes
Strata-bfb07e557b64bbb8224b259d11a640d832a837db/.github/
Strata-bfb07e557b64bbb8224b259d11a640d832a837db/.github/CONTRIBUTING.md
Strata-bfb07e557b64bbb8224b259d11a640d832a837db/.github/FUNDING.yml
Strata-bfb07e557b64bbb8224b259d11a640d832a837db/.github/ISSUE_TEMPLATE/
Strata-bfb07e557b64bbb8224b259d11a640d832a837db/.github/ISSUE_TEMPLATE/amd_split_report.yml
Strata-bfb07e557b64bbb8224b259d11a640d832a837db/.github/ISSUE_TEMPLATE/benchmark.yml
```

This confirms that the downloaded ZIP is readable and has the expected single top-level GitHub archive directory. It does not yet verify individual source-file contents against their Git blob identities.

**Disposition:** archive structure check PASS. Source identity remains NOT YET VERIFIED. Next step is extraction into a fresh isolated directory, with a guard against overwriting an existing path, followed by exact Git blob-hash checks for the two PinnedRing-instrumented source files before building.


## 17. Upstream Strata 0.2.37 release impact assessment (2026-12-21)

**Release checked:** `Niko1221/Strata`, tag `v0.2.37`, published 2026-12-21 18:16:16 UTC. The annotated tag resolves to source commit `7c98495a367b22cd968bb46f0a474058dbaf377b`. Release notes identify App 0.2.37, Control 0.1.89 and Qwen4-35B-A3B engine 0.1.89. The release contains a Windows x64 HIP Q4-Lite package asset (`strata-q4-lite-0.1.89-windows-x86_64-hip.tar.gz`, 855,035,499 bytes; published SHA-256 `ed787a50c714c7f2b7a191548d62dcd8ad63e4f8665c5a7df0aaeed24374efde`).

### Source comparison relevant to the in-progress PinnedRing diagnostic

- Upstream `v0.2.37` `engine/include/strata/core/pinned_ring.hpp` blob SHA is `6e3757a7415757422a842c01731ea04d42ee8528`. This is the same uninstrumented PinnedRing base blob from which this branch's diagnostic counters were added (instrumented branch blob `80caf224421417c6815cbe255117c5c22804829c`). The underlying PinnedRing allocation/slot/event algorithm is therefore byte-identical to the source base used by this targeted diagnostic.
- Upstream `v0.2.37` `engine/src/prefill/prefill.cpp` blob SHA is `bbb2e6edaaade61dc19a8737e216e693d793ead0`. It still owns and uses the main single-GPU `core::PinnedRing up_ring`, and the pageable image-row path still uses `acquire()` / `submit()` with the synchronous `PinnedRing::direct()` fallback. Call-site line numbers have moved and the file has other changes; do not claim this 0.2.36.1 run validates all of 0.2.37.
- Important compatibility finding: upstream `v0.2.37` `engine/src/core/dflash2.cpp` blob `03a91f2617694fc891d14782f7e72d7e07ce8137` does **not** contain this branch's Windows HIP `pinned_host()` wrapper that routes mapped DFlash2 host allocations through `strata::core::host_alloc_guarded`. The current diagnostic branch file blob `8608bbc96513341d4f0d2d787dee26e3ab80c8c6` does contain it. Do not silently replace the test source with unmodified v0.2.37 while retaining the DFlash2 GPU-PV profile; that would drop the already-validated host-allocation workaround.
- The release includes a prebuilt Windows HIP artifact, but it does not contain this branch's opt-in PinnedRing trace counters. It cannot provide the decisive `h2d_pinned` evidence by itself.

### Decision

The already-prepared isolated build from the 0.2.36.1 diagnostic branch remains a valid, narrowly scoped test of that version's PinnedRing implementation on the user's GPU-PV guest. **Do not cancel or discard the build solely because v0.2.37 was released.** Complete this test with its existing guarded DFlash2 code and opt-in trace, and report it strictly as a 0.2.36.1 result—not as a v0.2.37 validation.

Any later v0.2.37 diagnostic run must be a separate source/build/package/profile. It must port both (1) the PinnedRing trace instrumentation to the updated prefill call sites and (2) the Windows HIP DFlash2 `host_alloc_guarded` wrapper, then verify the resulting source changes and package independently. No existing build, ZIP, profile, logs, model or known-good DFlash2 result is to be overwritten.

**Current in-progress test status unchanged:** PinnedRing diagnostic build/runtime on 0.2.36.1 remains NOT YET EXERCISED until the actual build and runtime output are received.


## 18. PinnedRing isolated build/package and device self-test — PASS (2026-12-21)

**Environment:** `VM-Strata-Windows` (Windows 11 Enterprise 26H2, Hyper-V GPU-PV guest).

### Source identity transferred from GitHub

- Source archive: GitHub-generated ZIP for commit `bfb07e557b64bbb8224b259d11a640d832a837db`.
- Downloaded ZIP SHA-256: `863172859E51D148D7C94918353FD28E4ED15E55500261F8E187D46246EF3288`.
- Extracted source root: `C:\S2361\pinned-ring-trace-20261221\Strata`.
- Git blob hash verification in the extracted source tree:
  - `engine/include/strata/core/pinned_ring.hpp`: `80caf224421417c6815cbe255117c5c22804829c` — exact match.
  - `engine/src/prefill/prefill.cpp`: `066180f05d9a2caea5cb56d52e6acef9b11e964e` — exact match.
- Both hashes match the diagnostic blobs recorded in section 14.

### Build

- Result reported by the user: `Done: C:\S2361\pinned-ring-trace-20261221\Strata\dist-q4-lite-pinned-ring-trace-20261221\strata-windows-x64-hip.zip`.
- Build script: `terminal\tools\hip\build_windows.bat`.
- Isolated build directory: `C:\S2361\pinned-ring-trace-20261221\Strata\build-hip-win-q4-lite-pinned-ring-trace-20261221`.
- Isolated distribution directory: `C:\S2361\pinned-ring-trace-20261221\Strata\dist-q4-lite-pinned-ring-trace-20261221`.
- ZIP size: `141071482` bytes.
- ZIP SHA-256: `78D81BD22D04E788927718DC632B70F16A1B8986168153B2522F148ACC99DB75`.
- Build/package outcome: **PASS (reported completion; no build error output reported)**.
- Build log path: `C:\S2361\pinned-ring-trace-20261221\Strata\build-hip-win-q4-lite-pinned-ring-trace-20261221.log`.

### Extraction and device self-test

- Extracted package: `C:\S2361\pinned-ring-trace-20261221\verify-package`.
- User ran `strata-device.exe --selftest` from that directory.
- Relevant actual output:
  - `device 0: AMD Radeon RX 6900 XT`
  - `HIP arch gfx1030 wave32 (compiled for gfx1030)`
  - `HIP runtime ...\amdhip64_7.dll` loaded from the extracted package.
  - Device memory plan reported `FITS`.
  - Arena allocation: 0.062 GiB; two 1 MiB allocations succeeded.
  - Required over-allocation was refused.
  - Final line: `strata-device selftest OK`.
- Device self-test outcome: **PASS** for the isolated Windows HIP `gfx1030` package on the Hyper-V GPU-PV guest.

### Current scope and next action

- This completes the isolated build/package and device-selftest gates; it does **not** yet prove that the engine runtime used PinnedRing pinned asynchronous H2D transfers.
- PinnedRing runtime trace remains **NOT YET EXERCISED**.
- Next: create a separate diagnostic profile by copying the known-good DFlash2 profile and changing only the engine executable path, engine log path, and isolated runtime/draft-cost directories as specified in section 14. Preserve the same Qwen4-35B-A3B Q4_K_XL model, separate DFlash2 pack, CPU Vision selection, context and DFlash2 settings. Start the engine with `STRATA_PINNED_RING_TRACE=1`, do not set `STRATA_TEST_PAGEABLE`, send one short ordinary text request, then stop cleanly with Ctrl+C to emit the PinnedRing summary.
- No known-good DFlash2 build, ZIP, profile, logs, model or draft pack was modified.


## 19. Corrected PinnedRing isolation: plain Qwen4 run, no DFlash2 (2026-12-21)

### Correction to the initial runtime profile plan

The first diagnostic profile `C:\S2361\strata-qwen4-dflash2-pinned-ring-trace-20261221.json` was created as a copy of the validated DFlash2 profile. The user inspected it and correctly pointed out that this combined the PinnedRing diagnostic with an active DFlash2 drafter. **That profile has not been started and must not be used.** The original known-good DFlash2 profile remains untouched.

The original §14 plan's instruction to reuse DFlash2 for the PinnedRing runtime check is superseded by this section. The pinned-ring diagnostic does not need to exercise DFlash2 at the same time.

### Source-level reason the test can be separated

- The main QLite `Prefill::Impl` owns its own `core::PinnedRing up_ring` in `engine/src/prefill/prefill.cpp:1926` (instrumented branch blob `066180f05d9a2caea5cb56d52e6acef9b11e964e`).
- Normal QLite prompt-prefill call sites use that ring for pageable routing-table uploads, group bounds, weight-stationary tables, PLE rows and other prompt data (see §11A).
- In `engine/src/program/generate.cpp`, the main prefill is initialized and `prefill.run(...)` executes in the prompt-processing path; optional DFlash2 tap setup is a separate conditional guarded by `use_df2`. PinnedRing is therefore exercised by the ordinary Qwen4 Q4-Lite prompt prefill without loading a DFlash2 drafter.
- `terminal/strata_control/drafting.py` explicitly defines `drafting: "off"` as no MTP and no DFlash2. For Q4-Lite it strips DFlash2 and MTP drafter flags.
- On non-Metal HIP, the engine's `--spec` default is `0` (plain decode). The existing DFlash2 profile had `--spec 2` in `args` and `--spec 6` in `user_args`; retaining those values would leave speculative-window behavior in the diagnostic even if the DFlash2 pack were detached. Therefore the clean PinnedRing profile must remove `--spec` from both arrays and remove the DFlash2-specific `--draft-conf` from `user_args`.

### Corrected profile to use

Create a new profile from the untouched reference profile, with these exact differences only:
- `exe`, `cwd`, CPU Vision executable, log and manifest paths point to the isolated PinnedRing package/run.
- `drafting = "off"`; remove the `dflash2` property.
- Remove `--spec` and its value from `args`, `args_written`, and `user_args`; remove `--draft-conf` and its value from `user_args`. Keep the user's `--vram-reserve-mib 512`.
- Retain the same Qwen4-35B-A3B Q4_K_XL model files, native GGUF, expert profile, KV settings, context, CPU Vision (`gpu=false`), GPU selection and other non-drafter configuration.
- Use isolated runtime and draft-cost directories and port 18094 as in §14.
- Start the engine with `STRATA_PINNED_RING_TRACE=1`; do not set `STRATA_TEST_PAGEABLE`.
- Send one short ordinary text request. This is solely a prefill/PinnedRing diagnostic; it is not a DFlash2 test or performance benchmark.
- Stop with Ctrl+C to emit the final PinnedRing summary.

**Evidence criterion unchanged:** `h2d_pinned > 0` proves at least one successful pinned asynchronous H2D submission. Record fallback and error counters separately. The DFlash2 feature remains independently **PASS** from the earlier test; it is neither repeated nor part of this PinnedRing diagnostic.

**Current state:** the DFlash2-based diagnostic copy was created but never started; it is superseded. The corrected plain-Qwen4 PinnedRing profile is not yet created and runtime remains **NOT YET EXERCISED**.


## 20. PinnedRing runtime attempt on plain Qwen4 — NOT VERIFIED (2026-12-21)

### Runtime configuration and launch correction

- Runtime profile: `C:\\S2361\\strata-qwen4-pinned-ring-trace-20261221.json`.
- Isolated package: `C:\\S2361\\pinned-ring-trace-20261221\\verify-package`; engine reported version `0.1.88`.
- Server port: `18094`.
- Diagnostic environment: `STRATA_PINNED_RING_TRACE=1`; `STRATA_TEST_PAGEABLE` was not set.
- Runtime remained plain Qwen4: `drafting = off`, no `dflash2` property, CPU Vision, same Qwen4 Q4_K_XL model and the previously recorded non-drafter configuration.
- **Correction to §19:** the first launch rejected the native IQ pack because `--spec` was absent. The engine's native-pack validation requires `--spec T` with `T >= 2`; the working profile therefore includes `--spec 2` in the engine arguments. This is a native IQ-pack requirement, not evidence that DFlash2 was attached. The earlier §19 instruction to remove `--spec` is superseded.
- The successful profile retained the user's `--vram-reserve-mib 512` setting.

### Actual runtime evidence

- Engine started and reached READY on port 18094. Engine log: `C:\\S2361\\strata-0.1.88-pinned-ring-trace-20261221-attempt2.log`.
- One ordinary ASCII text request was submitted as UTF-8 JSON. The request completed:
  - Prompt: 33 tokens, 571 ms, 57.7 tokens/s.
  - Generation: 48 tokens, 1793 ms, 26.8 tokens/s.
  - Server output: `drafts accepted 4 of 5` (recorded as a raw runtime observation; it is not used as proof of DFlash2).
- The engine reported `R4 hit path ON`, all 40/40 prompt layers on int8 kernels, and an AMD RX 6900 XT GPU runtime. This confirms the request used the GPU-backed model path, but does not establish PinnedRing transfer counters.
- After the user stopped the server, `Get-Process strata` returned no process. The engine log and the server log `C:\\S2361\\strata-pinned-ring-server-20261221-attempt2.log` contained no `PinnedRing` summary.
- The expected release summary and its counters (`h2d_pinned`, `d2h_pinned`, `sync_fallback`, `event_sync`, `transfer_fail`, etc.) were therefore not captured.

### Outcome

- Runtime launch and one-request inference: **PASS**.
- GPU-backed Qwen4 inference: **PASS** (as reported by the engine log).
- PinnedRing asynchronous pinned H2D evidence: **NOT VERIFIED**. No `h2d_pinned` value was emitted; it is not valid to infer either a positive or zero count.
- PinnedRing transfer-error status: **NOT VERIFIED**. No `transfer_fail` value was emitted.
- Overall PinnedRing runtime diagnostic: **NOT VERIFIED**, not FAIL. The process is stopped and was not restarted; no further runtime result is claimed.
- No known-good DFlash2 profile, package, model, or DFlash2 test result was modified.
