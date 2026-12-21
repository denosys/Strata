# Windows HIP / Hyper-V GPU-PV test — Strata 0.2.36.1

**Test date:** 2026-12-21  
**Result:** PASS for the tested Qwen4 text-inference path, CPU Vision path, functional HIP Vision reader path, NativeHead VRAM residency, and Windows registered-page coverage for the non-resident expert arena. GPU utilization during the HIP Vision request was not independently quantified.

This report records a real-hardware test of the Windows HIP registered-host-pages port on a Hyper-V GPU-PV guest. It is a single-system functional validation, not a general compatibility claim or a multi-run performance benchmark.

## Source and build

- Fork: `denosys/Strata`
- Test branch: `test/windows-hip-registered-pages-0.2.36.1`
- Source base: `5e99cab09deed62e2628d2b5a710dfe99cee9ab8`
- Port commit: `1643202790c492d4c82e0671b3e908e8ace1993e`
- Backend / architecture: Windows HIP, `gfx1030`
- ROCm/TheRock package stamp: `10.2.0a20260930`
- Geometry: `q4_lite`
- Built engine version: `0.1.88`
- Build archive: `strata-windows-x64-hip.zip`
- Build archive SHA-256: `744C0BD9E12758EC484F354E46D8852E97463C01388FF76D1798DAF721FBF461`

The installed TheRock environment was reused; it was not reinstalled for this build.

## Test environment

- Guest OS: Windows 11 Enterprise 26H2
- Hypervisor: Hyper-V, GPU-PV
- Assigned GPU: AMD Radeon RX 6900 XT XTXH, architecture `gfx1030`
- Guest RAM: 80 GiB
- The guest enumerated two logical AMD Radeon RX 6900 XT HIP devices (device 0 and device 1), corresponding to the GPU-PV presentation.

## Results

### 1. Device discovery and HIP self-test — PASS

The extracted build listed both logical GPU-PV devices as AMD Radeon RX 6900 XT, `gfx1030`, 16 GiB, wave32.

`strata-device.exe --selftest` completed with:

- HIP architecture `gfx1030`, compiled for `gfx1030`
- 40 multiprocessors
- Reported VRAM total/free: 15.984 / 15.066 GiB
- Two 1 MiB arena allocations succeeded
- Required over-allocation was refused
- Final result: `strata-device selftest OK`

### 2. Qwen4 text inference through the 0.2.36.1 server — PASS

The Python server and Web UI were launched from this source branch, using the newly built HIP engine 0.1.88.

Tested model/configuration:

- Qwen4-35B-A3B, Q4_K_XL pack
- `q4_lite` geometry
- Context: 131,072 tokens
- Resident KV: 32,768 MiB
- Engine-reported conversation cache: 18,432 MiB
- Expert load: 19.92 GiB into RAM
- Expert GPU cache: 9.87 GiB for 5,072 experts

The engine reached the server's `ready` state and generated a 2,000-token response at a reported **35.7 tokens/s** in the observed run. This is a single observed result, not a controlled benchmark.

### 3. Vision image-input path — PASS (CPU reader)

The initial diagnostic configuration used the package's `strata-vision.exe` and `vision.gpu = false`. An image/screenshot was submitted through the Web UI; Qwen4 successfully read and recognized the text visible in that image.

This verifies the integrated image-input path with the package's CPU Vision reader and the HIP text engine. It does **not** by itself validate GPU Vision.

### 4. Vision HIP image-input path — PASS (functional test)

A separate diagnostic configuration selected the package's GPU reader explicitly:

- `vision.gpu = true`
- `vision.exe = C:\\S2361\\verify-164320279\\strata-vision-hip.exe`
- `vision.cpu_exe` was not configured (no explicit CPU-reader fallback was supplied in this test).
- The package's `BUILD.json` identified `vision: gpu`, `vision_gpu: strata-vision-hip.exe`, `vision_archs: [gfx1030]`, and `lib_dirs: [rocm/bin]`.

#### DLL search-path issue and correction

The first HIP Vision attempt failed before model loading with Windows exit code `0xC0000135` (a required DLL could not be found). The executable and the ROCm DLLs were present in the package, including the runtime/libraries in the package root and `rocm\\bin`.

Inspection of the run configuration showed that `lib_dirs` was empty. A new diagnostic profile was created, leaving the previous profiles untouched, and configured with both package library directories:

- `C:\\S2361\\verify-164320279`
- `C:\\S2361\\verify-164320279\\rocm\\bin`

With this corrected `lib_dirs` setting, the server printed `loading the vision encoder ...` and proceeded to load the model without the previous `0xC0000135` failure or the text-only fallback warning.

The same screenshot used in the CPU Vision test was then submitted through the Web UI. Qwen4 successfully recognized its text again with the HIP Vision reader selected.

This is a functional end-to-end pass for the configured HIP Vision reader on this `gfx1030` GPU-PV guest. It also identifies a package/configuration environment issue: the manual run profile needed the package's library directories on the child-process DLL search path. The correction was made in a separate diagnostic JSON profile; no engine rebuild or source patch was needed for this DLL-path issue.

#### GPU-utilization measurement limitation

