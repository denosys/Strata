# GPU-PV release porting

This area keeps the fork aligned with Strata releases while maintaining a clean, parallel Windows HIP / Hyper-V GPU-PV port.

The rule is: **one upstream release, one immutable baseline branch, one matching GPU-PV work branch.**

## Branch model

For every upstream release `vX.Y.Z`, create this pair at the exact commit targeted by the upstream tag:

| Branch | Purpose | Mutability |
|---|---|---|
| `upstream/vX.Y.Z` | Exact snapshot of `Niko1221/Strata` release tag | Immutable; never commit fixes here |
| `gpu-pv/vX.Y.Z` | Release-specific Windows HIP / GPU-PV port | Working branch; receives reviewed fixes |

Both branches must start at the same upstream commit. Record the tag and commit SHA in the release record and verify both branch heads.

## Release-to-release rules

1. Start every new pair from that release's exact upstream tag commit, never from `main` or an older GPU-PV branch.
2. Compare the new release with the previous release and classify each existing local change as `ALREADY UPSTREAM`, `PORT`, `REWORK`, `OBSOLETE`, or `NOT APPLICABLE`.
3. Carry forward only changes that remain necessary. Cherry-pick isolated commits or reimplement the specific change after reviewing the new call sites. Do not merge an entire older test branch into a new release.
4. Keep each functional fix in a distinct, descriptive commit on the matching `gpu-pv/vX.Y.Z` branch. Record its rationale, affected files/call sites, and test evidence in that release record.
5. Preserve every existing reference branch, test branch, build, package, configuration, and report. A newer release never replaces historical evidence.

## What belongs where

- This directory on `main`: release index, release records, templates, and porting procedure only. Release-specific source fixes belong on `gpu-pv/vX.Y.Z`.
- `upstream/vX.Y.Z`: clean upstream source snapshot only.
- `gpu-pv/vX.Y.Z`: source changes required for the Windows HIP / GPU-PV target.
- `docs/bench-results` and `test-reports`: durable text reports and evidence references. Do not commit large build binaries; record their exact paths and SHA-256 instead.

## Evidence standard

Every test result must be marked `PASS`, `FAIL`, or `NOT EXERCISED`. A successful build is not a GPU-PV runtime pass. Record at least:

- upstream tag and commit; GPU-PV branch commit;
- app, control, and engine versions; toolchain / ROCm-TheRock version;
- host and guest OS, VM configuration, GPU model and architecture;
- exact model, quantization, context, workload and launch configuration;
- build/package SHA-256, relevant logs, and measured result.

Keep baseline and candidate results distinguishable. Do not describe a path as GPU-accelerated unless the evidence confirms actual HIP execution on the virtualized GPU.

## Release lifecycle

`release-tracker` discovery is the trigger to inspect a new upstream tag. The tracker is read-only: it does not create branches or port fixes. Once a release is verified, create the branch pair, add its release record and update the index. The version record is the handoff document for subsequent code analysis, porting and validation.
