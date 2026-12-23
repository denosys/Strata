# Strata Development Registry (official, versioned in repository)

Protocol: GIT-WORKFLOW C2.5 r5 (materialized: GIT-WORKFLOW.md v1.0 at the repository root, WS-B).
This file is the official registry. External resilience copy: external local archive
(identity verified by SHA256 at every synchronization).
Last update: 2026-12-23 — A.14 (WS-D GitHub connection results registered; WS-D closed; controlled registry sync).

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
| v0.2.37 | 7c98495a367b22cd968bb46f0a474058dbaf377b | missing (backfill pending separate authorization) | TBD | `rel/v0.2.37` created (A.4) at fb1ebd9caac85884f23b2159d78e2c4404947159 (base + initial registry commit A.4-b); advanced by registry docs commits (A.9 → 64e21295c4211c4ef7eff48e5347be34c9ae219c, A.10 → 531dd19f582c2d2db61d7ced6dadb9f1f45f058d, A.11 → 79c7dadb80db4f571dcd1047d5e47d45687877e7) and by the WS-B integration merge 21427c791b98b18834e15a751305b6ce2c0e6063; advances with each registry docs commit |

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

### git-workflow-doc (v0.2.37) — WS-B: GIT-WORKFLOW.md operational manual

- Status: completed and integrated (Phase C executed 2026-12-23 under separate authorization); task branch kept (not deleted).
- Branch: `work/v0.2.37/git-workflow-doc` (created from `rel/v0.2.37`; linear history per GIT-WORKFLOW.md §3.1).
- BASE (immutable): `531dd19f582c2d2db61d7ced6dadb9f1f45f058d` (= tip of `rel/v0.2.37` at creation).
- HEAD: `ecc3be25dc0f01e2bf779a1d0474c0e18dd5dc5e` (single parent = BASE).
- Commit: "docs: add GIT-WORKFLOW.md operational Git protocol v1.0 (C2.5 r5)" — author/committer:
  denosys <52093139+denosys@users.noreply.github.com>, 2026-12-22; content: GIT-WORKFLOW.md only
  (1 file, 368 insertions).
- Manual: GIT-WORKFLOW.md at the repository root — 29,868 bytes, 21 sections, English (repo convention) —
  SHA256 0F51FF388E44E1B5AE422DCC498E1D67CC78AD3DC68EDA262E0B9E454D06D796.
  Permanent rules only; current state lives in this registry (GIT-WORKFLOW.md §1).
- Patches archived (source gates 1–6 passed; each file verified for existence, size and SHA256;
  non-overwrite rule applied):
  - per-commit\individual\ecc3be25dc0f01e2bf779a1d0474c0e18dd5dc5e\0001-docs-add-GIT-WORKFLOW.md-operational-Git-protocol-v1.patch
    — 30,531 bytes — SHA256 611069DF99843EF48D0FA120AB277598081531E47D1458766BDDE49CB5FC87D0
  - per-commit\series\531dd19f5-ecc3be25d\0001-docs-add-GIT-WORKFLOW.md-operational-Git-protocol-v1.patch
    — 30,531 bytes — SHA256 611069DF99843EF48D0FA120AB277598081531E47D1458766BDDE49CB5FC87D0
    (byte-identical to the individual patch: same single commit, same options — expected)
  - aggregated\GITWORKFLOW-aggregated-531dd19f5_ecc3be25d.patch
    — 30,047 bytes — SHA256 79376120A31EEB5AC16B3E8F3DA115AF4D531BF4EF00D52BBE34A447A195F494
    verifications: `git apply --stat` = 1 file, 368 insertions (matches the commit);
    `git apply --check --reverse` from the task HEAD with a clean tree = exit 0.
- External archive copy: GIT-WORKFLOW-v1.0.md in the local archive — identity verified
  (SHA256 0F51FF38… identical on both sides, 29,868 bytes); source gate (branch / HEAD / clean file /
  destination absent) passed before copying.
- Build/test: not executed — documentation-only activity, no code changes (recorded explicitly per §6).
- Integration (Phase C, executed 2026-12-23 under separate authorization): merge --no-ff into
  `rel/v0.2.37`; merge commit 21427c791b98b18834e15a751305b6ce2c0e6063, parents
  79c7dadb80db4f571dcd1047d5e47d45687877e7 (rel pre-merge) and
  ecc3be25dc0f01e2bf779a1d0474c0e18dd5dc5e (WS-B tip); ort strategy, clean merge (no conflicts).
  §9 merge archival (existence/size/SHA256 verified):
  - merges\21427c791-vs-p1.patch — 30,047 bytes — SHA256
    79376120A31EEB5AC16B3E8F3DA115AF4D531BF4EF00D52BBE34A447A195F494
    (diff M^1 M: GIT-WORKFLOW.md, 368 insertions; byte-identical to the activity aggregated
    patch — same content and options, expected)
  - merges\21427c791-vs-p2.patch — 6,092 bytes — SHA256
    3C871FB2E16C857114FFF8491A263BE11C0B4CE0D7267F96903DB1A1343A7A91
    (diff M^2 M: docs/dev/INDEX.md, 42 insertions(+)/4 deletions(-) — the A.11 registry changes)
  The two diffs are alternative representations of the same merge (§9), never patches to apply
  consecutively; the Git history remains the source of truth.
