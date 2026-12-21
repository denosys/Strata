# GPU-PV release matrix

One row per upstream release. The `upstream/*` branch is the clean release baseline; the matching `gpu-pv/*` branch is where Windows HIP / Hyper-V GPU-PV fixes are ported and validated.

| Upstream release | Upstream commit | Baseline branch | GPU-PV branch | Port status | Runtime status |
|---|---|---|---|---|---|
| [v0.2.37](v0.2.37.md) | `7c98495a367b22cd968bb46f0a474058dbaf377b` | `upstream/v0.2.37` | `gpu-pv/v0.2.37` | READY FOR ANALYSIS | NOT EXERCISED |

## Status meanings

- **READY FOR ANALYSIS** — clean branch pair exists; release-specific port inventory has not yet been completed.
- **PORTING** — required changes have been identified and are being applied.
- **BUILT** — candidate compiles; runtime validation is still separate.
- **GPU-PV VERIFIED** — the target Windows Hyper-V GPU-PV path has passed the recorded runtime checks.
- **BLOCKED** — a specific blocker is documented in the release record.

Runtime status is always one of `PASS`, `FAIL`, or `NOT EXERCISED`. Update this index only when the release record has supporting evidence.
