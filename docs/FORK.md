# Strata — denosys fork

*What this repository is, what it changes relative to upstream Strata, and how much of that has
been verified. Written for visitors, for reviewers, and for anyone running Strata on AMD
hardware inside a virtualised Windows guest.*

> **Last reviewed:** 2026-12-24, against development registry entry A.17.

This repository is a **downstream fork** of [Strata](https://github.com/Niko1221/Strata). For
models, hardware, installation and the full documentation, start from the
[upstream README](https://github.com/Niko1221/Strata); this page does not repeat them.

## Why this fork exists

Two reasons, both practical.

**It covers a memory request that a virtualised guest refuses.** Strata's HIP backend asks Windows
for mapped host memory. In the Hyper-V GPU-PV guest where this change was developed and tested,
that request is refused, even for a single 4 KiB page. This fork adds a fallback for that case.
Whether the port merged here behaves the same way in that environment is a separate question,
answered under *What has been verified*.

**It keeps its receipts.** A fork that cannot show its work is hard to trust, and a fork with no
record of its work can be neither reviewed nor reproduced nor safely updated. So work done here is
recorded, and the record includes the checks that failed and the ones that never ran. The record
is not complete; its gaps are listed under *What this fork adds* rather than hidden.

## Relationship to upstream

| | |
|---|---|
| Upstream | [Niko1221/Strata](https://github.com/Niko1221/Strata) |
| This fork | [denosys/Strata](https://github.com/denosys/Strata) |
| Release line documented here | `rel/v0.2.37` — based on the `v0.2.37` release commit `7c98495a3`, engine `0.1.89` |
| License | MIT, unchanged from upstream — [LICENSE](../LICENSE) |

**What this page covers.** The development registry lists the release lines this fork documents,
and the work done on each. At present that is one line: `v0.2.37`, recorded from 2026-12-22
onward. This page describes that work and nothing else.

It is **not a history of the fork**. The fork has an earlier history — the protocol file itself
names a historical branch that ordinary work does not touch — and work based on other upstream
revisions is not described here, because the public registry does not record it. Where the
registry is silent, this page is silent too. For what is actually recorded, consult
[dev/INDEX.md](dev/INDEX.md).

Strata and its documentation are upstream's work. The license is MIT, copyright **2026 Niko1221
and the Strata contributors**, and this fork keeps that notice unaltered, as the license requires.

The model weights are a different matter. The license text covers "software and associated
documentation files", not models. The packages are not part of this repository and are fetched
from their own sources, which carry their own terms; this page does not state what those terms
are, because they have not been checked here.

The sponsorship and support links in the README belong to upstream, not to this fork. This fork
does not redistribute Strata under a different name and does not claim to be a separate product.

## What this fork adds

### 1. A pinned-memory fallback for HIP on Windows

The HIP backend allocates mapped host memory for several internal buffers. Where that allocation
is refused, the engine retries with **registered Windows pages**.

What the retry covers:

- **The doorbell** — the signal the GPU and host exchange while a kernel is still running. A
  driver that registers pages but fails the handshake reports the failed handshake during
  startup, instead of failing silently.
- **The two small QSA upload buffers**, `host_step` and `host_pos`. They retry when a pinned
  allocation fails for lack of memory, and a `qsa_state_init` message names the affected one.
- **The buffers the engine cannot run without** — the verify window's mapped staging, the session
  staging, and the pinned-memory headroom taken before the expert arena — through one allocator
  that registers ordinary pages when even a 4 KiB `hipHostMalloc` is refused.

Two limits of the mechanism itself: a genuine shortage still fails as before, and the retry does
not cover the host copy of streamed KV.

**Where this was observed.** The refusal, and the fallback succeeding, were seen in one environment
and no other: a Hyper-V GPU-PV guest, Windows 11 Enterprise 26H2, AMD Radeon RX 6900 XT XTXH
(`gfx1030`), 80 GiB RAM. Nothing here extends that to other virtualised platforms, to other GPUs
or to bare metal, and the registry does not claim it either.

For diagnosis:

| `STRATA_HIP_DOORBELL_HOST_REGISTER` | Behaviour |
|---|---|
| `1` | start with registered pages for the doorbell |
| `0` | use the driver's mapped allocation alone |
| unset | register only after an allocation reports out of memory (default) |

The change touches 13 files, 566 insertions and 30 deletions. It is described in
[AMD_HIP.md](AMD_HIP.md), under *Registered host memory in Windows HIP guests*.

### 2. A development record you can audit

Work done under the protocol is recorded in files versioned in this repository:

- **[GIT-WORKFLOW.md](../GIT-WORKFLOW.md)** — the operational Git protocol. Branch layout, an
  immutable BASE commit for each unit of work, patch archiving with SHA-256 under a non-overwrite
  rule, merge documentation by both parent diffs, and four authorization tiers. Machine- and
  account-specific material is kept out of it by design.
- **[dev/INDEX.md](dev/INDEX.md)** — the development registry. Releases, activities with their
  BASE and HEAD commits, archived patches with their SHA-256 values, build and test results, open
  issues, and a revision history.

The point is not the paperwork. It is that a claim can be checked.

Two practices make that possible. Both are visible in the registry rather than asserted here:

- A verification step that cannot run for missing tooling is recorded as *not run*. It is never
  recorded as passed.
- A failure is recorded with its evidence, and where the evidence does not settle a question the
  registry says so instead of guessing.

**The record is not complete.** Three gaps, stated rather than hidden:

- The commit that added the fork-local section to `AGENTS.md` was made directly on the integration
  branch under an explicit authorization. It is not a formal activity, so it carries no base and
  head record of its own and no archived patch.
- Two further commits — a cherry-pick, and the registry entry that recorded it — have no archived
  patch export either. Their content is described in the registry.
- Of the two failing documentation checks, one has a root cause the evidence did not settle.

A fork that hides its gaps is harder to trust than one that lists them.

## What has been verified, and what has not

This section matters more than the feature does.

**Verified on hardware — an earlier port of the change.**

> **Measured on:** AMD Radeon RX 6900 XT XTXH (`gfx1030`) in a Hyper-V GPU-PV guest, Windows 11
> Enterprise 26H2, 80 GiB RAM, two logical HIP devices; Qwen4 at geometry `q4_lite`; engine
> `0.1.88` with TheRock `10.2.0a20260930`; workload: text inference, CPU Vision, functional HIP
> Vision reader, NativeHead VRAM residency. Test of 2026-12-21.

| Item | Result |
|---|---|
| Text inference | PASS |
| CPU Vision | PASS |
| Functional HIP Vision reader | PASS |
| NativeHead VRAM residency | PASS |
| Registered-page coverage | PASS |

GPU utilization during the Vision request was not independently quantified.

**Not verified — the port merged here.** That test ran on source base `5e99cab09`, engine `0.1.88`,
branch `test/windows-hip-registered-pages-0.2.36.1`. The port merged here targets `v0.2.37`,
engine `0.1.89`, and has **not** been compiled for HIP, CUDA or Metal in the environment where
this fork is developed, and has **not** been re-tested on hardware there. The registry records
`hip-compile`, `cuda-compile` and `cmake-metal` as *not run*, for missing tooling.

So the approach is hardware-proven; this port is not. Until a HIP build and a hardware run are
recorded for it, treat the `v0.2.37` port as unvalidated.

## Planned

Listed so that "planned" is never mistaken for "done".

- Compile the `v0.2.37` port for HIP, re-run the hardware test against it, and record the result
  in the registry.
- Publish the integration branch to the remote and tag the release.
- Backfill an annotated `v0.2.37` tag at the release commit.

## Scope and non-goals

This fork is not a performance project: it makes no speed or throughput claims and publishes no
benchmarks of its own. It is not a redistribution of Strata under a new name. It does not fork
upstream's documentation or its model support.

It stays small. Changes are taken one problem at a time, each with its own record.

## Where to go

| | |
|---|---|
| Upstream project, issues, releases | [Niko1221/Strata](https://github.com/Niko1221/Strata) |
| Models, hardware, installation | [upstream README](https://github.com/Niko1221/Strata) |
| AMD and HIP detail | [AMD_HIP.md](AMD_HIP.md) |
| How this fork records its work | [GIT-WORKFLOW.md](../GIT-WORKFLOW.md) · [dev/INDEX.md](dev/INDEX.md) |
