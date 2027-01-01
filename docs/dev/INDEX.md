# Strata Development Registry (official, versioned in repository)

Protocol: GIT-WORKFLOW C2.5 r5 (materialized: GIT-WORKFLOW.md v1.0 at the repository root, WS-B).
This file is the official registry. External resilience copy: external local archive
(identity verified by SHA256 at every synchronization).
Last update: 2027-01-01 — A.30 (**community benchmark published as upstream PR #13073**: branch
  `benchmark/community-rx-6900-xt-gpu-p` cut from **upstream** `main` (`0ad1f3d24…` = tag `v0.2.48`,
  fetched by URL, no remote-config change) in the isolated worktree `C:\Dev\Strata\pr-bench`; HEAD
  `b3397fccf…`, docs-only, 5 files; pushed to `origin` as a new branch with a single explicit refspec
  (no force), ls-remote verified, fork `main` untouched (`5292c2c82…`). Upstream CI "Docs" check
  succeeded. Open, awaiting maintainer review; worktree and branch kept until merge (removal =
  separate authorization). The A.29 header note is superseded by this entry and stays valid for the
  0.2.48 port.)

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
| v0.2.37 | 7c98495a367b22cd968bb46f0a474058dbaf377b | **v0.2.37** — annotated, object `04cb013f85b7b16e9db20a77bb210a927323b87d`, dereferences to the commit above | TBD | `rel/v0.2.37` created (A.4) at fb1ebd9caac85884f23b2159d78e2c4404947159 (base + initial registry commit A.4-b); advanced by registry docs commits (A.9 → 64e21295c4211c4ef7eff48e5347be34c9ae219c, A.10 → 531dd19f582c2d2db61d7ced6dadb9f1f45f058d, A.11 → 79c7dadb80db4f571dcd1047d5e47d45687877e7) and by the WS-B integration merge 21427c791b98b18834e15a751305b6ce2c0e6063 and by the WS-A integration merge ddae6d969349e298d3f9ff91928f9b1fc0733e9a and by the WS-C integration merge 9c568b4705ed6ec18adc666356de805268db38f5; advances with each registry docs commit |

The tag `v0.2.37` identifies the **upstream** release commit — the fork's base — and **not** the tip of
the fork's release line. Checking out `v0.2.37` reproduces the upstream state, not the content of
`rel/v0.2.37`. The fork's release content is carried by `rel/v0.2.37` and is not reachable through this
tag. Recorded so that the two are never conflated.

## Activities

### registered-host-pages (v0.2.37)

- Status: integrated (Phase C executed 2026-12-23 under separate authorization); Phase B re-executed on the
  pre-merge `rel/v0.2.37` tree (2026-12-23); task branch kept (not deleted).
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
- Phase B re-executed 2026-12-23 21:31 on the PRE-MERGE `rel/v0.2.37` tree (HEAD 66986d23d8bc4ec87fcffb7033cea877e72c2dfb),
  before Phase C, per AGENTS.md ("Before a merge run the whole check, not the folder you changed") and GIT-WORKFLOW.md §11.
  Command: `python tools/check --scratch <scratch> --keep --json <result.json>` — all 14 steps; no --only/--skip/--shard/--strict.
  Result: **1 passed / 1 failed / 12 not run (of 14), overall exit code 1 (observed)**. Gate 0 = OK, final gate = OK.
  - PASSED (1): cmake-cpu — 272 passed, 0 failed, 5 skipped, 6m30s (390.8 s). CTest: "100% tests passed out of 277",
    "Total Test time (real) = 319.40 sec". MSVC 19.44.35230.0, CMake 4.4.4, build [635/635].
    Skipped: device_error_exit_test, expert_multi_test, expert_parity, pool_test, act_avx512_verify.
    Configure line: "strata tests: ON - cpu (gpu tests not registered: neither STRATA_ENABLE_CUDA nor STRATA_ENABLE_HIP
    is on) (native-expert tests not registered: STRATA_NATIVE_EXPERTS=OFF)" — the cmake-cpu PASS therefore does NOT
    cover the GPU/HIP paths this activity modifies.
  - FAILED (1): docs — 5 sub-checks passed, 2 failed, 0m15s (15.9 s). Detail below.
  - NOT RUN (12), recorded as "not run", never as "passed" (GIT-WORKFLOW.md §11): cmake-metal (macOS only),
    cuda-compile (no CUDA toolkit), hip-compile (no ROCm/HIP SDK detected), py-tests, py-serve, py-tools, snapshot,
    app-gate (pytest not installed), py-optional (torch not installed), host-typecheck, host-test, host-build
    (Node.js not on PATH).
  - Archived artifacts (C:\Strata-archive\logs\build\). SHA256 reported by the operator from the local terminal
    output of 2026-12-23; formally validated (64 hex), NOT recomputed by the agent:
    - check-20261223-213101.log           — 81A7481C65489681626F3053CDF6A94C872DAF27A2D424B26D164A4737AB8BC6
    - check-20261223-213101.json          — 5C360DD303A156AA13A0FFA98BD39EFECB0D2C47E6AF9572A5617D567B4B8741
    - check-20261223-213101-docs.log      — 8A321AEB31C182E0D36D4FD07990A901D67DD8E5876966E343F4F6437FDC786B
    - check-20261223-213101-cmake-cpu.log — 2C00AF0B2DA5E824142D7620DD967C78DA699647953D89B4F506D3CB26020E08
    Expected set is exactly these 4 files: only cmake-cpu and docs create a step log (the other 12 steps exit
    before run_cmd for missing tooling); the wrapper adds console.log and result.json. No artifact missing.
- The two failed docs sub-checks, with the ORIGINAL messages of the 2026-12-23 docs.log. The 2026-12-22 run lost
  them (its scratch was removed by Scratch.cleanup, tools/check lines 95-98, so only the exit codes were archived):
  those original messages remain NOT AVAILABLE and are NOT retro-attributed to this run.
  - capability table (exit 1): "FAIL docs/CAPABILITIES.md is not what tools/capability_table.py would write
    (run --write)" / "capability table: 1 problem(s)" — single problem, from tools/capability_table.py lines
    210-211; validate() reported none, and the <!-- cap:... --> blocks of AI_SETUP.md / AI_REFERENCE.md are current.
  - bench results index (exit 1): "FAIL docs/bench-results/README.md is out of date (run python tools/bench_results_index.py)"
    — from tools/bench_results_index.py lines 74-76.
  Sub-checks passed (5): links ("149 current pages, all local links resolve"), release manifest
  ("ok (0.2.37, engine 0.1.89)"), settings register (exit 0), check_vendored (ok), check_no_ggml --sources
  ("74 files carry provenance wording, 0 problem(s)"). Note: `links` now covers 149 current pages INCLUDING
  GIT-WORKFLOW.md (absent from the tree on 2026-12-22), and all local links resolve.
- Independence of the two docs failures from this activity's 13 files, and their root cause — treated
  SEPARATELY, because the two checks determine their inputs differently.
- capability table — NOT related to this activity; root cause determined.
  1. Disjointness: its inputs (docs/data/capabilities.json, docs/data/release.json, docs/CAPABILITIES.md,
     docs/AI_SETUP.md, docs/AI_REFERENCE.md — lines 26-29) are absent from the 13-file census of this
     activity; they are named paths opened with open()/json.load (lines 40-42, 179-181).
  2. Inputs unchanged since BASE: `git diff --name-only 7c98495a3… rel/v0.2.37` → only GIT-WORKFLOW.md and
     docs/dev/INDEX.md.
  3. Reproducible on two different trees: same failure and exit code on 2026-12-22 (activity tree) and
     2026-12-23 (pre-merge rel tree).
  4. No filesystem-scan mechanism — static inspection of the whole file (lines 1-225): no os.listdir,
     os.walk, glob, shutil or pathlib scan; the only filesystem access is on the named paths above, plus
     os.path.exists on docs/CAPABILITIES.md (line 210). doc_pages is imported only for its ROOT constant
     (line 25), never for its scanning functions. Local untracked OR ignored content therefore cannot
     influence this check.
  Conclusion: divergence between docs/CAPABILITIES.md and the generator output, in tracked files,
  pre-existing in the release line. Not fixed here: fixing would touch files outside this activity's
  census (§5 isolation) and needs a separate activity.
