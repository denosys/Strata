# Windows HIP / Hyper-V GPU-PV — DFlash2 guarded host buffers test

**Test date:** 2026-12-21  
**Result:** PASS — DFlash2 Qwen4 inference completed on the Hyper-V GPU-PV guest.

## Source and patch

- Repository: `denosys/Strata`
- Test branch: `test/dflash2-guarded-host-buffers-0.2.36.1`
- Patch commit present when tested: `093044231caeb537802beb4fc8b913ede8192dd5`
- Modified source: `engine/src/core/dflash2.cpp`
- The patch routes DFlash2 mapped host buffers and the deferred-rows host buffer through `host_alloc_guarded` for Windows HIP.

## Build and package

- Engine: Strata `0.1.88`
- Backend / architecture: Windows HIP, `gfx1030`
- ROCm/TheRock: `10.2.0a20260930`
- Geometry: `q4_lite`
- Package: `strata-windows-x64-hip.zip`
- Package size: `141070092` bytes
- Package SHA-256: `8F6C61E82C1090C01B2022E5609F8EAED3A89D12B63AA6DC740F7E0155E080BE`
- Package output directory: `dist-q4-lite-dflash2-164320279`
- Extracted test package: `C:\\S2361\\verify-dflash2-164320279`

The package manifest identified Windows x64 HIP, `gfx1030`, ROCm `10.2.0a20260930`, and the packaged CPU and HIP Vision readers. For this DFlash2 test, the run profile selected the CPU Vision reader (`vision.gpu = false`); Vision HIP was not enabled in the test profile.

## Device self-test

`strata-device.exe --selftest` passed on the guest:

- Device: AMD Radeon RX 6900 XT
- HIP architecture: `gfx1030 wave32`
- HIP runtime loaded from the extracted package
- Arena allocations succeeded
- Required over-allocation was refused
- Final result: `strata-device selftest OK`

## DFlash2 inference test

The Qwen4 profile used the DFlash2 pack:

`C:\\Users\\ZenAI\\Documents\\Strata\\dflash2\\qwen4-35b-a3b-dflash2.q4_0-selq4.pack`

DFlash2 was selected with `--draft dflash2` and `--draft-conf 0.35`. The profile also specified `--spec 6`. The server was started from the branch's `terminal` directory with the newly packaged engine, on local port `18093`.

Observed startup and inference:

- Server log: `[strata] drafting: DFlash2 alone (--draft dflash2, --draft-conf 0.35)`
- Model: Qwen4-35B-A3B, Q4_K_XL
- Context reported by server: 131072 tokens
- Conversation cache: 18176 MiB
- Expert load: 19.92 GiB at 0.11 GiB/s (316 seconds)
- GPU expert cache: 4914 experts, 9.56 GiB VRAM
- Server reached `ready` at `http://127.0.0.1:18093/v1`
- A real generation request completed: **9571 tokens at 50.3 tokens/s**

The earlier DFlash2 startup failure `dflash2: mapped staging` did not recur in this test. The result is an end-to-end functional pass for this Qwen4/DFlash2 workload on this Windows HIP GPU-PV guest.


## Additional live-session request — HTML/JS code generation

After the 9,571-token DFlash2 request recorded above, a second small inference was performed in the same already-running Strata chat session with DFlash2 still enabled. The task was to generate an HTML/JavaScript platform game.

- Reported result: **4,361 generated tokens at 67.8 tokens/s**.
- Status: **PASS (user-reported real inference)** as additional evidence of DFlash2 remaining active for a different code-generation task in the same session.
- This is an observational single-request result, not a controlled benchmark. Its speed should not be treated as a like-for-like comparison with the 9,571-token / 50.3 tok/s request.
- The HTML/JS output was not independently inspected or executed in a browser here; this records model-side code generation only.


## Scope

This test demonstrates that the guarded-host-buffer patch compiled into the Windows HIP package, passed the device self-test, and allowed DFlash2 Qwen4 inference to complete on the tested RX 6900 XT GPU-PV guest.

It is a successful test of this workload and configuration. It does not by itself establish compatibility for other model families, other GPU architectures, or every DFlash2 allocation path.