An attempt was made to inspect Windows `GPU Engine` performance counters in the guest during the Vision test. The guest exposed many engine instances, but the available output did not provide a reliable, usable per-process Compute utilization measurement for the Vision request. Therefore:

- The test confirms that the explicitly selected `strata-vision-hip.exe` started and successfully processed a real image.
- No numerical GPU utilization percentage, Vision latency benchmark, or independent trace of kernel execution was captured.
- The result is recorded as a functional HIP Vision reader pass, **not** as a quantified Vision performance benchmark.

### 5. GPU-path residency and registered expert-arena validation — PASS

A further diagnostic run used the same Windows HIP 0.1.88 engine package and the corrected Vision HIP profile, with `STRATA_MANIFEST` enabled. The server reached `ready`; its engine log was `C:\\S2361\\strata-0.1.88-164320279.log`. The manifest was written to `C:\\S2361\\strata-native-head-manifest-164320279.json`.

The run provides direct evidence for several important runtime paths:

- **NativeHead output weight:** the manifest entry for `head / output.weight` was selected and reported `held in VRAM`. The output head therefore remained on the GPU; this test did not force it into mapped pinned host memory.
- **Non-resident expert pages:** the engine log reported `pin by need: 80 ranges, 9.09 GiB pinned, 100.0 % of the non-resident experts (40 of 40 layers have a PCIe share)`. This confirms full registered/pinned coverage of the non-resident expert data selected by this policy.
- **Registered Windows ranges:** the same log reported `80 ranges registered (20400 MiB)`; a separate line reported 2 MiB locked through the working-set minimum plus `VirtualLock`. These are the engine's range/arena accounting figures; the 20,400 MiB range total should not be interpreted as 20,400 MiB of distinct expert payload.
- **Doorbell handshake:** `doorbell_init` first reported that the mapped host allocation for `x_f` failed with out-of-memory, then reported `registered Windows pages passed the running-kernel handshake`. The registered-pages path therefore passed the running-kernel handshake without replacing the native GPU execution path with CPU inference.
- **GPU expert execution:** the log reported an expert cache of 4,557 slots occupying 8.87 GiB of VRAM, `R4 hit path ON - resident experts are computed on the GPU`, and the token graph's 4,557 resident experts were decided on the device.
- **KV transfer memory:** the engine reported 1.29 GiB of K/V in pinned RAM.
- **Vision GPU placement:** the engine reported `own tower ... loaded ... on the GPU` and a Vision warm-up using 907 MiB of GPU memory. The earlier end-to-end screenshot-recognition result with the explicitly selected HIP reader remains recorded in section 4.

The engine log also reported `native embedding: cannot pin 272 MiB, kept in VRAM instead`, which is a successful VRAM-resident outcome rather than a host-memory fallback.

Two observed generation requests in the 0.1.88 engine log reported **31.1 tokens/s** (1,201 generated tokens) and **30.4 tokens/s** (837 generated tokens). They are observational results from this workload, not controlled benchmark measurements.

At one point the log reported only 447 MiB of GPU memory free at the start of a request; it also contained Strata's warning that Windows may move GPU memory to system RAM below 1,024 MiB. The observed decode requests still completed at the rates above, but this low headroom is a relevant limitation and should be considered in any later stability/performance comparison.

This test confirms the specific native-head, expert-page registration, doorbell handshake, GPU expert-cache, KV-pinned-memory and Vision-GPU placement paths on this guest. It does not quantify per-process GPU utilization during the Vision request or establish performance across other devices/configurations.

## Scope and remaining work

Validated on this guest and workload:

- Windows HIP device discovery under Hyper-V GPU-PV
- HIP self-test and arena allocation checks
- Qwen4-35B-A3B text inference using the registered-host-pages port
- Server/Web UI request path
- End-to-end image input with the package's CPU Vision reader
- End-to-end image input with the package's HIP Vision reader selected and configured for `gfx1030`
- NativeHead `output.weight` confirmed in VRAM by the runtime manifest
- Full logged pin-by-need coverage of non-resident expert data using registered Windows pages
- Successful doorbell running-kernel handshake through registered Windows pages
- GPU-resident expert-cache execution, pinned-RAM KV streaming and Vision tower GPU placement
- Corrected manual run-profile DLL search path using the package's declared `lib_dirs`

Not covered by this test:

- Repeated controlled performance measurements for Vision HIP
- Independent per-process GPU utilization or kernel trace during Vision HIP inference
- Other model families, quantizations, geometries or GPU architectures
- The Tauri Desktop App, Node host and packaged Strata Control lifecycle

**Conclusion:** the registered-host-pages port applied to the Strata 0.2.36.1 source base compiled into a Windows HIP package and passed real Qwen4 text inference, CPU Vision, a functional HIP Vision image-input test, NativeHead VRAM-residency verification, full logged pin-by-need coverage of non-resident expert data, and the registered-pages doorbell handshake in the Hyper-V GPU-PV guest described above. The HIP Vision test exposed and resolved a manual profile DLL search-path omission without rebuilding the engine or introducing a CPU fallback. The evidence supports these specific paths and this workload; broader compatibility, repeatable performance benchmarking and quantified per-process Vision utilization still require additional testing.
