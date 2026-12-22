# Strata Development Registry (official, versioned in repository)

Protocol: GIT-WORKFLOW C2.5 r5 (to be materialized as GIT-WORKFLOW.md in WS-B).
This file is the official registry. External resilience copy: external local archive
(identity verified by SHA256 at every synchronization).
Last update: 2026-12-22 — WS-A step A.3 (initialization).

## Rules for this registry

- Contains project technical state only: no account details, no machine details, no credential
  material. Private operational details (GitHub connection setup, local environment) live in
  documentation outside this repository, per GIT-WORKFLOW.md §20 (public/private separation).
- Updates: controlled edits preserving existing content; one docs-only commit per significant
  update, when commit authorization is granted.
- No overwrite of archived material; every generated file is verified for existence, size and SHA256.

## Releases

| Release | SHA | Tag | Probable base for `main` | Notes |
|---|---|---|---|---|
| v0.2.37 | 7c98495a367b22cd968bb46f0a474058dbaf377b | missing (backfill pending separate authorization) | TBD | current integration line; `rel/v0.2.37` reference not yet created (step A.4, pending) |

## Activities

### registered-host-pages (v0.2.37)

- Status: saving in progress — A.1 done, A.2 done, A.3 in progress; integration deferred (requires separate authorization).
- Branch: `cline/registered-host-pages-v0.2.37` (kept as-is, not renamed).
- BASE (immutable, registered once): `7c98495a367b22cd968bb46f0a474058dbaf377b`
- HEAD final: pending (safeguard commit not yet made; requires D.2 Git identity first).
- Files (13, census 2026-12-22, re-verified at A.2 — identical):
  - 12 modified (unstaged): `docs/AMD_HIP.md`, `engine/include/strata/core/expert_cache.hpp`,
    `engine/include/strata/core/layer.hpp`, `engine/include/strata/core/pin_budget.hpp`,
    `engine/include/strata/hip_compat/cuda_runtime.h`, `engine/include/strata/kernels/elementwise.hpp`,
    `engine/src/core/expert_cache.cpp`, `engine/src/core/layer.cpp`, `engine/src/core/session.cpp`,
    `engine/src/core/weights.cpp`, `engine/src/kernels/cuda/elementwise.cu`,
    `terminal/data/settings-register.json`
  - 1 untracked (activity): `engine/src/core/dense_staging.hpp`
  - staged: none. Diff totals: 12 files changed, 489 insertions(+), 30 deletions(-).
- Patch identity evidence — Desktop patch `Strata-registered-host-pages-v0.2.37.patch` (kept untouched):
  - E1 (index lines of patch vs regenerated diff, abbreviated ids): 12/12 tracked files identical — 2026-12-22.
  - E2 (full working-tree blob hash vs patch abbreviated id): `dense_staging.hpp` full hash
    `5d89c47270b8c2dee8fb8201b0bbc885c8270754` matches patch id `5d89c4727` (prefix coincidence,
    not a full 40-char vs 40-char comparison) — 2026-12-22.
  - E3 (`git apply --check -R`): NOT passed — exit 128, `error: invalid path
    'C:\Strata-Cline\engine\src\core\dense_staging.hpp'`. Recorded as the known `--no-index`
    absolute-path header issue in the patch's new-file section; NOT interpreted as content
    divergence. Reproduced twice (2026-12-22). Because `git apply` stops at the invalid header,
    E3 did not cover the other 12 files.
- Patches archived: none yet (pending step A.7).
- Build: not executed. Test: not executed. (Saving and verification are distinct: state recorded explicitly.)
- Open issues: none.

## Known working-tree exceptions

- One local exception exists in the working tree: a file not pertinent to the project, excluded
  from every commit, never committed, never modified, never deleted; `.gitignore` untouched.
  Its identity is deliberately not recorded in this public registry. Documented 2026-12-22.

## Working-tree state (GIT-WORKFLOW.md §7)

- Current: state 3 — "activity in progress to be secured" (census above; branch
  `cline/registered-host-pages-v0.2.37` @ `7c98495a3`). Reserved exclusively for this recovery.
- Expected after safeguard commit: state 2 (clean except the documented exception).

## Backup level

- Active: level 1 — local archive `C:\Strata-archive` (volume C:; does NOT protect against
  volume failure).
- Levels 2 (GitHub remote) and 3 (independent copy): not active; require explicit authorization (WS-D pending).
- GitHub connection: technical state only — remote `origin` configured toward the public fork;
  operational security details are private documentation outside this repository (WS-D pending).

## Workstreams (sequence: WS-A → WS-D → WS-B → WS-C)

- WS-A (safeguard 13 files): A.1 done (E3 not passed, documented); A.2 done (state 3 confirmed);
  A.3 in progress (this initialization). Next: A.4 (create `rel/v0.2.37` on `7c98495a3`, pending authorization).
- WS-D (GitHub connection): pending. D.2 (Git identity) is the prerequisite of ANY first commit,
  including the initial commit of this registry (A.4-b) and the safeguard commit (A.6).
- WS-B (GIT-WORKFLOW.md manual): pending (depends on A.4).
- WS-C (fork public branding): pending (depends on WS-A and D.5).

## Revision history

- 2026-12-22: registry created (WS-A step A.3 initialization, protocol C2.5 r5).