# Windows HIP / Hyper-V GPU-PV test: d507afc

Test date: 2026-12-20  
Repository under test: [MarrasFederico/Strata](https://github.com/MarrasFederico/Strata)  
Tested source commit: [d507afcd41a4b3297f75daf48be0562f57e599c1](https://github.com/MarrasFederico/Strata/commit/d507afcd41a4b3297f75daf48be0562f57e599c1)  
Base: [fe9cd6b060cdf93cca76946c137eecf20f337a7f](https://github.com/Niko1221/Strata/commit/fe9cd6b060cdf93cca76946c137eecf20f337a7f)  
Marras test branch: [test/windows-hip-host-staging-10086](https://github.com/MarrasFederico/Strata/tree/test/windows-hip-host-staging-10086)

The tested source is preserved in the user fork at the exact same commit:

- Test branch: [test/windows-hip-host-staging-d507afc](https://github.com/denosys/Strata/tree/test/windows-hip-host-staging-d507afc)
- Frozen reference: [reference/0.1.84-windows-x64-hip-host-staging-d507afc](https://github.com/denosys/Strata/tree/reference/0.1.84-windows-x64-hip-host-staging-d507afc)

Both branches point to `d507afcd41a4b3297f75daf48be0562f57e599c1`. No source files were edited in the Windows VM.

## Result summary

- **Test A — VM runtime PASS.** `STRATA_HIP_STAGING_HOST_REGISTER` was unset in Process, User and Machine scopes. Engine reached `READY`; all four verify-window captures completed without upload or sync errors; a real chat generated 8,403 tokens at 30.4 tok/s.
- **Test B — switch-off behavior observed as expected.** The variable was set to `0` only in the PowerShell session that launched the server. Startup stopped at QSA `host_step` (20 bytes): `pinned allocation ... failed: out of memory`, followed by `session_init failed`. No `READY` and no chat were expected or attempted. This demonstrates that the shared guarded allocator does not provide the registered-pages fallback for this required QSA allocation when the switch is `0`.
- After B, `Remove-Item Env:STRATA_HIP_STAGING_HOST_REGISTER` was run to remove the process-scoped variable.

This is a **VM runtime pass for the automatic path plus a successful switch-off negative test**. It is not a claim that every Windows host-registration path in the engine is controlled by this switch.

## Build and package

- Engine version: `0.1.84`
- Geometry: `q4_lite`
- Backend/platform: HIP / Windows x64
- GPU architecture: `gfx1030`
- TheRock: `10.2.0a20260930 libraries,devel,device-gfx1030`; existing environment reused with `STRATA_ROCM_KEEP=1`, no reinstall.
- Build script: `terminal/tools/hip/build_windows.bat`
- Build settings: `STRATA_HIP_ARCHS=gfx1030`; `STRATA_VISION_HIP_ARCHS=gfx1030`; `STRATA_CMAKE_EXTRA=-DSTRATA_GEOMETRY=q4_lite`; `CMAKE_BUILD_PARALLEL_LEVEL=4`.
- The first build attempt omitted `STRATA_CMAKE_EXTRA` and produced geometry `flash_next`. That package was rejected and **was not used for either runtime test**. The tested package is the separate corrected build with explicit `q4_lite` geometry.
- Corrected package: `dist-q4-lite/strata-windows-x64-hip.zip`; ZIP CRC check returned `None`.
- `BUILD.json`: version `0.1.84`; backend `hip`; platform `windows-x64`; `archs=["gfx1030"]`; ROCm `10.2.0a20260930`; hipBLASLt `100500`; GPU Vision; `vision_archs=["gfx1030"]`; `kqp_fix=1`.
- Executable checks: `strata.exe --version` returned `strata 0.1.84`; `strata.exe --geometry` returned `q4_lite`.
- Device enumeration: two AMD Radeon RX 6900 XT GPU-PV devices, both `gfx1030`, 16.0 GiB, wave32.
- `strata-device.exe --selftest`: PASS. It loaded `amdhip64_7.dll` from the extracted test package, completed two 1 MiB arena allocations, refused the requested over-allocation, and printed `strata-device selftest OK`.
- The test package was run from an extracted standalone directory. It was **not installed as a Strata engine component**; no component ID exists for it. Production config and component pin were not changed.

## Test A — switch unset

Diagnostic config: `%TEMP%/strata-qwen4-d507afc-A.json`  
Engine log: `%TEMP%/strata-d507afc-A.log`  
Server console log: `%TEMP%/strata-d507afc-A-console.log`

Model/configuration, kept the same as the previous v2 GPU-PV runtime test:

- Qwen4 35B-A3B UD-Q4_K_XL
- Context: `131072`
- KV resident: `32768`
- Prefill: `4096`
- KV: `int8`
- Speculative setting: `--spec 2`
- Expert cache: `auto`
- Vision enabled; GPU 0 selected
- VRAM reserve: 512 MiB
- Conversation cache: 18,432 MiB of the VM's 80 GiB RAM

Observed:

- Engine reached `READY` at `http://127.0.0.1:8080/v1`.
- Experts loaded: 19.92 GiB at 0.11 GiB/s (335 seconds reported); GPU expert cache: 5,072 experts, 9.87 GiB VRAM.
- Dense staging used registered Windows pages after `hipHostMalloc` OOM for 8 MiB and 16 MiB.
- Doorbell mapped host allocation for `x_f` failed with OOM; the registered-Windows-pages path passed the running-kernel handshake.
- Shared allocator printed: `hipHostMalloc is unavailable on this system: required host buffers use registered pages`.
- Pinned-memory headroom: 800 MiB held; 640 MiB returned after the expert arena, 160 MiB retained until needed.
- The expert arena registered 65 ranges (15,822 MiB). One 305 MiB GPU alias range remained unregistered because it covered memory in use (#3431). Windows large pages were refused (error 1314), so 4 KiB pages were used.
- ExpertCache HIP blocking staging also logged registered-Windows-pages fallback after `hipHostMalloc` OOM for 1-byte and 2,301,952-byte requests.
- Verify captures: 1-token 306.1 ms; 2-token 21.2 ms; 3-token 22.3 ms; 4-token 21.9 ms. Every capture reported `upload no error, sync no error`.
- User-reported completed chat: 8,403 generated tokens at 30.4 tok/s.

## Test B — switch set to 0

Diagnostic config: `%TEMP%/strata-qwen4-d507afc-B.json`  
Engine log: `%TEMP%/strata-d507afc-B.log`  
Server console log: `%TEMP%/strata-d507afc-B-console.log`

The only intentional run-time difference from A was `$env:STRATA_HIP_STAGING_HOST_REGISTER = "0"` in the launching PowerShell process. Startup exited with code 1 before READY. The first required-buffer failure was:

```text
qsa_state_init: pinned allocation for host_step (20 bytes) failed: out of memory
strata generate: session_init failed
```

No chat was attempted in B. This is the expected negative result for the shared guarded allocator's disabled fallback.

### Important scope finding: independent dense-staging and doorbell paths

The B log still contains:

```text
dense staging: using registered Windows pages (8388608 bytes) after hipHostMalloc OOM
dense staging: using registered Windows pages (16777216 bytes) after hipHostMalloc OOM
doorbell_init: mapped host allocation for x_f failed: out of memory
doorbell_init: registered Windows pages passed the running-kernel handshake
```

These lines do **not** show that the shared allocator ignored `=0`:

- `engine/src/core/dense_staging.hpp` implements a separate Windows HIP fallback: after `cudaHostAlloc` OOM it uses `VirtualAlloc` and `cudaHostRegister`. This path does not consult `STRATA_HIP_STAGING_HOST_REGISTER`.
- The doorbell retains its separate setting, `STRATA_HIP_DOORBELL_HOST_REGISTER`, as Marras described.
- The first failure in B is QSA `host_step`, which uses the guarded allocator. With the shared fallback disabled, the 20-byte pinned allocation fails and `session_init` stops.

Therefore the observed behavior matches the intended scope of this test: the shared guarded-allocator fallback is disabled, while the independent DenseStaging and doorbell paths remain independent. The switch is not a global off-switch for every Windows page-registration path in the engine.

## SHA-256

### Source archive and corrected package

| Artifact | SHA-256 |
|---|---|
| Downloaded source ZIP for `d507afc` | `5552A4CAB7CEE6C9970094D506632F352B51E5B54CD8CC44189A6AF32164FA48` |
| Corrected `q4_lite` Windows HIP package ZIP | `57CF731B1F4CB005EAF6759A55D502A2B807870CFB6896668D95F8DABD3EF7B5` |
| Corrected package `BUILD.json` | `73EEF6DDFEB56C536076FA653BABE9BC80216D29A1C41FABF29B822F0DD8D6BD` |

### Executables from the tested package

| File | SHA-256 |
|---|---|
| `strata.exe` | `60EF00C6A79FA9A6C79A0B3DFA5F77E340D52C7B3B110EFDA3E20CDAAF1D6A8D` |
| `strata-device.exe` | `B0CB88C8278867AA83EEA05BCE10D3DF582962A98360CB9FCBFFB6CA096290E9` |
| `strata-vision.exe` | `B874AA5566A9E24BE4A422D94A3B32FA11618594299EB989BF793B5104D232C0` |
| `strata-vision-hip.exe` | `AA305F9ECE578C90D73B474B04BB850D75A0B7DDB877AC262FB425EC4D145897` |

### Test logs and diagnostic configurations

The four raw logs are retained in the VM under `evidence-d507afc-A-B`. The two diagnostic JSON files are retained under `%TEMP%`; they were not used as production configuration.

| Artifact | SHA-256 |
|---|---|
| A engine log | `4B8DE37D21AEC84AECBEDDBC6BCD33D31B6D760E15894F1E23186ED93BF67F33` |
| A server console log | `180A2669694D1A6AD39B790D30360EAC17D7FD1DB913F7D725A98F832CD48A3B` |
| B engine log | `04397D3E982FEEB979FCE217E6EAC25D848950EEA3E3ECAEAE90087A6894D01A` |
| B server console log | `351C4D5CF81DB7C3B60DAA425A01A66CC1C2172248F7493E63BF56F629331355` |
| A diagnostic JSON | `C83025150D666A958E58AAB342138DADA99F697A32814503EFAB336163B41DE5` |
| B diagnostic JSON | `0EA0B9241E4E46CE1D89761B6624EF2F923D37F909CD7A98C71C02DCA2A98564` |

The raw log files themselves have not been uploaded in this commit; the listed hashes identify the retained VM copies. The excerpts and results above are the reviewed test record.

## Scope and limitations

- The evidence covers this exact Windows 11 Hyper-V GPU-PV VM, RX 6900 XT XTXH / gfx1030, TheRock 10.2.0a20260930, engine commit `d507afc`, and the Qwen4 35B-A3B UD-Q4_K_XL diagnostic configuration.
- A confirms the automatic registered-pages path reaches inference and generates tokens in this environment.
- B confirms the shared allocator's `=0` path stops at the first required QSA buffer that cannot be pinned.
- The DenseStaging and doorbell paths are independent and remained active in B; no claim is made that `STRATA_HIP_STAGING_HOST_REGISTER=0` disables those independent paths.
- The 8,403-token run is a runtime/generation test, not a semantic-quality benchmark.
- Other allocation paths named in the earlier discussion (including expert-source/native-head hard OOM paths, pinned_ring, dflash2, shared_kv_pool and conversation_state) were not exhaustively tested here.
- The experimental package was not installed as a component. Production configuration, component pins, prior 0.1.83/v1/v2 references, and the fork's `main` source baseline were left unchanged.
