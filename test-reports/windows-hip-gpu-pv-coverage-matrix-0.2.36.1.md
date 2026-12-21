# Windows HIP / Hyper-V GPU-PV — coverage matrix after DFlash2

**Updated:** 2026-12-21  
**Repository:** `denosys/Strata`  
**Branch:** `test/dflash2-guarded-host-buffers-0.2.36.1`

This file consolidates the results recorded in:
- `test-reports/windows-hip-gpu-pv-0.2.36.1.md`
- `test-reports/windows-hip-gpu-pv-dflash2-0.2.36.1.md`

It also carries forward the explicit untested-path list from the 2026-12-20 discussion in upstream issue #10086, updated for the DFlash2 pass completed on 2026-12-21.

**Follow-up execution journal:** [windows-hip-gpu-pv-follow-up-journal-2026-12-21.md](windows-hip-gpu-pv-follow-up-journal-2026-12-21.md). All subsequent investigations, commands, profiles, outputs and outcomes are recorded there.

## Verified on the RX 6900 XT GPU-PV guest

| Area | Evidence | Status |
|---|---|---|
| Windows HIP device discovery / `gfx1030` | `strata-device --selftest` passed | PASS |
| Qwen4-35B-A3B text inference, Strata 0.2.36.1 / engine 0.1.88 | Server READY; observed 2,000-token generation at 35.7 tok/s | PASS |
| Vision CPU image-input path | End-to-end screenshot text recognition | PASS |
| Vision HIP image-input path | `strata-vision-hip.exe` explicitly selected; end-to-end screenshot recognition | PASS (functional; no quantified per-process GPU utilization) |
| NativeHead output weight | Manifest reports `head / output.weight` held in VRAM | PASS for VRAM-resident path |
| Non-resident expert page registration | 80 ranges, 9.09 GiB pinned, 40/40 layers with PCIe share | PASS for tested pin-by-need path |
| Doorbell | Registered Windows pages passed running-kernel handshake | PASS |
| GPU expert execution/cache | Resident expert cache computed on GPU; 4,557 slots / 8.87 GiB in recorded 0.1.88 run | PASS |
| KV pinned RAM | 1.29 GiB reported in recorded run | PASS |
| DFlash2 | Qwen4 inference completed with DFlash2 alone; server READY; 9,571 generated tokens at 50.3 tok/s | PASS |

For the DFlash2 test, see `test-reports/windows-hip-gpu-pv-dflash2-0.2.36.1.md`. It used the guarded-host-buffer patch in `engine/src/core/dflash2.cpp`, Windows HIP `gfx1030`, engine 0.1.88, and the CPU Vision reader. The earlier separate Vision HIP functional pass remains documented in the base 0.2.36.1 report.

## Specific code paths still not exercised

The following list was explicitly recorded on 2026-12-20 in upstream issue #10086 as not exercised by the then-current GPU-PV run. DFlash2 has since been tested successfully and is therefore removed from the open list.

| Path | Current status | Important distinction |
|---|---|---|
| `Q4sExpertSource::pin_tier()` (`expert_source.cpp:7938`; caller `program/generate.cpp:12073`) | NOT VERIFIED — applicability/runtime selection unconfirmed | This is an internal Strata expert-source code path, **not a model name**. The tested configuration remains Qwen4-35B-A3B Q4_K_XL with a separate DFlash2 draft pack. The three-log NO_MATCH does not prove whether this path applies to that model/configuration, whether it was selected, or whether allocation failed. Do not substitute a model or launch a test until applicability is established from the exact model metadata/layout. |
| `NativeHead::to_host()` (`native_head.cpp:336`; callers `program/generate.cpp:11331`, `:12189`) | NOT VERIFIED — NO_MATCH in all 3 searched prior logs | No matching placement/spill evidence was found. The manifest still gives PASS only for the separate VRAM-resident output-head path; it does not prove `to_host()` ran. |
| `pinned_ring` | NOT YET EXERCISED | No GPU-PV runtime test recorded. |
| `shared_kv_pool` | NOT YET EXERCISED | No GPU-PV runtime test recorded. |
| `conversation_state` | NOT YET EXERCISED | No GPU-PV runtime test recorded. |
| DFlash2 | PASS on 2026-12-21 | See the dedicated DFlash2 report. |

These paths should be tested deliberately and independently where possible. Do not infer their behavior from the successful Qwen4/DFlash2 run.

## Broader scope not established

The two runtime reports describe a single Windows 11 Hyper-V GPU-PV guest with an AMD RX 6900 XT (`gfx1030`). They do not establish:

- compatibility with other model families;
- compatibility with other quantizations or engine geometries;
- compatibility with other GPU architectures or AMD cards;
- repeated controlled performance results for Vision HIP;
- independent per-process GPU utilization or a kernel trace for Vision HIP;
- the Tauri Desktop App, Node host, and packaged Strata Control lifecycle.

## Suggested verification order

1. Keep Q4S and `NativeHead::to_host()` marked NOT VERIFIED: the retrospective search of all three prior logs returned NO_MATCH. Do not treat this as proof of allocation failure or definite non-selection.
2. When a controlled test is justified, exercise Q4S using the exact source predicates documented in the follow-up journal, in a separate profile/run.
3. Exercise the separate `NativeHead::to_host()` fallback at `native_head.cpp:336`, without conflating it with the passing VRAM-resident output head and without altering the known-good DFlash2 profile.
4. Exercise `pinned_ring`.
5. Exercise `shared_kv_pool`.
6. Exercise `conversation_state`.
7. After the individual paths are covered, test at least one additional model family or configuration to assess how much of the result generalizes beyond Qwen4.
8. Test the Tauri Desktop App / Node host / packaged Control lifecycle separately from the already-tested Python server path.

This is a test-coverage plan, not a claim that every item is required for basic Qwen4 GPU-PV inference. The currently demonstrated result is successful Qwen4 inference including DFlash2 on the specified guest.


## Retrospective log check (2026-12-21)

The three existing runtime logs were searched read-only for Q4S mapping/tier and NativeHead placement/spill evidence. All returned `NO_MATCH`. Therefore Q4S `pin_tier()` and NativeHead `to_host()` remain **NOT VERIFIED**; absence of matching log messages is not proof that either call failed or was definitely not selected. Exact filenames and interpretation are recorded in the follow-up journal, section 9.


## Terminology clarification (2026-12-21)

`Q4sExpertSource` names an internal Strata expert-source implementation; it is **not** the model name. The recorded test model is Qwen4-35B-A3B Q4_K_XL, with DFlash2 as a separate draft pack. The source path remains an unresolved coverage item, but its applicability to this exact model/configuration must be established before treating it as a relevant next test. No model substitution is intended.
