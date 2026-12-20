# Windows HIP / Hyper-V GPU-PV: branch and test register

Last reconciled: 2026-12-20  
Repository: [denosys/Strata](https://github.com/denosys/Strata)  
Upstream: [Niko1221/Strata](https://github.com/Niko1221/Strata)  
Issue context: [#10086 – HIP staging-buffer allocation on Windows Hyper-V GPU-P](https://github.com/Niko1221/Strata/issues/10086)

This file is the central index for the Windows HIP / Hyper-V GPU-PV work. GitHub branches and commits are the source of truth for source history. A build is marked as tested only when it has actually run in the Windows GPU-PV VM; compilation or packaging alone is not a runtime test.

## Repository baseline

On 2026-12-20, fork branch `main` was fast-forwarded to upstream `main` at:

- Upstream baseline: [`1503ce9f3b2b175c7b1feb74c1f2dd5cf58656e2`](https://github.com/Niko1221/Strata/commit/1503ce9f3b2b175c7b1feb74c1f2dd5cf58656e2)
- The upstream branch was verified identical to that commit before the update.
- The previous fork `main` head was `eb6613fa60b2cf8ce565bd240950988ff67baf22`.
- The update used a normal fast-forward; no force push, rebase, or history rewrite was used.

The fork's `main` is the current upstream-derived baseline plus this repository's own documentation commits. Do not use `main` as a scratch branch.

## Windows GPU-PV reference builds

### Reference A — Strata 0.1.83 stable

Status: **VERIFIED — Windows HIP / Hyper-V GPU-PV runtime**

- Source commit: [`386de66d4d0059c6211915ad200752e9f4b610e2`](https://github.com/denosys/Strata/commit/386de66d4d0059c6211915ad200752e9f4b610e2)
- Reference branch: [`reference/0.1.83-windows-x64-hip-gpup-hostreg`](https://github.com/denosys/Strata/tree/reference/0.1.83-windows-x64-hip-gpup-hostreg)
- Existing working branch retained: [`test/hip-host-register`](https://github.com/denosys/Strata/tree/test/hip-host-register) (same source commit).
- Installed component ID: `0.1.83-windows-x86_64-hip-gpup-patch-10086-hostreg-386de66d4-clean`
- Target: Windows x64, HIP, gfx1030, q4_lite.
- This is the older stable, actually installed and tested component. Keep it available as a rollback/reference build.
- The binary SHA-256 values for this build have not been recorded in this register.

### Reference B — Strata 0.1.84, registered-pages fallback v1

Status: **VERIFIED — Windows HIP / Hyper-V GPU-PV runtime**

- Base source commit: [`fe9cd6b060cdf93cca76946c137eecf20f337a7f`](https://github.com/Niko1221/Strata/commit/fe9cd6b060cdf93cca76946c137eecf20f337a7f)
- Exact v1 source commit: [`111eaa82f631d822173542e67b2c6faa86d8d7df`](https://github.com/denosys/Strata/commit/111eaa82f631d822173542e67b2c6faa86d8d7df)
- Reference branch: [`reference/0.1.84-windows-x64-hip-registered-pages`](https://github.com/denosys/Strata/tree/reference/0.1.84-windows-x64-hip-registered-pages)
- The v1 commit is exactly one commit on top of the base and changes these four files:
  - `docs/AMD_HIP.md`
  - `engine/include/strata/core/pin_budget.hpp`
  - `engine/include/strata/hip_compat/cuda_runtime.h`
  - `terminal/data/settings-register.json`
- Build manifest (`BUILD.json`): version `0.1.84`; backend `hip`; platform `windows-x64`; architecture `gfx1030`; ROCm `10.2.0a20260930`; HIPBLASLt version `100500`; GPU Vision; `kqp_fix: 1`.
- This exact successful build was tested from a standalone extracted package directory using a separate diagnostic configuration. It was **not** packaged/registered as an installable Strata engine component. There is therefore no component ID for this v1 test build; do not invent one or modify the production component pin to represent it.
- Tested runtime evidence recorded for Qwen4 35B-A3B UD-Q4_K_XL at 131,072 context and 32,768 resident KV: READY; all four verify captures completed; 800 MiB pinned headroom acquired; 20,400 MiB Expert Arena registered; 9.09 GiB pinned across 80 ranges; all 40/40 layers available with PCIe share; 19.92 GiB experts loaded. A separate inference run recorded 382 tok/s prefill, 31.9 tok/s decode, 96.9% VRAM hit, 1.1% PCIe contribution, and 232.2 seconds total for 841 prompt tokens plus 7,328 generated tokens.
- SHA-256 of the four executables from the tested package:

| File | SHA-256 |
|---|---|
| `strata.exe` | `823F08903AB417A2A9CFCA5A11B8E7FFB1A8B5DA51CBAD7C7F204522CC8BFCEB` |
| `strata-device.exe` | `112CA8B2DDA9653D6B415EE78D11BEE494247759D9EA32B793E054EC84FEE360` |
| `strata-vision.exe` | `8E419E15C289381A88C206F57D53C0AA1270810DB8FFDFC27A7FD06A657422EB` |
| `strata-vision-hip.exe` | `B6E876170968C4F6D31986B11588F4F348901AA2EEC41D9C8663C20341FC3DF6` |

## Current experimental work

### Registered-pages fallback v2

Status: **SOURCE PRESERVED — NOT YET BUILT/TESTED IN THE VM**

- Branch: [`test/marras-fe9cd6b06-registered-pages`](https://github.com/denosys/Strata/tree/test/marras-fe9cd6b06-registered-pages)
- Commit: [`615a9dfac9d97a66a3816a95b1462698a9c9c6a9`](https://github.com/denosys/Strata/commit/615a9dfac9d97a66a3816a95b1462698a9c9c6a9)
- Parent/base: `fe9cd6b060cdf93cca76946c137eecf20f337a7f`.
- This is a separate revision from the verified v1 reference. It includes the later `RegisteredHost::any` atomic optimization and associated changes.
- Do not label v2 as working until it has been built and run in the actual Windows GPU-PV VM. Do not move either reference branch to this commit.

## Other retained branches

These branches were present during the reconciliation and were deliberately left untouched:

- `ci/intel-0178`
- `ci/intel-runner`
- `hy4-flash-hpc`
- `rel-02261e`

They are retained historical/work branches, not part of the Windows GPU-PV reference workflow. Their purpose and test status should be documented before any future cleanup. No branch was deleted in this reconciliation.

## Repeatable workflow for future Windows GPU-PV changes

1. **Start from the right baseline.** For new development, inspect the current fork `main` first. Use an older base only when deliberately reproducing or comparing a historical result.
2. **Create one branch per experimental change.** Use a neutral, descriptive name, for example `work/windows-hip-10086-registered-pages-v3`. Never develop directly on `main` or on a `reference/*` branch.
3. **Keep source history on GitHub.** Commit every logical source change to the work branch. Claude, ChatGPT, Marras, and the user should all refer to the same branch and full commit SHA before discussing or testing a patch.
4. **Transfer source to the Windows VM as an archive.** From Xubuntu, use GitHub's ZIP download for the exact branch/commit. The Windows build VM does not need Git. Do not apply unrecorded manual source edits in the VM.
5. **Build in a fresh, uniquely named source/build/dist directory.** Reuse the already installed TheRock environment only after checking its recorded version. Current tested environment: TheRock `10.2.0a20260930`, HIP architecture `gfx1030`, geometry `q4_lite`, build script `terminal/tools/hip/build_windows.bat`. Keep each build output separate; do not overwrite a reference build.
6. **Test as a separate build first.** Extract the produced `strata-windows-x64-hip.zip` to a separate verification directory and point a separate diagnostic config at those executables. Do not change the production JSON, production component pin, `.updates/state.json`, or existing installed reference components for an experimental test.
7. **Record evidence on GitHub.** Update this register with branch, full source commit and parent, changed files, build manifest, test configuration/arguments, runtime logs, outcome, and SHA-256 of the tested executables. Attach or commit concise logs/reports where practical.
8. **Use precise status labels.** Distinguish at least: `SOURCE ONLY`, `BUILT`, `PACKAGE VERIFIED`, `VM RUNTIME PASS`, and `VM RUNTIME FAIL`. A successful compile or self-test alone is not a full model runtime pass.
9. **Freeze successful references.** Once a version has passed the required VM test, create or update a `reference/*` branch only after confirming the exact tested source commit. Never move a reference branch to an untested follow-up.

## Safety rules

- `main` tracks upstream development plus this repository's documentation; do not use it as an experimental workspace.
- `reference/*` branches are immutable records of tested source revisions.
- Keep the 0.1.83 stable component and the standalone 0.1.84 v1 test package as distinct artifacts.
- Never infer a component ID from a package folder name. A component ID exists only after the actual packaging step creates and verifies `engine-component.json`.
- Never claim a test passed without evidence from the Windows GPU-PV VM.
- Never delete or rewrite historical branches as part of routine synchronization.
