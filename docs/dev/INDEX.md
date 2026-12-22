# Strata Development Registry (official, versioned in repository)

Protocol: GIT-WORKFLOW C2.5 r5 (to be materialized as GIT-WORKFLOW.md in WS-B).
This file is the official registry. External resilience copy: external local archive
(identity verified by SHA256 at every synchronization).
Last update: 2026-12-22 — WS-A A.10 (Phase B results recorded; controlled registry sync).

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
| v0.2.37 | 7c98495a367b22cd968bb46f0a474058dbaf377b | missing (backfill pending separate authorization) | TBD | `rel/v0.2.37` created (A.4) at fb1ebd9caac85884f23b2159d78e2c4404947159 (base + initial registry commit A.4-b); advances with each registry docs commit |

## Activities

### registered-host-pages (v0.2.37)

- Status: saved, archived and Phase-B-verified (partial coverage) — integration deferred (Phase C requires separate authorization).
- Branch: `cline/registered-host-pages-v0.2.37` (kept as-is, not renamed).
- BASE (immutable, registered once): `7c98495a367b22cd968bb46f0a474058dbaf377b`
- HEAD final: 4ce97d91dcdf041a5808c4ca8b19b5098e617969 (safeguard commit A.6; single parent = BASE;
  author/committer: denosys <52093139+denosys@users.noreply.github.com>, 2026-12-22 20:56:34 +0100;
  subject: "hip: retry pinned allocations with registered Windows pages (doorbell, QSA uploads, staging)").
- Files (13, census 2026-12-22, re-verified at A.2 — identical):
  - 12 modified (unstaged): `docs/AMD_HIP.md`, `engine/include/strata/core/expert_cache.hpp`,
    `engine/include/strata/core/layer.hpp`, `engine/include/strata/core/pin_budget.hpp`,
    `engine/include/strata/hip_compat/cuda_runtime.h`, `engine/include/strata/kernels/elementwise.hpp`,
    `engine/src/core/expert_cache.cpp`, `engine/src/core/layer.cpp`, `engine/src/core/session.cpp`,
    `engine/src/core/weights.cpp`, `engine/src/kernels/cuda/elementwise.cu`,
    `terminal/data/settings-register.json`
  - 1 untracked (activity): `engine/src/core/dense_staging.hpp`
  - committed in A.6: 13 files changed, 566 insertions(+), 30 deletions(-)
    (489 insertions on the 12 modified files + 77 lines of the new file, per census and commit stats).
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
- Patches archived (A.7; each verified for existence, size and SHA256; non-overwrite rule applied):
  - per-commit\individual\4ce97d91dcdf041a5808c4ca8b19b5098e617969\0001-hip-retry-pinned-allocations-with-registered-Windows.patch
    — 43,910 bytes — SHA256 6AD4A1179CE8049A59EAE90186E4A0A75A8E43FE70BD2D9A82404AEBECE4D537
  - per-commit\series\7c98495a3-4ce97d91d\0001-hip-retry-pinned-allocations-with-registered-Windows.patch
    — 43,910 bytes — SHA256 6AD4A1179CE8049A59EAE90186E4A0A75A8E43FE70BD2D9A82404AEBECE4D537
    (byte-identical to the individual patch: same commit, same options — expected)
  - aggregated\TASK-aggregated-7c98495a3_4ce97d91d.patch
    — 41,915 bytes — SHA256 02A80058AAF1D836F88F59691C32A9F9161BC3A498EDA381BF869F1D9537165E
    verifications: `git apply --stat` = 13 files, 566(+)/30(-), matches the commit;
    `git apply --check --reverse` on the clean activity working tree = exit 0 (E3 passed for the
    aggregated patch, unlike the Desktop patch whose new-file section uses --no-index headers).