- bench results index — NOT related to this activity; root cause NOT fully determined.
  1. Disjointness: its input (docs/bench-results/) is absent from the 13-file census of this activity, so
     this activity's committed changes cannot influence it. This part IS established.
  2. Tracked inputs unchanged since BASE (same command as above).
  3. Reproducible on two different trees: same failure and exit code on 2026-12-22 and 2026-12-23. Both
     runs share the same local environment, so this is consistent with — but not proof of — a tracked cause.
  4. LIMIT, local ignored content NOT excluded: build() (lines 43-47) enumerates docs/bench-results/ with
     os.listdir, i.e. directly from the filesystem and irrespective of .gitignore. The Gate 0 / final-gate
     observation (`git status --porcelain=v1` shows only ?? PowerShell-history-export.txt, at the repository
     root) excludes NON-ignored untracked content only: that command does not list ignored files. Whether
     ignored content exists under docs/bench-results/ has NOT been verified, and .gitignore has not been read.
  Conclusion: independence from this activity is established; the root cause is EITHER committed index
  staleness in the release line OR local ignored content under docs/bench-results/ (or both). The second
  possibility is not excluded and is recorded as unverified. Not fixed here either way: fixing would touch
  files outside this activity's census (§5 isolation) and needs a separate activity.
- Backend build gaps — declared, NOT presented as verified: compilation of the backends this activity touches
  is NOT locally verified. hip-compile, cuda-compile and cmake-metal are "not run" for missing tooling, per
  the tool's verbatim output. Coverage requires a machine with the toolkits or CI (AGENTS.md: build every
  backend a file touches, or name what was not built).
- Tool-reported reason vs actual local condition — recorded separately, never merged:
  - hip-compile: verbatim "no ROCm / HIP SDK (clang++ not found under ROCM_PATH, HIP_PATH)". Actual condition:
    TheRock ROCm present at C:\Strata-src\.rocm-win but not reachable from the current configuration
    (rocm_root(), tools/check lines 376-384, looks only under ROCM_PATH/HIP_PATH). Provenance: corroborated by
    GIT-WORKFLOW.md §20 line 363. No configuration changed.
  - host steps: verbatim "Node.js is not installed (needs >= 24.12)". This message is MISLEADING on this
    machine: Node.js is present but outside PATH (node_version() uses shutil.which) and npm is absent.
    Provenance: declared by the operator, NOT verified by the agent. No installation, no PATH change.
  - snapshot: the recorded impediment is pytest; Node >= 24.12 is a SECOND impediment, not a substitute
    (need_node=True, tools/check line 590).
- Integration (Phase C, executed 2026-12-23 under separate authorization): merge --no-ff of
  `cline/registered-host-pages-v0.2.37` into `rel/v0.2.37`; merge commit ddae6d969349e298d3f9ff91928f9b1fc0733e9a,
  parents 66986d23d8bc4ec87fcffb7033cea877e72c2dfb (rel pre-merge) and
  4ce97d91dcdf041a5808c4ca8b19b5098e617969 (WS-A tip); ort strategy, clean merge (no conflicts),
  2026-12-23 22:30:44 +0100. Task branch kept (not deleted).
  §9 merge archival (existence/size/SHA256 verified):
  - merges\ddae6d969-vs-p1.patch — 41,915 bytes — SHA256
    02A80058AAF1D836F88F59691C32A9F9161BC3A498EDA381BF869F1D9537165E
    (diff M^1 M: 13 files, 566 insertions(+), 30 deletions(-); byte-identical to the activity aggregated
    patch TASK-aggregated-7c98495a3_4ce97d91d.patch — same content, same options, expected)
  - merges\ddae6d969-vs-p2.patch — 50,459 bytes — SHA256
    46EF762115BCE07C40685DB5D42817D1FF50FC7AE9467812FC6FE185AAB46AC7
    (diff M^2 M: changes coming from the release relative to the task BASE — GIT-WORKFLOW.md and
    docs/dev/INDEX.md, both whole-file additions because INDEX.md was created after this activity's BASE.
    File list not enumerated; the size explanation is a deduction, not a verification.)
  The two diffs are alternative representations of the same merge (§9), never patches to apply consecutively;
  the Git history remains the source of truth.
- Open issues: none registered against this activity's implementation — no known implementation defect.
  Distinct from, and NOT covered by that: compilation coverage for the HIP/CUDA/Metal paths it touches is
  INCOMPLETE and declared above — hip-compile, cuda-compile and cmake-metal are "not run" for missing
  tooling, and the cmake-cpu PASS does not register GPU/HIP tests ("gpu tests not registered: neither
  STRATA_ENABLE_CUDA nor STRATA_ENABLE_HIP is on"). A coverage gap, not a defect; closing it requires a
  machine with the toolkits or CI (AGENTS.md).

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

- Status: **partially integrated** — selective Phase C executed 2026-12-24 under separate authorization:
  only the CLAUDE.md commit was cherry-picked onto `rel/v0.2.37`; the AGENTS.md commit was deliberately
  NOT integrated. Task branch and archived patches untouched.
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
- Integration: **selective Phase C, executed 2026-12-24 under separate authorization** — deliberately
  NOT the §11 merge-of-the-whole-task-branch form. Reason: commit 655257db2cbad7bad355eab92c25f89dc4c31cc9
  (2026-12-24, committed directly on `rel/v0.2.37` under §16/§17 tier T2) added a fork-local protocol
  and operational memory section to AGENTS.md at lines 17-33, which already covers the pointer function
  of `ba4473bfc`; integrating both would have placed two overlapping fork-local sections on the
  integration branch. Selective integration of chosen commits is provided for by §10 and §15.
  - Integrated — `95fe17a7a289321fe65eb936fe2de960dcb6a04b` (CLAUDE.md), cherry-picked with `-x` onto
    `rel/v0.2.37` as `874bac5fe02784b1bc1561c01a85d2e096d9cb9d`, single parent
    `655257db2cbad7bad355eab92c25f89dc4c31cc9`. Verified: `git diff --numstat 655257db2… 874bac5fe…`
    = `15  0  CLAUDE.md` — one file only, AGENTS.md untouched. Message body carries the tracking line
    "(cherry picked from commit 95fe17a7a289321fe65eb936fe2de960dcb6a04b)". Author date preserved
    (2026-12-23 01:39:17 +0100). No conflicts.
  - NOT integrated — `ba4473bfcd9a153d4e7c79c6afcbac79d1c50fa5` (AGENTS.md fork-local block, 9
    additions). Function covered by 655257db2 above. The commit stays on the task branch; nothing was
    rewritten or rebased.
  - Pre-condition checked before the cherry-pick: `git show --numstat 95fe17a7a…` = `15  0  CLAUDE.md`
    with parent `1b2435386…` (= the registered BASE), confirming the commit touches CLAUDE.md only.
  - Task-branch integrity proven, not assumed: `rev-parse work/v0.2.37/multi-tool-pointers` returned
    `ba4473bfcd9a153d4e7c79c6afcbac79d1c50fa5` both before and after the cherry-pick. All five
    archived patch SHA256 values above are unchanged and remain valid.
  - Working tree after: state 2, only the registered untracked exception.
- Open issues: the AGENTS.md block of this activity is intentionally left unintegrated. If the section
  added by 655257db2 is ever removed from AGENTS.md, `ba4473bfc` becomes relevant again.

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

### fork-branding (v0.2.37) — WS-C: fork public identity

- Status: **integrated** (Phase C executed 2026-12-24 under separate authorization); task branch kept
  (not deleted). Phase B was verified with the full check before integration.
- Branch: `work/v0.2.37/fork-branding` (created from `rel/v0.2.37`; linear history per §3.1).
- BASE (immutable): `55daaba1635a91388f344ab731205b509c964c3c` (= tip of `rel/v0.2.37` at creation,
  the A.16 commit).
- Commits on the task branch (2, linear):
  - `23ee1641a5e45ff461f67b9c7c192e7b4feee5e2` — "docs: add fork identity page and fork notice (WS-C)"
    (single parent = BASE; author/committer: denosys <52093139+denosys@users.noreply.github.com>,
    2026-12-24 11:06:28 +0100). This is the activity's content HEAD and the head the archived
    patches describe.
  - `cfb51cd8f81d94e11ee29cfe66e90b82f439cea7` — "docs: record WS-C fork-branding in dev registry
    (A.17, protocol C2.5 r5)" (single parent = the commit above). This is the branch tip and merge
    parent 2. Its SHA could not be recorded inside A.17 itself — a file cannot contain the hash of
    the commit that carries it — so A.18 records it here.
- Files (3; 191 insertions, 0 deletions):
  - `README.md` (modified, 9 additions) — fork notice as a GitHub `IMPORTANT` alert, placed after the
    tagline and before the navigation links. The upstream header, badges, sponsor links and
    translations are untouched; no upstream line was removed.
  - `docs/FORK.md` (new, 181 lines) — the fork identity page.
  - `docs/README.md` (modified, 1 addition) — one line under "Developers and contributors".
- Editorial constraints taken from the repository's own documentation rules (`docs/README.md`
  rr. 59–78): "The public READMEs stay short" (the notice is 8 lines); every page carries a Purpose
  line; every measurement is labelled `> **Measured on:**` directly above its table.