- Open issues: none.

### multi-tool-pointers (v0.2.37) — §16 multi-tool entry pointers

- Status: saved and archived — integration pending (Phase C requires separate authorization).
- Branch: `work/v0.2.37/multi-tool-pointers` (created from `rel/v0.2.37`; linear history).
- BASE (immutable): `1b24353860bc35aadd6d7498186e668358502ea4` (= tip of `rel/v0.2.37` at creation).
- Commits (2, linear):
  - `95fe17a7a289321fe65eb936fe2de960dcb6a04b` — "docs: add CLAUDE.md tool entry point (GIT-WORKFLOW §16)":
    CLAUDE.md (new file, 695 bytes, worktree SHA256
    B74B8DA2086844E0D48D8974AE11F0D61413BCD47C23BE39E1A52A3003AEA540) — pure pointer file
    (GIT-WORKFLOW.md §16): central-documents references + §15 pointer for chat-agent collaboration;
    no rules duplicated.
  - `ba4473bfcd9a153d4e7c79c6afcbac79d1c50fa5` — "docs: add fork-local protocol pointer section to AGENTS.md (§16)":
    AGENTS.md only — fork-local block appended at the END of file (9 additions, 0 deletions; upstream
    content byte-intact, verified by numstat gate). Worktree SHA256 after edit
    67C3903B28FFBF44E733DDF0A9CDB25624CE9C334B2F2EC96BF82C7B438478AB; upstream baseline before edit
    6CFED9E9930988DAE12486ED7FCBF6C172D093F42C69ECF36462ED5975590D72. System core.autocrlf=true:
    content normalizes to LF in the index (uniform CRLF worktree, 144/0 line endings).
- Patches archived (5 files; existence/size/SHA256 verified; source gates 1–6 and non-overwrite rule passed):
  - per-commit\individual\95fe17a7a289321fe65eb936fe2de960dcb6a04b\0001-docs-add-CLAUDE.md-tool-entry-point-GIT-WORKFLOW-16.patch
    — 1,416 bytes — SHA256 CEBE67CB60E0170A96A4C121A827FE92DD55665C1DA0A3CA7E3DF680EEDC8424
  - per-commit\individual\ba4473bfcd9a153d4e7c79c6afcbac79d1c50fa5\0001-docs-add-fork-local-protocol-pointer-section-to-AGEN.patch
    — 1,519 bytes — SHA256 FA871FFC60035C6AEF63E98E2D4FFA648C6F61AD133A586B0EB4097FAB0EC919
  - per-commit\series\1b2435386-ba4473bfc\0001-docs-add-CLAUDE.md-tool-entry-point-GIT-WORKFLOW-16.patch
    — 1,420 bytes — SHA256 A2166A6975C1CF8393424E5C1F807639F0876C993B661B80C7CFE5AF204977DA
  - per-commit\series\1b2435386-ba4473bfc\0002-docs-add-fork-local-protocol-pointer-section-to-AGEN.patch
    — 1,523 bytes — SHA256 D8E5A879C5E55C3097EDD20B9AB68C718EA064C83512BBF7F79A1285A38C6CC0
  - aggregated\multi-tool-pointers-aggregated-1b2435386_ba4473bfc.patch
    — 1,840 bytes — SHA256 670D81E52B74EA1BCD5B41E73A298BB82EF71D870002A8AD86FA03C8958FA8F0
    verifications: `git apply --stat` = 2 files, 24 insertions (CLAUDE.md 15 + AGENTS.md 9);
    `git apply --check --reverse` from the task HEAD with a clean tree = exit 0.
- Build/test: not executed — documentation-only activity, no code changes (recorded explicitly per §6).
- Integration: Phase C (merge --no-ff into `rel/v0.2.37` + §9 merge archival) awaits separate
  authorization. Task branch kept (not deleted).
- Open issues: none.

### connectivity-check (v0.2.37) — WS-D publication rehearsal (D.6)

- Status: rehearsal completed and verified (D.6.1–D.6.4) — branch retained locally and on origin,
  NOT integrated (test-only content, empty commit).
- Branch: `work/v0.2.37/connectivity-check` (created from `rel/v0.2.37`; linear history).
- BASE (immutable): `88aa404889589bb6d9aa67b8816105cae107e6f1` (= tip of `rel/v0.2.37` at creation,
  after A.13).
