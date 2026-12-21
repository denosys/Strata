# Strata vX.Y.Z — Windows HIP / Hyper-V GPU-PV port

## Upstream identity

| Field | Value |
|---|---|
| Upstream repository | `Niko1221/Strata` |
| Release tag | `vX.Y.Z` |
| Published | YYYY-MM-DD |
| Tagged commit | `<full SHA>` |
| App | `<version>` |
| Control | `<version>` |
| Engine | `<version>` |
| Clean baseline | `upstream/vX.Y.Z` |
| Port branch | `gpu-pv/vX.Y.Z` |

Both branches must start at the exact upstream tag commit. Keep the baseline immutable.

## Target

Windows HIP / Hyper-V GPU-PV target hardware, operating systems, model, quantization and workload.

## Port inventory

For every candidate fix, record affected files and call sites, origin commit/branch, disposition (`ALREADY UPSTREAM`, `PORT`, `REWORK`, `OBSOLETE`, `NOT APPLICABLE`), and rationale.

| Candidate change | Files / call sites | Disposition | Port commit | Evidence |
|---|---|---|---|---|

## Validation record

Use only `PASS`, `FAIL`, or `NOT EXERCISED`. Keep build success separate from GPU-PV runtime success.

| Stage | Result | Build / test evidence |
|---|---|---|
| Source inventory | NOT EXERCISED | |
| Windows HIP build | NOT EXERCISED | |
| Hyper-V GPU-PV runtime | NOT EXERCISED | |
| GPU performance / regression comparison | NOT EXERCISED | |

## Build identity

Record app/control/engine versions, toolchain, commit SHA, package SHA-256, model/configuration, host/guest/VM/GPU details, and log/report paths. Do not store large build binaries in Git.

## Change log

- YYYY-MM-DD — Initial release branch pair created.