- Volatile data is deliberately kept out of the public page. It states the *practices* (a step that
  could not run is recorded as "not run", never as passed) and points to this registry for the
  instances, so the page does not rot as the registry advances. It carries a "Last reviewed" line
  with its date and registry entry.
- Scope limit recorded on the page itself: it documents the `v0.2.37` release line only and states
  that it is not a history of the fork. The protocol file names a historical branch, and work based
  on other upstream revisions is not recorded in this registry, so the page does not describe it.
- Patches archived (3 files; existence/size/SHA256 verified; non-overwrite rule applied; the
  `fork-branding` directory did not exist and was created):
  - per-commit\individual\23ee1641a5e45ff461f67b9c7c192e7b4feee5e2\0001-docs-add-fork-identity-page-and-fork-notice-WS-C.patch
    — 11,975 bytes — SHA256 D402A3E3EDEB73FD1DBAE9E96F859AD04F8AEEBCFDC49178D3A4EF5898C0142D
  - per-commit\series\55daaba16-23ee1641a\0001-docs-add-fork-identity-page-and-fork-notice-WS-C.patch
    — 11,975 bytes — SHA256 D402A3E3EDEB73FD1DBAE9E96F859AD04F8AEEBCFDC49178D3A4EF5898C0142D
    (byte-identical to the individual patch: same single commit, same options — expected)
  - aggregated\fork-branding-aggregated-55daaba16_23ee1641a.patch
    — 11,334 bytes — SHA256 D0724956E8BF0A773021E0CBF246CAA6DDC15CD4CC5C16BF050214466B453039
    verifications: `git apply --stat` = 3 files, 191 insertions(+), matches the commit;
    `git apply --check --reverse` from the task HEAD with a clean tree = PASS (exit 0).