- Build/test (Phase B, executed 2026-12-22 21:27 local): `python tools/check` — **1 passed / 1 failed / 12 not run (of 14), overall exit code 1**.
  - cmake-cpu: PASSED (272 tests, 0 failed, 5 skipped, 630 s).
  - docs: FAILED — sub-checks "capability table" and "bench results index" (exit 1); their inputs are documentation data files, UNRELATED to this activity's 13 files (verified by source inspection). 5 docs sub-checks passed, including "settings register" (validates this activity's terminal/data/settings-register.json change) and "links".
  - 12 steps NOT RUN on this machine for missing tooling (pytest, torch, Node.js/npm, CUDA/HIP toolkits, macOS-only Metal): py-tests, py-serve, py-tools, py-optional, snapshot, app-gate, host-typecheck, host-test, host-build, cuda-compile, hip-compile, cmake-metal. Consequence: compilation coverage for this activity's engine changes (HIP/CUDA paths) is NOT locally verified — CI/backend machine required (AGENTS.md rule). Recorded as "not run", never as "passed".
  - Full output archived in the local build-log folder under dated names check-20261222-212729.log/.json.
  - Note: saving and verification remain distinct; this activity's content integrity is proven by the archived patch SHA256 values and the apply checks above, not by Phase B.
- Open issues: none.

## Known working-tree exceptions

- One local exception exists in the working tree: a file not pertinent to the project, excluded
  from every commit, never committed, never modified, never deleted; `.gitignore` untouched.
  Its identity is deliberately not recorded in this public registry. Documented 2026-12-22.

## Working-tree state (GIT-WORKFLOW.md §7)

- Current: state 2 — clean except the documented exception (since the A.6 safeguard commit).
- Previous: state 3 — "activity in progress to be secured" (census of 2026-12-22 recorded above;
  branch `cline/registered-host-pages-v0.2.37` @ `7c98495a3`). Reserved exclusively for that
  recovery; the census is preserved in this registry's git history (commit fb1ebd9ca).

## Backup level

- Active: level 1 — local archive `C:\Strata-archive` (volume C:; does NOT protect against
  volume failure).
- Levels 2 (GitHub remote) and 3 (independent copy): not active; require explicit authorization (WS-D pending).
- GitHub connection: technical state only — remote `origin` configured toward the public fork;
  operational security details are private documentation outside this repository (WS-D pending).

## Workstreams (sequence: WS-A → WS-D → WS-B → WS-C)

- WS-A (safeguard 13 files): A.1–A.9 complete; Phase B executed (results recorded above; partial coverage). Next: Phase C integration into `rel/v0.2.37` (requires separate authorization; never automatic). Desktop patch kept untouched.
- WS-D (GitHub connection): D.1 done (inventory); D.2 done (repository-local Git identity configured:
  denosys <52093139+denosys@users.noreply.github.com> — public commit identity only). D.3–D.6 pending:
  credential setup awaits an operator action and separate authorization; no push before then.
- Environment reorganization: planned and SUSPENDED (operator decision 2026-12-22); documented privately
  outside this repository (local archive). The current environment remains in use, unchanged.
- WS-B (GIT-WORKFLOW.md manual): pending (dependency A.4 satisfied; can start on authorization).
- WS-C (fork public branding): pending (depends on WS-A and D.5).

## Revision history

- 2026-12-22: controlled update A.10 — Phase B results recorded (`python tools/check`: 1 passed /
  1 failed / 12 not run of 14; exit 1; docs failures unrelated to this activity; cmake-cpu PASSED
  with 272 tests); environment reorganization noted as planned-and-suspended with private
  documentation outside the repository.
- 2026-12-22: controlled update A.9 — WS-A results A.1–A.8 recorded: safeguard commit
  4ce97d91dcdf041a5808c4ca8b19b5098e617969 (13 files, 566+/30-, parent BASE 7c98495a3);
  patches archived with SHA256 (individual/series 6AD4A117…, aggregated 02A80058…) and
  verifications (apply --stat, apply --check --reverse exit 0); working-tree state now 2;
  `rel/v0.2.37` at fb1ebd9ca; D.2 done. Build/test remain "not executed".
- 2026-12-22: registry created (WS-A step A.3 initialization, protocol C2.5 r5).