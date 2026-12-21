# Windows HIP / Hyper-V GPU-PV test — Strata 0.2.36.1

**Test date:** 2026-12-21  
**Result:** PASS for the tested Qwen4 text-inference path and CPU Vision path.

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

The diagnostic configuration used the new package's own `strata-vision.exe` and retained `vision.gpu = false`. An image/screenshot was submitted through the Web UI; Qwen4 successfully read and recognized all text visible in that image.

This verifies the integrated image-input path with the new package's CPU Vision reader and the HIP text engine. It does **not** validate the separate `strata-vision-hip.exe` GPU Vision executable, which was present in the package but was not selected in this test.

## Scope and remaining work

Validated on this guest and workload:

- Windows HIP device discovery under Hyper-V GPU-PV
- HIP self-test and arena allocation checks
- Qwen4-35B-A3B text inference using the registered-host-pages port
- Server/Web UI request path
- End-to-end image input with the package's CPU Vision reader

Not covered by this test:

- GPU Vision via `strata-vision-hip.exe`
- Other model families, quantizations, geometries or GPU architectures
- Repeated controlled performance measurements
- The Tauri Desktop App, Node host and packaged Strata Control lifecycle

**Conclusion:** the registered-host-pages port applied to the Strata 0.2.36.1 source base compiled into a Windows HIP package and passed real inference and CPU Vision functional tests in the Hyper-V GPU-PV guest described above. The evidence supports this specific port and workload; broader compatibility still requires additional testing.