- Build/test (Phase B, executed 2026-12-24 by the operator, scratch `wsC-phaseB-20261224-113134`):
  `python tools/check` — **1 passed / 1 failed / 12 not run (of 14), overall exit code 1 (observed)**.
  Gate 0 = OK; final gate = OK (working tree unchanged).
  - PASSED (1): `cmake-cpu` — 272 passed, 0 failed, 5 skipped, 355.9 s.
  - FAILED (1): `docs` — 5 sub-checks passed, 2 failed, 63.3 s: `capability table (exit 1)` and
    `bench results index (exit 1)` — the same two sub-checks recorded at A.15, with the same messages.
  - NOT RUN (12), recorded as "not run", never as "passed" (§11): cmake-metal (macOS only),
    cuda-compile (no CUDA toolkit), hip-compile (no ROCm/HIP SDK detected), py-tests, py-serve,
    py-tools, snapshot, app-gate (pytest not installed), py-optional (torch not installed),
    host-typecheck, host-test, host-build (Node.js not on PATH).
  - Directly relevant to this activity: the `links` sub-check reports **151 current pages, all local
    links resolve**. The +2 over the 149 recorded at A.15 are `CLAUDE.md` (cherry-picked as 874bac5fe
    after that run) and `docs/FORK.md`. The new page is therefore covered by the full check, not only
    by a targeted run.
  - Archived artifacts (`C:\Strata-archive\logs\build\`); SHA256 computed by the agent on the
    archived copies:
    - check-20261224-113134.log           — 3,132 bytes — SHA256 086A1C996CD861884EB99C676E947E939C04806114E8611B26C17ADEA5DFDD0E
    - check-20261224-113134.json          — 4,299 bytes — SHA256 92DA55FA4B5ECE00F848C58F791F7FE58E78D940FEB2E302CFD96645EDFF39C8
    - check-20261224-113134-docs.log      — 1,545 bytes — SHA256 6AE5B674CEC8D5B72F2F47CA10033913DF4BF3208762C94EBF06B38B4DE74950
    - check-20261224-113134-cmake-cpu.log — 93,515 bytes — SHA256 CBB64966EF0DE1AF0C9FED30C15B85916BDC54CFDBE1CE29BE1290839CB9EA97
  - This activity touches documentation only; no engine code is changed, so the 12 "not run" steps
    carry no additional risk beyond the documentation checks that did run.
- Integration (Phase C, executed 2026-12-24 under separate authorization): merge --no-ff of
  `work/v0.2.37/fork-branding` into `rel/v0.2.37`; merge commit 9c568b4705ed6ec18adc666356de805268db38f5,
  parents 55daaba1635a91388f344ab731205b509c964c3c (rel pre-merge) and
  cfb51cd8f81d94e11ee29cfe66e90b82f439cea7 (task tip); ort strategy, clean merge (no conflicts),
  2026-12-24 13:04:10 +0100; 4 files changed, 267 insertions(+), 3 deletions(-). Task branch kept
  (not deleted).
  §9 merge archival (existence/size/SHA256 verified):
  - merges\9c568b470-vs-p1.patch — 19,649 bytes — SHA256
    869DC10B5977D10298240E046D0FF76E12B5CEC4F6F11DB98D4AF4F6FF0C40EF
    (diff M^1 M: 4 files, 267 insertions(+), 3 deletions(-); `git apply --stat` on the archived copy
    matches the merge output)
  - merges\9c568b470-vs-p2.patch — **0 bytes** — SHA256
    E3B0C44298FC1C149AFBF4C8996FB92427AE41E4649B934CA495991B7852B855
  **The empty vs-p2 is a successful generation whose result is empty, not a failed generation.** Two
  independent proofs:
  - the tree of the merge commit and the tree of parent 2 have the **same SHA**,
    `5c3b3693397ff3a23889710bd3b2ebc830335c7b`, while parent 1's tree is
    `d20d6d7a02b598de5430afc858055d1a990668af`. When two trees are identical, the diff between them
    is empty by definition;
  - the archived file's SHA256 is the well-known SHA-256 constant of the empty string, which
    confirms the file holds exactly zero bytes rather than being truncated or corrupt.
  Cause: parent 1 was an ancestor of parent 2. The task branch was cut from `55daaba16` and
  `rel/v0.2.37` had not advanced since, so there were no divergent release-side changes to merge.
  The --no-ff merge commit exists as §11 prescribes; the integration itself was trivial.
  **Explicit deviation from §8.** §8 requires "existence, size > 0 and SHA256" for every produced
  file and states that a generation is not successful without these checks. The vs-p2 artifact has
  size 0. The requirement's purpose — catching a failed or corrupt generation — is met, because the
  emptiness is proven from two independent directions above; its letter is not. Recorded as a
  deviation rather than resolved silently. C2.5 r5 does not cover this case (a merge whose parent 1
  is an ancestor of parent 2); the protocol was not modified.
- Open issues: none against this activity's own files. The two failing `docs` sub-checks are
  pre-existing and unrelated to these 3 files; their evidence is recorded under `registered-host-pages`
  (A.15). They are not fixed here.

## Known working-tree exceptions

- **None.** The working tree is clean (state 1).
- The single exception that existed from 2026-12-22 to 2026-12-25 was an untracked local file not
  pertinent to the project, never committed and never modified. **It was moved out of the
  repository on 2026-12-25** to the local archive, with its SHA256 verified identical on both sides
  before the original was removed (`D086CB49CCE9E90D5DC226A93BBE9AABE67EE4C13259636CAA6822F53A57D3BC`,
  160112 bytes). Its identity is deliberately not recorded in this public registry (§18).
  `.gitignore` and `.git/info/exclude` were **not** touched: the file left the tree, it was not
  excluded from it.

## Working-tree state (GIT-WORKFLOW.md §7)

- **Current: state 1 — clean, empty output.** Reached 2026-12-25, the first time since the registry
  was opened. Every gate that previously had to account for one untracked entry now sees a clean
  tree, and a gate written to *require* that entry would fail on a healthy tree.
- Previous: state 2 — clean except the documented exception (since the A.6 safeguard commit).
- Before that: state 3 — "activity in progress to be secured" (census of 2026-12-22 recorded above;
  branch `cline/registered-host-pages-v0.2.37` @ `7c98495a3`). Reserved exclusively for that
  recovery; the census is preserved in this registry's git history (commit fb1ebd9ca).

## Backup level

- Active: level 1 — local archive `C:\Strata-archive` (volume C:; does NOT protect against
  volume failure) — and, as of 2026-12-24, **level 2 for release content**.
- Level 2 activated 2026-12-24 under separate authorization: `rel/v0.2.37` pushed to `origin` as a
  **new** branch at `27ed173423916d5bb79d14fd85bd8ca88c8a4dfb`, carrying the 19 fork commits that
  existed only on volume C:. Single explicit refspec `rel/v0.2.37:refs/heads/rel/v0.2.37`, no force.
  Verified additive by comparing the full remote head list before and after: 17 heads before, 18
  after, **all 17 previous refs unchanged at the same SHA**, the only addition being `rel/v0.2.37`.
  `main` remains at `6528c057f375996fe382d3d3905b7cb2e5b98751`; the default branch was not changed
  and no remote history was altered. A `--dry-run` preceded the push and reported `* [new branch]`.
- Level 3 (independent copy): still not active; any transfer of historical material to another volume
  or NAS requires explicit authorization (§13).
- Not published, still pending separate authorization: task branches (`cline/registered-host-pages-
  v0.2.37`, `work/v0.2.37/fork-branding`, `work/v0.2.37/git-workflow-doc`,
  `work/v0.2.37/multi-tool-pointers`, `work/v0.2.37/docs-regeneration`), and any change to `main`.
  **The annotated `v0.2.37` tag is no longer in this list**: it was created and published on
  2026-12-25 under separate authorization (A.20).
- Published 2026-12-25 (A.20), both verified additive against the full remote ref list captured
  before and after — 18 heads unchanged at the same SHAs, `main` untouched at
  `6528c057f375996fe382d3d3905b7cb2e5b98751`, no other tag published:
  the tag `v0.2.37`; 11 preservation tags (`baseline/0.2.36.1-dflash2` and ten `archive/*`);
  the refs `upstream/v0.2.36.1`, `custom/v0.2.36.1`, `upstream/v0.2.42`, `custom/v0.2.42`.
- GitHub connection: COMPLETE and verified (WS-D D.1–D.6) — remote `origin` configured toward the
  public fork, authentication verified, push capability proven by D.6.3 (single explicit refspec);
  operational security details are private documentation outside this repository.

## Porting activities (custom/v0.2.x)

Added 2026-12-30 (A.22): the fork-wide state of the porting line, so that any agent or contributor
can read where the fork's changes stand without reconstructing it. Pattern since v0.2.38: each
porting branch is cut from the matching **upstream tag** (fetched from the upstream remote
`Niko1221/Strata`; the fork did not historically carry those tags) and carries the fork's Windows
GPU-PV fixes on top — registered host pages, DFlash2 guarded host buffers, clearing of the stale
HIP last error — plus family-specific additions. Branch naming: `custom/v<release>`; the refs
`upstream/v<release>` point at the upstream tag. "Not run" is recorded as "not run", never as
"passed" (§11). Build artifacts and logs live outside this repository (§18); this table records
the state, not the machine.

| Branch | Upstream base | HEAD | Fork content | Build | Runtime test | Known issues |
|---|---|---|---|---|---|---|
| `custom/v0.2.36.1` | `v0.2.36.1` (`5e99cab09…`) | `093044231…` | port `164320279…` + dflash2 guarded-host-buffers fix | engine 0.1.89 — built | **PASSED** (browser tests; daily driver since 2026-12-26) | — |
| `custom/v0.2.42` | `v0.2.42` (`64056e7d7…`) | `0eafee7af…` | GPU-PV fix series incl. stale-HIP-last-error clearing | engine 0.1.94 — built | **PASSED** (browser tests 2026-12-27) | `STRATA_RDNA2_PERF=0` measured ≈ ×1.85 decode on this hardware class |
| `custom/v0.2.44` | `v0.2.44` (`464a7bde8…`) | `8816d161a…` | GPU-PV fix port | engine 0.1.96 — built | **PASSED** (browser tests 2026-12-27) | — |
| `custom/v0.2.44-nemochonk-gpup` | as above | `551e25551…` | + NemoChonk KV-host step 1 (`NCX_KV_HOST=1`, K/V in mapped host RAM) | NemoChonk ncx — built | **PASSED** at 1M context (q8_0 KV) | decode variability ~24–26 vs ~14 tok/s, undiagnosed; the 0.2.42→0.2.45 crashes are NOW EVIDENCED as #267 verify-timeout (A.25: 0.2.42 rdna2off ×3, 0.2.44 rdna2off ×1 — the 29/12 "everything crashed" of the handoff §5 — 0.2.45 both variants ×1) |
| `custom/v0.2.45` | `v0.2.45` (`233fe3b3d…`) | `a369f4369…` | GPU-PV port + nemochonk registered-pages fallback (wip) | engine 0.1.97 — built (upstream VGPR-spill gate disabled: 89 violations on `native_mmvq_il_pf_kernel`, attribution undetermined) | **RUN 29–30/12, both variants** (operator; A.25 — the earlier "NOT RUN" was wrong) | spill-gate violations; **#267 verify-timeout crash on BOTH variants** (base: layer 36, 29/12 21:57 after a healthy 94.5 tok/s request; rdna2off: layer 29, 30/12 05:30, restarted) — evidence in A.25 |
| `custom/v0.2.46` | `v0.2.46` (`d339af10f…`) | `aa80dc52c…` | GPU-PV port + nemochonk registered-pages fallback (wip) + **NemoChonk KV-host step 1** (Claude's port of `551e25551…`, commit `aa80dc52c…`) | engine 0.1.98 — built (Qwen4 dist + zip; NemoChonk ncx rebuilt clean after the KV-host apply, 2/2 targets) | Qwen4 **PASSED** (operator browser test 2026-12-30, both variants; NemoChonk not yet tested) | decode slower than earlier versions per operator report — log samples (NOT a controlled comparison, A.25): rdna2off 23.4–28.3 tok/s at 539k–551k-token context (KV streaming 1.68e9 block reads, 382 GB from RAM), base ~62–64 tok/s at ~25k; **ROOT-CAUSED 30/12 (A.26): `STRATA_PCIE_SIDE` default-on (upstream `297af6e25`, PR #12051; off in 0.2.45; our tree `gfx103_extra.hpp:77` + both startup logs list 26 switches incl. PCIE_SIDE vs 25 on 0.2.45) — with `"STRATA_PCIE_SIDE": "0"` in the config env the operator reports the rdna2off variant "very fast again" (field-confirmed twice + LOG EVIDENCE, A.27: new startup lists 25 switches WITHOUT PCIE_SIDE; decode 84.8–122.0 tok/s at 83k–128k context, KV 97.8% VRAM hit — 0.2.45-class; both Qwen4 configs now carry the line, base variant not yet re-run; clean post-reboot baseline pending; VMware was open, no-reboot variability caveat)**; **no #267 in the 30/12 logs** (both variants; rdna2off shows 2 startups, reason not in the log); NemoChonk KV-host 1M on/off runtime comparison **PENDING** (protocol: same prompt, `NCX_KV_RESIDENT=4096`, with and without `NCX_KV_HOST=1`; log diagnostic `[ncx] KV host:`) |
| `custom/v0.2.47` | `v0.2.47` (`03bfd7fa6…`) | `15801bd2c…` | Claude's port (3-commit series): GPU-PV fixes (registered host pages, DFlash2 guarded buffers, stale-HIP-last-error clearing) + nemochonk registered-pages fallback + **NemoChonk KV-host step 1 — in the series this time** + **Muse-Glimmer registered-pages fallback (#10086)** | engine 0.1.99 — built (Qwen4 dist + zip; NemoChonk ncx; **strata-glimmer — first build of the new family; the CMake default arch list lacks gfx1030, passed explicitly**) | not run (built 2026-12-31; runtime tests pending) — **EXCEPT the Glimmer 1M run of 2026-12-31 07:50**, which died `FAIL cudaMalloc(&p, bytes) (line 486): out of memory` (operator log, pasted to Claude; CORRECTED 2027-01-01 by timestamp evidence: that run PREDATES the KV-host rebuild of the same day — the patched exe's LastWriteTime is 2026-12-31 16:21:19 — so it ran WITHOUT the KV-host patch; the OOM is not a verdict on the patch, and the 0.2.48 1M run is the first definitive test) | spill-gate baseline REGENERATED upstream (native_mmvq entries 574→583; `check_hip_spills.py` unchanged) — gate-on unverified, `STRATA_HIP_SPILL_GATE=0` kept as in 0.2.45/0.2.46; `STRATA_PCIE_SIDE` still default-on → both Qwen4 0.2.47 configs carry `STRATA_PCIE_SIDE: "0"` (the A.26/A.27 field fix); Glimmer on RDNA2+GPU-P is a first-ever run |
| `custom/v0.2.48` | `v0.2.48` (`0ad1f3d24…`) | `0e3973962…` | Claude's port (4-commit series): GPU-PV fixes + nemochonk fallback + **NemoChonk KV-host ADAPTED for the 0.2.48 dynamic VRAM K/V** (excluded when `NCX_KV_HOST=1`) + chat save/restore adapted to the new slot structure/staging copies + Glimmer registered-pages; **Glimmer KV-host patch re-applied on top** (`--keep-cr`; not in the fork, so not in the series — same `D9403439…` contribution as 2026-12-31, Claude re-verified it applies on the mbox unchanged and it is still needed: 0.2.48 does not modify the Glimmer engine) | engine 0.1.100 — built (Qwen4 dist + zip; NemoChonk ncx — exe 22,115,328 B, +6.5 MB vs 0.2.47, cause NOT investigated, reported to Claude; strata-glimmer — exe 11,544,576 B, the same size as 0.2.47+KV-host; gfx1030 explicit) | not run (built 2027-01-01; runtime tests pending) | spill-gate baseline moved upstream AGAIN (+222 lines v0.2.47→v0.2.48; `check_hip_spills.py`/`package_windows.py` unchanged) — gate kept off, gate-on unverified; `STRATA_PCIE_SIDE` now Linux-only by default for q4_lite (source-verified in-tree: gated `if (!windows)`, #12248; q4_lite default adds `STRATA_MMVQ_WIDE_EXACT=1`) → the `"0"` lines are redundant on Windows, kept per the operator's same-options choice; NemoChonk KV-host without `--parallel` > 1; Glimmer 1M = first definitive test of the KV-host patch (the 0.2.47 1M run died with the cudaMalloc OOM, A.28-era row above) |

Publication state (2026-12-30, verified by `ls-remote`): **pushed** — `custom/v0.2.36.1`,
`custom/v0.2.42`, `custom/v0.2.44`, `custom/v0.2.44-nemochonk-gpup` (fast-forward
`b9cfcc5cc…` → `551e25551…`), `upstream/v0.2.36.1`, `upstream/v0.2.37`, `upstream/v0.2.42`,
`upstream/v0.2.44`; the five historical branches `cline/registered-host-pages-v0.2.37` and
`work/v0.2.37/{docs-regeneration, fork-branding, git-workflow-doc, multi-tool-pointers}`;
the tag `v0.2.36.1`. **Pushed 2026-12-30** after the token's `workflow` scope was granted
(the earlier rejections were that missing scope — upstream changed
`.github/workflows/backends.yml` between v0.2.37 and v0.2.45): `custom/v0.2.45` (`a369f4369…`),
`custom/v0.2.46` (`6c33be54f…`), `upstream/v0.2.45` (`233fe3b3d…`), `upstream/v0.2.46`
(`d339af10f…`) — all four verified by `ls-remote` after the push. `custom/v0.2.46` was then
fast-forwarded to `aa80dc52c…` (the NemoChonk KV-host port) and pushed again the same session,
`ls-remote` verified.
Standing rule (operator, 2026-12-30): a porting branch is pushed **in the session that produces
it**; a push failure is a blocking open item, reported the same session.

Pushed 2026-12-31 under the standing rule: `custom/v0.2.47` (`15801bd2c…`) and
`upstream/v0.2.47` (`03bfd7fa6…`, the upstream tag commit), both single explicit refspecs,
no force, ls-remote verified; `main` untouched by the porting pushes.

Pushed 2027-01-01 under the standing rule: `custom/v0.2.48` (`0e3973962…`) and
`upstream/v0.2.48` (`0ad1f3d24…`, the upstream tag commit), both single explicit refspecs,
no force, ls-remote verified; `main` untouched by the porting pushes.

Fork reorganization (A.22): the merge `7fe1fc228…` ("Merge rel/v0.2.37 in main", parents
`6528c057f…` + `e797e69fb…`, ort strategy, zero conflicts — no file changed on both sides since
merge-base `1503ce9f3…`) made `main` the fork-wide trunk: `GIT-WORKFLOW.md`, this registry and
the fork-local `AGENTS.md` section are now on the default branch together with the full v0.2.37
release line; the seven main-only GPU-PV/porting docs commits are retained. `rel/v0.2.37` is
unchanged and stays the v0.2.37 release trunk; future integration branches follow GIT-WORKFLOW §3.

## Workstreams (sequence: WS-A → WS-D → WS-B → WS-C)

- WS-A (safeguard 13 files): COMPLETE and integrated (Phase C 2026-12-23, merge ddae6d969349e298d3f9ff91928f9b1fc0733e9a into `rel/v0.2.37`).
  Phase B executed twice (2026-12-22 on the activity tree, 2026-12-23 on the pre-merge rel tree), both with
  partial coverage — results recorded above. Desktop patch kept untouched. Task branch kept (not deleted).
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
- Multi-tool entry pointers (GIT-WORKFLOW.md §16): **selectively integrated** 2026-12-24 —
  CLAUDE.md cherry-picked onto `rel/v0.2.37` as 874bac5fe; the AGENTS.md fork-local block was
  deliberately not integrated (its function is already covered by commit 655257db2). Task branch kept,
  archived patches untouched — see activity section above.
- WS-C (fork public branding): **COMPLETE and integrated** (Phase C 2026-12-24, merge 9c568b470 into
  `rel/v0.2.37`). Phase B executed with the full check before integration; task branch kept (not
  deleted) — see the activity section above.

## Revision history

- 2027-01-01: controlled update A.30 — **community benchmark published as upstream PR #13073 (docs only).**
  Submission of the community benchmark report (RX 6900 XT GPU-P guest, `Qwen4-35B-A3B` UD-Q4_K_XL)
  following `docs/COMMUNITY_BENCHMARKS.md`. Branch `benchmark/community-rx-6900-xt-gpu-p` cut from
  **upstream** `main` (`0ad1f3d24…`, = tag `v0.2.48`; fetched from the upstream URL, no remote-config
  change) in the isolated worktree `C:\Dev\Strata\pr-bench` — the operational clone's tree untouched;
  the branch does not follow the §3 `work/<release>/...` pattern because it targets upstream `main`,
  not `rel/*`. HEAD `b3397fccf…`, 5 files, docs-only: the new report folder
  `docs/bench-results/2027-01-01-community-rx-6900-xt-gpu-p-qwen4-35b-a3b-ud-q4-k-xl/` (README +
  `results-run1.json` + `results-run2.json` — two same-day suite runs agreeing within ~2.5%; both
  published, no cherry-picking), the entry in `docs/COMMUNITY_BENCHMARKS.md`, and the regenerated
  `docs/bench-results/README.md` index. Checks run on the branch: `python tools/bench_results_index.py
  --check` → ok; `python tools/check_links.py` → 149 pages, all local links resolve. Full
  `python tools/check` **not run** (docs-only PR; several steps need tooling absent on this machine) —
  recorded as "not run", never as "passed" (§11). Pushed to `origin` as a new branch with a single
  explicit refspec `HEAD:refs/heads/benchmark/community-rx-6900-xt-gpu-p`, no force; ls-remote verified
  (`b3397fccf…`); fork `main` untouched (`5292c2c82…`). Upstream PR:
  https://github.com/Niko1221/Strata/pull/13073 — title `[Benchmark] …`, template filled verbatim;
  upstream CI "Docs" check succeeded (8 s). Status: **open, awaiting maintainer review**. Worktree and
  branch kept until merge; their removal is a separately authorized operation. The report references
  upstream #12036 (GPU-P guest support) and #12878 (RDNA2 prefill regression on engine 0.1.99, noted
  there as unverified on this setup).
- 2027-01-01: controlled update A.29 — **the 0.2.48 port is applied, built and pushed.** Claude
  delivered `strata-gpup-v0.2.48.mbox` (`E8272FDB…`, SHA256 matching his declaration, 4 commits —
  the GPU-PV fix series, the nemochonk registered-pages fallback, the NemoChonk KV-host step 1
  **adapted** (0.2.48's new HIP dynamic VRAM K/V is excluded when `NCX_KV_HOST=1` is active; chat
  save/restore adapted to the new slot structure and staging copies) and the Glimmer registered-pages
  fallback). The Glimmer KV-host patch (`strata-glimmer-kvhost-v0.2.47.patch`, `D9403439…` — the
  same contribution as 2026-12-31, re-delivered; Claude re-verified it applies on the 0.2.48 mbox
  unchanged and it is still needed: 0.2.48 does not modify the Glimmer engine) was applied with
  `git am --keep-cr` as required. Applied on the fetched tag `v0.2.48` (`0ad1f3d24…`) in the fresh
  porting clone; **Claude declared no tree SHA for this port** — the observed trees are recorded in
  the operational memory (D92); HEAD `0e3973962…` on `custom/v0.2.48`, tree clean. Pushed per the
  standing rule with `upstream/v0.2.48` (`0ad1f3d24…`), ls-remote verified; `main` untouched by the
  porting pushes. Builds (2027-01-01): Qwen4 dist complete (engine **0.1.100**, archs [gfx1030],
  zip 143,428,290 B, strata.exe 68,907,008 B); NemoChonk ncx built (exe 22,115,328 B — +6.5 MB vs
  0.2.47, cause NOT investigated, reported to Claude); strata-glimmer built (exe 11,544,576 B, the
  same size as 0.2.47+KV-host — consistent with "0.2.48 does not modify the Glimmer engine"). Gate:
  `tools/hip_spill_baseline.json` moved upstream again (+222 lines v0.2.47→v0.2.48; the other two
  gate files unchanged); gate-on on this tree NOT VERIFIED — `STRATA_HIP_SPILL_GATE=0` kept, as in
  0.2.45/0.2.46/0.2.47. `STRATA_PCIE_SIDE`: Claude's note verified at source level — under
  `STRATA_Q4_LITE` the switch is gated to Linux (`if (!windows)`, #12248: −19…−26% Windows WDDM
  RDNA2 decode) and q4_lite builds default `STRATA_MMVQ_WIDE_EXACT=1` instead; the `"0"` lines stay
  in both Qwen4 0.2.48 configs (redundant on Windows, harmless). Launch configs and bats for all
  three families mirror 0.2.47 (machine-local per §18): Qwen4 base+rdna2off (18093), NemoChonk base
  131072 + 1M KV-host (18094; KV-host requires `--parallel` 1 — the configs pass no `--parallel`),
  Glimmer 131072 + 1M (18095; the 1M run is the first definitive test of the Glimmer KV-host patch
  after the 0.2.47 1M `cudaMalloc` OOM recorded in the row above). Runtime tests pending (operator).
- 2026-12-31: controlled update A.28 — **the 0.2.47 port is applied, built and pushed; a new
  model family (Muse-Glimmer 1.5 30B) joins the line.** Claude delivered two contributions
  (both archived per §15 with matching SHA256 on both sides): `strata-gpup-v0.2.47.mbox`
  (`474493DC…`, 3 commits — the GPU-PV fix series, the nemochonk registered-pages fallback and
  the NemoChonk KV-host step 1, **which is in the series this time**, unlike 0.2.46) and
  `strata-glimmer-gpup-v0.2.47.patch` (`D771EDE4…`, 1 commit — registered-pages fallback in
  the Glimmer compat header, #10086). Applied with `git am` on the fetched tag `v0.2.47`
  (`03bfd7fa6…`) in the fresh porting clone; **both declared trees reproduced exactly**
  (`c230ba45…` after the series, `e2e8a4ee…` after the Glimmer patch); HEAD `15801bd2c…` on
  `custom/v0.2.47`. Pushed per the standing rule with `upstream/v0.2.47`, ls-remote verified.
  Builds (2026-12-31): Qwen4 dist complete (engine **0.1.99**, archs [gfx1030], zip
  143,268,373 B, strata.exe 68,488,192 B); NemoChonk ncx built; **strata-glimmer built for
  gfx1030** (the family's CMake default arch list `gfx1031;gfx1100;gfx1151;gfx1201` lacks
  gfx1030 — passed explicitly). Model files (Unsloth UD-Q4_K_XL + ISTA dflash-Q4_K +
  mmproj-Q8_0) downloaded at pinned HF revisions, SHA256-verified; Glimmer tokenizer exported
  from the engine (vocab 202048). NEW gate fact: upstream regenerated
  `tools/hip_spill_baseline.json` between v0.2.46 and v0.2.47 (native_mmvq_il_pf_kernel
  entries 574→583) and touched `package_windows.py`; `check_hip_spills.py` unchanged; whether
  the gate passes on this tree is NOT VERIFIED — `STRATA_HIP_SPILL_GATE=0` kept for the local
  build, as in 0.2.45/0.2.46; report to Claude. Runtime tests pending (Qwen4 both variants,
  NemoChonk, Glimmer — first run on RDNA2+GPU-P). Claude's field notes carried into the
  launch configs/comments: PCIE_SIDE still default-on (the 0.2.46 fix applies) and a new
  upstream pinning change to watch in the logs ("WDDM shared segment caps the CUDA-pinned
  prefix").

- 2026-12-30: controlled update A.27 — **the 0.2.46 slowdown fix is field-confirmed twice, with log
  evidence** (extends A.26; private details D83–D85, local archive §18). (1) Log verification of
  the fixed rdna2off run (`strata-0.2.46-rdna2off.log`, last write 2026-12-30 22:04): the new
  startup declares **25 exact speed switches on by default, WITHOUT PCIE_SIDE** (the two earlier
  startups the same day listed 26 incl. it) — the config line took effect, exactly the diagnostic
  recorded at A.26. (2) Decode samples of the fixed session: **84.8–122.0 tok/s at 83k–128k-token
  context** (KV streaming 97.8% VRAM hit, expert PCIe reads 1.2%) — 0.2.45-class (reference
  83–123.5 at 431–440k); the slow phase measured 23.4–28.3 at 539–551k. (3) `STRATA_PCIE_SIDE: "0"`
  is now in the env of **both** Qwen4 0.2.46 configs (operator directive: "tutte le QWen4 hanno
  PCIE_SIDE=0"); the BASE variant has NOT been re-run since (its log stops before the edit) — its
  fix is in place but field-untested. (4) NemoChonk: two PCIE_SIDE=0 test configs + launchers
  prepared (copies; originals untouched; separate logs; port 18094) for the operator's pending
  benefit test — NemoChonk has never run on 0.2.46, and the side-path gate (verify.cpp:5411) is
  unverified for this family, so the test is informative either way. Caveats standing: the fixed
  session ran at ≤128k context vs the slow samples' 539–597k (same-context check open); tests ran
  with VMware open and without a reboot (operator variability note); a clean post-reboot baseline
  remains the step that pins the number. No branch changed this session: `custom/v0.2.46` stays at
  `aa80dc52c…` (already published); all artefacts of this update are machine-local (§18) or in this
  registry.

- 2026-12-30: controlled update A.26 — **the 0.2.46 decode slowdown is root-caused in the field:
  `STRATA_PCIE_SIDE` default-on.** Claude's candidate (third reply, 30/12): 0.2.46 turns
  `STRATA_PCIE_SIDE=1` on by default on RDNA2 (upstream `297af6e25`, PR #12051; 0.2.45 had it
  off; upstream's +5–6% was measured on a Linux V620, not on Windows with GPU-P; the
  `STRATA_RDNA2_PERF` preset does not cover it). Verified in the fork's own artefacts before the
  test: both 0.2.46 startup logs list 26 exact speed switches incl. PCIE_SIDE (0.2.42/0.2.45 list
  25 without it) and the default table in the fork's tree carries `{"STRATA_PCIE_SIDE", "1"}`
  (`gfx103_extra.hpp:77`). Test applied on explicit operator instruction: `"STRATA_PCIE_SIDE": "0"`
  added to the main env of the rdna2off config (machine-local per §18; the one-line revert is
  recorded in the operational memory). **Result (operator, field): the rdna2off variant is "very
  fast again".** Caveats recorded as stated: slight variability from experiments on the same
  machine without a reboot; VMware was open during the test (consistent with the earlier
  observation that VMware open does not seem to influence performance). Status: **provisional
  field confirmation** — a clean re-measurement (comparable runs, ideally one after a reboot)
  should pin the number before this is treated as final. Also inspected the same session, directly
  in the fork's clone: the other 0.2.46 Windows-RDNA2 change, whole-arena pinning (`534f6867d`,
  #12248/#12285, 2026-12-29, ancestor of `v0.2.46`, one file `engine/src/program/generate.cpp`
  +30/−1), is **already active in the current build** — automatic logic (ByNeed pinned
  registration only when the full expert arena exceeds min(45% physical RAM, 28 GiB), else one
  whole-arena `hipHostRegister`), not a switch; it fixes a Windows RDNA2/3 prefill (−16%…−45%) and
  PCIe-spill decode regression from the 256-range ByNeed cap. Nothing to enable or test for it;
  whether further gains exist beyond it is a measurement question, deferred until the clean
  baseline exists. The Porting activities row updated accordingly.

- 2026-12-30: controlled update A.25 — **correction: 0.2.45 WAS run, and the #267 crash
  timeline is now evidenced.** Found after the operator pointed out that 0.2.45 logs exist; the
  A.22/A.23 "NOT RUN" row and the agent's same-day statement "the 0.2.45 log does not exist"
  were BOTH false (an M15-class failure: asserted from the registry instead of checking the
  filesystem). Per the no-overwrite rule the earlier entries stand and this one supersedes them.
  Facts from the operational logs (local archive, outside this repository, §18): (1)
  `custom/v0.2.45` was run by the operator on BOTH variants: base
  (`strata-0.2.45-newbuild.log`, copy `-crash-2156.log`, 29/12 21:57) — server up (engine
  0.1.97), a healthy request at 94.5 tok/s (940 generated, expert cache 96.7%, KV 99.93% VRAM),
  then `native ERR verify: timed out at layer 36 ... (#267)`; rdna2off
  (`strata-0.2.45-rdna2off.log`, 178,197 B, three startups) — the same error at layer 29
  (30/12 05:30), server restarted, last write 08:12. (2) The same #267 verify-timeout appears
  on: 0.2.42 rdna2off ×3 (layers 0/12/16, 27/12 00:24/14:39/16:14) and 0.2.44 rdna2off ×1
  (layer 14, 29/12 19:00 — the unexplained "everything crashed" of the 2026-12-29 handoff §5 is
  thereby identified). (3) 0.2.36.1 (both logs) and 0.2.46 (both logs, 30/12): ZERO #267
  occurrences so far. (4) Decode samples — NOT a controlled comparison (different contexts and
  variants): 0.2.45 rdna2off 91.5–123.5 tok/s on short-context generations (incl. 19,967 and
  30,103 generated tokens); 0.2.46 base ~62–64 tok/s at ~25k context; 0.2.46 rdna2off
  23.4–28.3 tok/s at 539k–551k-token context. The operator's "slower" report is consistent
  with the huge-context samples, but the same-request comparison Claude asked for is still
  missing. (5) The engine message references upstream issue **#267**; the evidence lines above
  are what Claude asked for regarding the 0.2.42→0.2.45 crashes. Rows updated accordingly.

- 2026-12-30: controlled update A.24 — NemoChonk KV-host on `custom/v0.2.46`. Claude delivered
  the KV-host step-1 port of `551e25551…` to v0.2.46 as two files (both archived per §15 with
  matching SHA256 on both sides: full series `strata-gpup-v0.2.46-kvhost.mbox` `7B21FCA9…`,
  single patch `strata-ncx-kvhost-only-v0.2.46.patch` `57CBDC8A…`). The single patch was applied
  on `custom/v0.2.46` with `git am` (exit 0; pre-check `git apply --check` exit 0, pre-image blob
  `2d571980b3a0…` identical to the tree) → commit
  `aa80dc52c0bbeb854dd35f0b838c0f898fb18057`. Claude's declared adaptations: `NCX_KV_HOST=1`
  disables the 0.2.46 native `--kv-resident` (without it, behaviour matches the earlier series);
  his path covers non-planar, non-elastic KV only; log diagnostic `[ncx] KV host:`. His
  "not compiled, not run" caveat — **compiled**: the incremental ncx rebuild completed clean
  (2/2 targets, `BUILD-NCX-DONE`, exe 14,517,760 B); **not run yet**. Branch pushed
  (fast-forward `6c33be54f..aa80dc52c`, `ls-remote` verified) in the same session, per the
  standing rule. Two 1M test configs + launchers made (KV-host variant: `NCX_KV_HOST=1` +
  `NCX_KV_TYPE=q8_0` + `NCX_KV_RESIDENT=4096`; native variant: `NCX_KV_RESIDENT=4096` only —
  Claude's hypothesis: if the native KV-resident works well, the patch can be dropped). Runtime
  on/off comparison **pending** (operator; VRAM/port release). Claude also asked for two logs
  0.2.45 vs 0.2.46 (same request, same configuration) for the decode-slowdown diagnosis; the
  0.2.45 log does not exist yet (that server has never been run).

- 2026-12-30: controlled update A.23 — publication and runtime state. (1) The four refs pending
  since A.22 (`custom/v0.2.45`, `custom/v0.2.46`, `upstream/v0.2.45`, `upstream/v0.2.46`) were
  pushed under single explicit refspecs, no force, after the operator granted the token's
  `workflow` scope; all four verified by `ls-remote` at the expected SHAs (`a369f4369…`,
  `6c33be54f…`, `233fe3b3d…`, `d339af10f…`). The `workflow`-scope rejection recorded at A.22 is
  hereby closed — the fork is complete: `main` (trunk) + `upstream/v0.2.36.1…v0.2.46` +
  `custom/v0.2.36.1…v0.2.46` + `rel/v0.2.37`. (2) `custom/v0.2.46` runtime test: **PASSED** —
  the operator tested both Qwen4 variants (base and rdna2off) from the browser on 2026-12-30
  and reports they work, though slower than earlier versions; no tok/s numbers were captured,
  so the slowdown is recorded as an operator report, not a measurement (directionally
  consistent with the per-version decline recorded for earlier releases, but not a controlled
  measurement). NemoChonk 0.2.46 is built but NOT runtime-tested yet. (3) The Porting
  activities table, the publication state and the header updated accordingly.

- 2026-12-30: controlled update A.22 — **fork reorganization** (operator directive 2026-12-30:
  the fork must show the official upstream releases next to the fork's `custom` branches, and
  general rules must not live on a release-specific branch). (1) Merge
  `7fe1fc228e9dca7afb1cb30ca8e3b162f8ef1579` "Merge rel/v0.2.37 in main" (parents
  `6528c057f375996fe382d3d3905b7cb2e5b98751` and `e797e69fbc79a8ed218c136be06178175ca81cca`;
  ort strategy; **zero conflicts** — verified before the merge: no file changed on both sides
  since merge-base `1503ce9f3…`) made `main` the fork-wide trunk: `GIT-WORKFLOW.md`, this
  registry and the fork-local `AGENTS.md` section are now on the default branch together with
  the full v0.2.37 release line; the seven main-only GPU-PV/porting docs commits are retained.
  `main` pushed (single explicit refspec, no force) and verified by `ls-remote`. `rel/v0.2.37`
  unchanged. **The A.14 publication list ("task branches and any change to `main` not
  published") is thereby superseded**, as is the D.5-era two-entry fetch refspec note: the
  operational clone now fetches all heads. (2) New section **Porting activities (custom/v0.2.x)**
  above records every porting branch with base, HEAD, build and runtime state and known issues.
  (3) Publication: `custom/v0.2.44-nemochonk-gpup` fast-forwarded to `551e25551…` (the NemoChonk
  KV-host patch, previously local-only); five historical branches and the tag `v0.2.36.1`
  published. Four refs remain **pending push** (`custom/v0.2.45`, `custom/v0.2.46`,
  `upstream/v0.2.45`, `upstream/v0.2.46`): GitHub rejects them without the token's `workflow`
  scope because upstream changed `.github/workflows/backends.yml` between v0.2.37 and v0.2.45.
  Standing rule adopted the same day (operator): porting branches are pushed in the session that
  produces them; a push failure is a blocking open item. The operational side of this
  reorganization (decisions, lessons, private state) lives outside this repository, per §18/§20.

- 2026-12-25: controlled update A.21 — the working-tree exception was moved out of the repository,
  and the tree reached **state 1** for the first time. The untracked local file (identity withheld
  per §18, 160112 bytes) was copied to the local archive, its SHA256 verified identical on both
  sides — `D086CB49CCE9E90D5DC226A93BBE9AABE67EE4C13259636CAA6822F53A57D3BC` — and only then was
  the original removed. **Nothing was excluded instead of moved:** `.gitignore` and
  `.git/info/exclude` were not touched, so no local-only rule now hides anything.
  Two consequences recorded because they change how gates must be written: *"Known working-tree
  exceptions" is now empty*, and a gate that requires that entry to be present **would fail on a
  healthy tree**. This closes deferred activity C; its dependency on activity B (recovering the
  toolchain install procedure) is satisfied independently — that procedure is now documented and
  was exercised successfully, so the file is no longer the only source for it.

- 2026-12-25: controlled update A.20 — tag and branch state recorded; two stale statements corrected.
  **Tag `v0.2.37`**: created as an annotated tag on `7c98495a367b22cd968bb46f0a474058dbaf377b`,
  object `04cb013f85b7b16e9db20a77bb210a927323b87d`, and published to `origin` under a single
  explicit refspec, no force. It identifies the **upstream** release commit, not the tip of
  `rel/v0.2.37`; the Releases table now says so.
  **Branch reduction 18 → 10**, executed tag-first: 11 annotated preservation tags were pushed
  atomically and verified on the remote **before** any deletion, then 10 branches were deleted in
  one atomic push. Every deleted commit remains reachable through its tag. Four branches survive
  **only** through their tag: `ci/intel-0178` (31 unique commits), `rel-02261e` (16),
  `reference/0.1.84-windows-x64-hip-registered-pages` (1), `work/v0.2.37/connectivity-check` (1).
  **Two deviations from this document were granted beforehand, not after:** `gpu-pv/v0.2.37` is
  named in GIT-WORKFLOW.md §3 among historical branches not to be rewritten, and
  `work/v0.2.37/connectivity-check` was registered "retained" at A.14. Both were removed on
  explicit operator authorization; the waiver is written into the message of
  `archive/gpu-pv/v0.2.37` so it stays readable from the repository.
  **A.14 is thereby superseded** on that one point: `connectivity-check` is no longer retained.
  **BASE→CUSTOM refs**, the portable definition of the fork's changes:
  `upstream/v0.2.36.1` = `5e99cab09deed62e2628d2b5a710dfe99cee9ab8` (upstream tag, fetched from
  `Niko1221/Strata`) and `custom/v0.2.36.1` = `093044231caeb537802beb4fc8b913ede8192dd5`. The
  working baseline is that tag plus port commit `164320279` plus the `dflash2.cpp` guarded-host-
  buffers fix; all three verified as ancestors of `test/dflash2-guarded-host-buffers-0.2.36.1`.
  `git diff upstream/v0.2.36.1 custom/v0.2.36.1` is the aggregate patch in the §8 sense.
  **Porting started for v0.2.42**: `upstream/v0.2.42` and `custom/v0.2.42` both created at
  `64056e7d70b1a39ab2a69bb5bb33896e881a7bfd`, the tag dereferenced from upstream and verified
  before cloning. No commit on top yet.
  **Not recorded here, deliberately:** a second TheRock venv and a verified build live outside
  this repository, in private documentation, per §18 and §20.

- 2026-12-24: controlled update A.19 — backup level 2 activated for release content: `rel/v0.2.37`
  pushed to `origin` as a new branch at 27ed173423916d5bb79d14fd85bd8ca88c8a4dfb (19 fork commits
  that existed only locally), single explicit refspec, no force, preceded by `--dry-run`. Verified
  additive against the full remote head list captured before and after: 17 → 18 heads, all 17
  previous refs unchanged, `main` untouched at 6528c057f…, default branch unchanged. Task branches,
  the `v0.2.37` tag and any change to `main` remain unpublished pending separate authorization.
- 2026-12-24: controlled update A.18 — WS-C Phase C integration recorded: merge
  9c568b4705ed6ec18adc666356de805268db38f5 into `rel/v0.2.37` (parents 55daaba16… and cfb51cd8f…),
  ort strategy, no conflicts, 4 files / 267(+) / 3(−). §9 merge diffs archived with SHA256. The
  vs-p2 diff is **0 bytes and legitimately empty**: parent 1 was an ancestor of parent 2, so the
  merge tree equals parent 2's tree (`5c3b3693397ff3a23889710bd3b2ebc830335c7b` for both) and the
  archived file's SHA256 is the empty-string constant. Recorded as an explicit deviation from §8's
  literal "size > 0" requirement — a successful generation with an empty result, not a failed one.
  C2.5 r5 was not modified.
- 2026-12-24: controlled update A.17 — WS-C fork-branding recorded: branch `work/v0.2.37/fork-branding`,
  BASE 55daaba16…, HEAD 23ee1641a…, 3 files (README.md +9, docs/FORK.md new 181 lines, docs/README.md +1),
  191 insertions / 0 deletions. Three patches archived with SHA256 and §8 verifications. Phase B executed
  in full by the operator (2026-12-24): 1 passed / 1 failed / 12 not run of 14, exit code 1 observed,
  Gate 0 and final gate OK; the `links` sub-check reports 151 current pages with all links resolving,
  which covers the new page inside the full check. The two failing docs sub-checks are the same
  pre-existing ones recorded at A.15 and are not fixed here. Integration Phase C awaits separate
  authorization.
- 2026-12-24: controlled update A.16 — multi-tool-pointers SELECTIVELY integrated: CLAUDE.md
  cherry-picked with -x onto `rel/v0.2.37` as 874bac5fe02784b1bc1561c01a85d2e096d9cb9d (parent
  655257db2…, content `15  0  CLAUDE.md`, no conflicts, author date preserved). The AGENTS.md commit
  ba4473bfc was deliberately NOT integrated: commit 655257db2 (2026-12-24, direct on `rel/v0.2.37`
  under §16/§17 tier T2) already added a fork-local protocol and operational memory section to
  AGENTS.md, so integrating both would duplicate the pointer function. Task-branch SHA unchanged
  before and after; all five archived patch SHA256 values remain valid.
- 2026-12-23: controlled update A.15 — WS-A Phase C integration recorded: merge ddae6d969349e298d3f9ff91928f9b1fc0733e9a
  into `rel/v0.2.37` (parents 66986d23d… and 4ce97d91d…); §9 merge diffs archived with SHA256. Phase B re-executed on
  the pre-merge rel tree (2026-12-23 21:31): 1 passed / 1 failed / 12 not run of 14, exit code 1 observed, Gate 0 and
  final gate OK; 4 artifacts archived with SHA256 reported by the operator (formally validated, not recomputed by the
  agent). The two docs sub-check failures registered with their original 2026-12-23 messages, their independence from
  this activity established, the capability-table root cause determined (no filesystem scan) and the bench-results
  root cause left as NOT DETERMINED (local ignored content not excluded). Backend build gaps (hip-compile,
  cuda-compile, cmake-metal) declared as "not run".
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