- HEAD: `c710b70ee36c7ee1cc94e680f74b35eebe3c1297` — empty test commit (0 files, single parent = BASE;
  author/committer denosys <52093139+denosys@users.noreply.github.com>; subject "test: D.6 connectivity
  check - publication verification branch (retained, non-integrating)").
- D.6.2 patch artifacts: produced and verified by the operator in the local PowerShell terminal
  (manual execution path after a Cline shell-capture fault); NOT regenerated per operator instruction.
  Their hashes are not captured in this registry (produced outside Cline's capture).
- D.6.3 push (executed 2026-12-23 under explicit authorization): single explicit refspec
  `work/v0.2.37/connectivity-check:refs/heads/work/v0.2.37/connectivity-check`, no force; result
  `* [new branch]` — 36 objects, 21.56 KiB; no other ref touched.
- D.6.4 remote verification (read-only `ls-remote`): `refs/heads/work/v0.2.37/connectivity-check`
  present at `c710b70ee…` (visibility confirmed); `refs/heads/main` unchanged at
  `6528c057f375996fe382d3d3905b7cb2e5b98751`; `refs/heads/rel/v0.2.37` absent (never pushed);
  all other remote heads are pre-existing fork content, untouched.
- Working tree after rehearsal: state 2 (clean except the documented exception).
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
- Levels 2 (GitHub remote) and 3 (independent copy): not yet active for release content; publication
  capability proven by the WS-D rehearsal (D.6: test branch live on origin, `main` untouched). Full
  Level 2 activation requires separate authorization.
- GitHub connection: COMPLETE and verified (WS-D D.1–D.6) — remote `origin` configured toward the
  public fork, authentication verified, push capability proven by D.6.3 (single explicit refspec);
  operational security details are private documentation outside this repository.

## Workstreams (sequence: WS-A → WS-D → WS-B → WS-C)

- WS-A (safeguard 13 files): A.1–A.9 complete; Phase B executed (results recorded above; partial coverage). Next: Phase C integration into `rel/v0.2.37` (requires separate authorization; never automatic). Desktop patch kept untouched.
- WS-D (GitHub connection): COMPLETE (D.1–D.6; closure A.14). D.1 inventory; D.2 repository-local
  Git identity (denosys <52093139+denosys@users.noreply.github.com> — public commit identity only);
  D.3 authentication and API access verified (security posture review stays in private documentation
  outside this repository, per §20); D.4 push dry-run verified (exit 0, no remote ref created);
  D.5 additive two-entry fetch refspec + remote analysis (origin/main = 6528c057f…); D.6 publication
  rehearsal completed and verified — see activity section above.
- Environment reorganization: planned and SUSPENDED (operator decision 2026-12-22); documented privately
  outside this repository (local archive). The current environment remains in use, unchanged.
- WS-B (GIT-WORKFLOW.md manual): completed and integrated (merge 21427c791 into `rel/v0.2.37`,
  2026-12-23; task branch kept — see activity section above).
- Multi-tool entry pointers (GIT-WORKFLOW.md §16): completed and archived on
  `work/v0.2.37/multi-tool-pointers` (new CLAUDE.md + fork-local AGENTS.md section, 2 commits);
  integration Phase C awaits separate authorization — see activity section above.
- WS-C (fork public branding): pending (depends on WS-A and D.5).

## Revision history

- 2026-12-23: controlled update A.14 — WS-D (GitHub connection) results registered; WS-D closed:
  D.3 authentication/API verified (details private per §20); D.4 push dry-run verified; D.5 additive
  fetch refspec + remote analysis; D.6 publication rehearsal completed and verified (branch
  work/v0.2.37/connectivity-check, BASE 88aa40488…, empty test commit c710b70ee…, pushed under a
  single explicit refspec; remote visibility confirmed; main 6528c057f… unchanged; rel/v0.2.37 not
  pushed); D.6.2 artifacts operator-produced and verified (not regenerated); controlled registry sync.
- 2026-12-23: controlled update A.13 — multi-tool entry pointers activity registered: branch
  work/v0.2.37/multi-tool-pointers (BASE 1b2435386…), commits 95fe17a7a (CLAUDE.md, new pointer
  file) and ba4473bfc (AGENTS.md fork-local section, 9+/0−, upstream content byte-intact);
  5 patch files archived with SHA256 (aggregated 670D81E5…, apply checks exit 0); status saved
  and archived, NOT integrated (Phase C awaits separate authorization).
- 2026-12-23: controlled update A.12 — WS-B Phase C integration recorded: merge commit
  21427c791b98b18834e15a751305b6ce2c0e6063 into `rel/v0.2.37` (parents 79c7dadb8… and
  ecc3be25d…); §9 merge diffs archived with SHA256 (vs-p1 79376120…, vs-p2 3C871FB2…);
  activity status now integrated; task branch kept (not deleted).
- 2026-12-22: controlled update A.11 — WS-B recorded: GIT-WORKFLOW.md v1.0 manual (SHA256 0F51FF38…,
  29,868 bytes, 21 sections); commit ecc3be25dc0f01e2bf779a1d0474c0e18dd5dc5e on
  work/v0.2.37/git-workflow-doc (BASE 531dd19f5…); patches individual/series 611069DF… and aggregated
  79376120… with verifications; archive copy GIT-WORKFLOW-v1.0.md identity verified; WS-B completed,
  NOT integrated (Phase C awaits separate authorization).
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