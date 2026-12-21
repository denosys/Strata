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

1. First recover Q4S/NativeHead evidence from the already existing DFlash2 and base-run logs; do not rebuild or rerun anything for that purpose.
2. If Q4S logs prove a positive `pin_tier()` allocation, update its status to PASS for that exact run/configuration; if they show it was not selected or was off, keep it open and design an isolated test from the predicates above.
3. Then address NativeHead `to_host()` as a separate fallback path; do not confuse it with initial host placement or the already-passing VRAM placement.
4. Only after these clarifications continue with `pinned_ring`, `shared_kv_pool`, and `conversation_state`.

No runtime test, build, profile modification, or change to the known-good artifacts was performed during this investigation.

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
