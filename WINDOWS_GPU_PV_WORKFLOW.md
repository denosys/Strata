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
- This register was then added in commit [`d1f021e827be6176444d05ad08843eddf4903aaf`](https://github.com/denosys/Strata/commit/d1f021e827be6176444d05ad08843eddf4903aaf). The v2 test record below was added separately.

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

### Reference C — Strata 0.1.84, registered-pages fallback v2

Status: **VM RUNTIME PASS — Windows HIP / Hyper-V GPU-PV**

- Base source commit: [`fe9cd6b060cdf93cca76946c137eecf20f337a7f`](https://github.com/Niko1221/Strata/commit/fe9cd6b060cdf93cca76946c137eecf20f337a7f)
- Exact tested source commit: [`615a9dfac9d97a66a3816a95b1462698a9c9c6a9`](https://github.com/denosys/Strata/commit/615a9dfac9d97a66a3816a95b1462698a9c9c6a9)
- Working/test branch retained: [`test/marras-fe9cd6b06-registered-pages`](https://github.com/denosys/Strata/tree/test/marras-fe9cd6b06-registered-pages)
- Frozen tested reference branch: [`reference/0.1.84-windows-x64-hip-registered-pages-v2`](https://github.com/denosys/Strata/tree/reference/0.1.84-windows-x64-hip-registered-pages-v2). It points to the exact tested source commit above; the v1 reference was not moved or changed.
- Parent/base: `fe9cd6b060cdf93cca76946c137eecf20f337a7f`.
- This is a separate revision from v1. It includes the later `RegisteredHost::any` atomic optimization and associated changes. V1 and v2 are distinct source commits and distinct tested binary artifacts.
- Build result: Windows build script `terminal/tools/hip/build_windows.bat`; exit code `0`; TheRock environment reused without reinstalling: `10.2.0a20260930 libraries,devel,device-gfx1030`; HIP architecture `gfx1030`; geometry `q4_lite`; `STRATA_ROCM_KEEP=1`; `CMAKE_BUILD_PARALLEL_LEVEL=4`.
- Package: `dist-v2/strata-windows-x64-hip.zip`; ZIP integrity check returned `CRC: None`; extracted and tested from `verify-package-v2`.
- Build manifest (`BUILD.json`): version `0.1.84`; backend `hip`; platform `windows-x64`; architecture `gfx1030`; ROCm `10.2.0a20260930`; HIPBLASLt version `100500`; GPU Vision; `kqp_fix: 1`.
- Device enumeration: two AMD Radeon RX 6900 XT GPU-PV devices, both `gfx1030`, 16.0 GiB, wave32.
- HIP self-test: **PASS**. The runtime loaded from the extracted v2 package; arena allocations succeeded and over-allocation was refused as required.
- Runtime configuration: Qwen4 35B-A3B UD-Q4_K_XL; context `131072`; `--kv-resident 32768`; separate diagnostic JSON and log under `%TEMP%`. The production JSON, component pin, `.updates/state.json`, and installed reference components were not changed.
- Model startup: **READY** at `http://127.0.0.1:8080/v1`. Experts loaded: `19.92 GiB` (reported `0.11 GiB/s`, 339 seconds); GPU expert cache: 5,072 experts, `9.87 GiB` VRAM. Conversation cache: `18,432 MiB` of the VM's 80 GiB RAM.
- Registered-pages / doorbell evidence from the runtime log:
  - Dense staging fell back to registered Windows pages after `hipHostMalloc` OOM for 8 MiB and 16 MiB requests.
  - The mapped host allocation for `x_f` failed with OOM; the registered Windows pages fallback then **passed the running-kernel handshake**.
  - ExpertCache HIP blocking staging also logged the registered-Windows-pages fallback after `hipHostMalloc` OOM.
  - Pinned-memory headroom: 800 MiB held; 640 MiB returned after the expert arena, 160 MiB retained until needed.
  - Expert arena: 80 ranges registered, `20,400 MiB`; Windows refused large pages with error 1314 and the engine used 4 KiB pages. The log separately reports 2 MiB locked in one region via working-set minimum plus `VirtualLock`; do not interpret this as the entire arena being locked by `VirtualLock`.
  - All four verify captures completed: 1-token upload/sync 288.3 ms; 2-token 22.9 ms; 3-token 22.4 ms; 4-token 23.0 ms; no upload or sync errors.
- Inference: a real chat request completed with 1,316 generated tokens at `32.0 tok/s`. This confirms token generation on the v2 build; it was not a semantic-quality benchmark.
- Non-blocking observations/limits: the PCIe probe failed and `pcie_frac` used its default `0.55`; Windows large pages were unavailable (error 1314), so 4 KiB pages were used. Neither prevented model startup, verify captures, or token generation in this run.
- SHA-256 of the four tested v2 executables:

| File | SHA-256 |
|---|---|
| `strata.exe` | `2B701746AE8491413DFE7FFF5A7B0DFA826BBFB8CCD35F3D988D90E5894E5EB8` |
| `strata-device.exe` | `42D261EA9EBA4BD5C43E05E281580514EA7B76D3554C8B1EF0D3234A65CF07CE` |
| `strata-vision.exe` | `1A2AB82F67724CA21DFC25B2619890B9F78C35CFBE3F6B0FFADB32632B828240` |
| `strata-vision-hip.exe` | `07376FBDE2EB97057E9D8C77A4B993D4B09D77DB528B9A68ED5B9AA24C4E43FE` |

- Artifact note: this v2 run was built and tested as a standalone extracted package; it was not installed as a Strata engine component. No component ID exists for this test artifact. The frozen reference branch preserves its source; the SHA-256 values identify the exact tested binaries.

### Reference D — Strata 0.1.84, centralized guarded host staging (d507afc)

Status: **VM RUNTIME PASS — automatic path; switch-off negative test verified**

- Source commit from Marras: [`d507afcd41a4b3297f75daf48be0562f57e599c1`](https://github.com/MarrasFederico/Strata/commit/d507afcd41a4b3297f75daf48be0562f57e599c1), based on `fe9cd6b060cdf93cca76946c137eecf20f337a7f`.
- Marras branch: [`test/windows-hip-host-staging-10086`](https://github.com/MarrasFederico/Strata/tree/test/windows-hip-host-staging-10086).
- User-fork test branch: [`test/windows-hip-host-staging-d507afc`](https://github.com/denosys/Strata/tree/test/windows-hip-host-staging-d507afc).
- Frozen reference branch: [`reference/0.1.84-windows-x64-hip-host-staging-d507afc`](https://github.com/denosys/Strata/tree/reference/0.1.84-windows-x64-hip-host-staging-d507afc). Both user-fork branches point to the exact source commit above. Earlier 0.1.83, v1 and v2 references remain unchanged.
- Full A/B report, build manifest, test settings, findings, and SHA-256 inventory: [d507afc Windows GPU-PV A/B test record](docs/bench-results/2026-12-20-windows-gpu-pv-d507afc/README.md).
- Build: engine `0.1.84`; Windows x64 HIP; `gfx1030`; geometry `q4_lite`; TheRock `10.2.0a20260930 libraries,devel,device-gfx1030`; existing TheRock environment reused, no reinstall. The first attempted package defaulted to `flash_next`, was rejected, and was not used for testing. The tested package was rebuilt with `STRATA_CMAKE_EXTRA=-DSTRATA_GEOMETRY=q4_lite`.
- Corrected package ZIP passed integrity check (`CRC: None)); `BUILD.json` matched Windows x64 / HIP / gfx1030 / ROCm 10.2.0a20260930; executable reported version `0.1.84` and geometry `q4_lite`.
- Two RX 6900 XT GPU-PV devices enumerated as gfx1030, 16.0 GiB, wave32. Extracted-package `strata-device --selftest` passed. The package was tested standalone and was **not installed as an engine component**; no component ID exists. Production config and component pin were not changed.

**Test A — switch unset: VM RUNTIME PASS.** Process, User and Machine scopes were checked unset. The engine reached `READY`; dense staging used registered Windows pages after `hipHostMalloc` OOM for 8 MiB and 16 MiB; the shared allocator reported `required host buffers use registered pages`; the doorbell's registered-page path passed the running-kernel handshake; pinned-memory headroom was acquired; and all four verify captures completed with `upload no error, sync no error`. A chat generated 8,403 tokens at 30.4 tok/s. The four capture times and full startup/runtime observations are in the linked report.

**Test B — `STRATA_HIP_STAGING_HOST_REGISTER=0`: expected switch-off negative test.** The variable was set only in the launching PowerShell process. Startup stopped at QSA `host_step` (20 bytes): `pinned allocation ... failed: out of memory`, followed by `session_init failed`; no READY or chat was expected or attempted. The process-scoped variable was removed after the test.

**Important scope finding:** B still logged two dense-staging registered-page allocations and a successful doorbell handshake. These are independent paths, not evidence that the shared switch was ignored. `engine/src/core/dense_staging.hpp` has its own `VirtualAlloc` + `cudaHostRegister` fallback and does not consult `STRATA_HIP_STAGING_HOST_REGISTER`; the doorbell has the separate `STRATA_HIP_DOORBELL_HOST_REGISTER` setting. The QSA `host_step` failure is the first required-buffer failure through the guarded allocator when its shared fallback is disabled. Thus the test verifies the shared allocator's switch, not a global switch for every Windows page-registration path.

- The four raw A/B logs were copied to the VM's `evidence-d507afc-A-B` directory. Their SHA-256 values, plus hashes for the source ZIP, corrected package, manifest, four executables and A/B diagnostic JSON files, are in the linked report. Raw logs remain in the VM and were not uploaded in these commits.
- Other paths identified earlier but not reached by this test (including expert-source/native-head hard OOM paths, pinned_ring, dflash2, shared_kv_pool and conversation_state) remain unverified.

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
- Keep the 0.1.83 stable component and the standalone 0.1.84 v1/v2 test packages as distinct artifacts.
- Never infer a component ID from a package folder name. A component ID exists only after the actual packaging step creates and verifies `engine-component.json`.
- Never claim a test passed without evidence from the Windows GPU-PV VM.
- Never delete or rewrite historical branches as part of routine synchronization.
