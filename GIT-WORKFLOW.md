# GIT-WORKFLOW.md — Strata Fork: Operational Git Protocol

Version: 1.0 — Date: 2026-12-22 — Protocol family: C2.5 r5.
Classification: PUBLIC (this file is versioned inside the repository). Machine/account-specific or
credential details never belong here: they live only in private documentation outside the repository (§18).
Companion document: `docs/dev/INDEX.md` (official registry, versioned in the repository) and its external
copy in the local archive, identity verified by SHA256 (§14).

> **MANDATORY READING AT THE START OF EVERY DEVELOPMENT SESSION** (any tool, any model): follow §2.
> If this document or the registry is unavailable: do not assume procedures from memory; recover the
> documentation or stop before any Git operation.

## 1. Purpose and scope

This manual defines how work on the Strata fork repository (`denosys/Strata`; operational clone
`C:\Strata-Cline`) is organized, saved, verified, archived, integrated and recovered. It applies to all
contributors: AI agents (through any tool) and human developers.

Separation of concerns: **this file contains permanent rules, conventions, procedures and authorizations.**
The current project state (branches, SHAs, activities, patches, builds, tests, open issues, backups)
lives only in the registry `docs/dev/INDEX.md`. The two documents are linked and consulted together;
neither carries the other's content.

## 2. Mandatory session start

At the beginning of every session, independently of tool or model:

1. Read this file (`GIT-WORKFLOW.md`).
2. Consult the registry (`docs/dev/INDEX.md` from the repository; the external archive copy if the repository is unavailable, with SHA256 verification).
3. Verify the working tree (§7 classification).
4. Identify the current branch and the target release.
5. Check for activities in progress or suspended (registry).
6. Consult their registered BASE and HEAD SHAs.
7. Identify the documented exceptions.
8. Verify which operations are completed and which await authorization.

**No-access rule:** an agent without access to the repository or to these documents must report it and
must not presume the project state; recover the documentation or stop before any Git operation.

## 3. Architecture: branches and naming

```
origin = github.com/denosys/Strata (public fork; clone may be single-branch — see §19 notes)
├── origin/main              public default branch of the fork (verify before any public-facing change)
├── origin/gpu-pv/v0.2.37    historical branch — never touched by ordinary work
└── pushes: only per §13/§17, never force-push on shared branches

LOCAL
├── rel/vMAJOR.MINOR.PATCH   release integration branches (trunk of the corresponding release)
├── work/<release>/<area>-<slug>   task branches (linear history, §3.1)
├── main                     deferred: when created, its base is chosen from release tags/commits
│                            and documented in the registry
└── tags vMAJOR.MINOR.PATCH  annotated, only for certified states
```

| Element | Format | Lifetime |
|---|---|---|
| Release/integration branch | `rel/vMAJOR.MINOR.PATCH` | until EOL |
| Task branch | `work/<release>/<area>-<slug>` (e.g. `work/v0.2.37/hip-registered-host-pages`) | until post-merge verification; deletion only with authorization |
| Tag | `vX.Y.Z` (annotated, `tag -a`), certified states only | permanent |
| Intermediate commit | `wip: <description>` | stays in history |
| Final commit | `area: <description>` (repo convention, e.g. `hip: ...`, `docs: ...`) | permanent |

Rules:
- A task branch is **cut from** the `rel/` branch of its release; the release target is in the branch name.
- A task branch is not limited to a single feature: isolation serves traceability, not scope.
- The same activity for different releases: one task branch + `cherry-pick -x` backports (§10), or a
  dedicated `work/<other-release>/...` branch when the adaptation differs; cross-links in the registry.
- Existing historical branches (`gpu-pv/v0.2.37`, `cline/...` legacy names) are not renamed or rewritten.

### 3.1 Linearity of task branches

`work/*` branches keep a **linear history**: no merges from or into other branches. Updates coming from
`rel/*` are handled explicitly and traceably — preferably `cherry-pick -x` of specific commits. A merge
inside a task branch is allowed only with explicit authorization, and then the merge commit must be
archived completely (§9) and the effect on the BASE recorded. **No undocumented merge commits exist,
on any branch.**

## 4. Releases

- Every release has its own integration branch `rel/vMAJOR.MINOR.PATCH`.
- Fixes valid for several supported releases land first on the oldest affected branch (or `main` once it exists), then travel by `cherry-pick -x` to the newer ones (§10); provenance is recorded in the registry.
- Certified release states are fixed with annotated tags `vX.Y.Z`. `git checkout v0.2.37` (or any tag) rebuilds that state exactly.
- Missing tags for past releases are backfilled only with explicit authorization, on identified commits.

## 5. Activities: opening, isolation, immutable BASE

Precondition: working tree in state 1 (clean) or 2 (documented exceptions only) per §7. State 3 (§7) never authorizes opening new work.

```powershell
git -C C:\Strata-Cline status -sb                      # gate: clean or known exceptions only
git -C C:\Strata-Cline switch rel/v0.2.37
git -C C:\Strata-Cline switch -c work/v0.2.37/<area>-<slug>
git -C C:\Strata-Cline rev-parse HEAD                  # = BASE: register it IMMEDIATELY in the registry
```

- **BASE is computed once, at opening, and registered in the registry as an immutable SHA.** All aggregate patches and exports use that SHA — never recalculations, never relative references (`rel~n`).
- Coherence check at closing (not a recalculation): `git merge-base --is-ancestor <BASE> HEAD` must exit 0. Failure = stop and analyze.
- Isolation: only files belonging to the activity are touched; inventory (§7) before every commit; `git add` is always selective, never `-A`.

## 6. Saving: intermediate and final commits

- Every milestone is a commit — including unfinished work (`wip:`). Never leave important work only in the working tree between activity switches; never use `git stash` as a working mechanism.
- Saving and verification are distinct: a commit is legitimate even when build/test have not run; their state is documented separately in the registry (value "not executed" is admissible and explicit).
- Commit messages follow the repository convention: `area: description` for final commits, `wip: description` for intermediate ones.

## 7. Working-tree classification

Verify with `git -C C:\Strata-Cline status --porcelain=v1` and classify:

| # | State | Criterion | Action |
|---|---|---|---|
| 1 | Clean | empty output | proceed |
| 2 | Known exceptions | only documented, registered exceptions (never committed, never modified, never deleted; `.gitignore` untouched) | proceed |
| 3 | Activity in progress to be secured | current branch = the identified activity branch AND file list identical to the registered census AND all changes attributable to that activity AND nothing unexpected | reserved exclusively for an authorized initial recovery; never a general license to work uncommitted; expires as soon as the list changes |
| 4 | Unexpected changes | any other combination | **stop and analyze** before any commit or switch |

After a safeguard commit the tree must be in state 2. Exceptions are registered in the registry with date and reason — their identity may be withheld from public documents per §18 when appropriate.

## 8. Patches: structure, generation, verification, non-overwrite

Archive layout (per activity, under the local archive's `patches\rel\vX.Y.Z\<task>\`):

```
per-commit\
    individual\<FULL-40-char-SHA>\000N-*.patch     single-commit exports (git am)
    series\<BASE-short>-<HEAD-short>\000N-*.patch  full-activity series (git am)
aggregated\TASK-aggregated-<BASE-short>_<HEAD-short>.patch   content diff (git apply)
merges\<MERGE-SHA-short>-vs-p1.patch / -vs-p2.patch          merge documentation (git apply)
```

`<short>` = prefix ≥ 9 hex characters; full SHAs are registered in the registry. `individual/` and
`series/` are separate: repeated `format-patch -1` invocations must never collide with a series export
in the same directory.

Generation commands (verified on Git 2.56.1.windows.2, Windows PowerShell):

```powershell
# single commit
git -C C:\Strata-Cline format-patch --binary --full-index -1 HEAD -o "<archive>\per-commit\individual\<FULL-SHA>"
# full activity series, from the REGISTERED base
git -C C:\Strata-Cline format-patch --binary --full-index <BASE>..<HEAD> -o "<archive>\per-commit\series\<BASE-short>-<HEAD-short>"
# aggregated patch (final state vs original base; generated from the task branch, BEFORE any merge)
git -C C:\Strata-Cline diff --binary --output="<archive>\aggregated\TASK-aggregated-<BASE-short>_<HEAD-short>.patch" <BASE> <HEAD>
```

Hard rules:
- **Never use PowerShell `>` redirection to produce patches** (it transforms the byte stream; binary payloads would be corrupted). Always `--output=` (diff) or `-o` (format-patch).
- **Non-overwrite rule:** before ANY archive write (patches, series, aggregates, merge diffs, logs, registry, manual copies): `Test-Path` the destination — absent: proceed; present: compare SHA256 — identical: skip (idempotent); different: **stop and verify**. Never overwrite archived material automatically.
- **Every produced file is verified** for existence, size > 0 and SHA256; the SHA256 is recorded in the registry. A generation is NOT successful without these checks.
- Aggregated patch verification (three levels): `git apply --stat` (expected file list), then `git apply --check --reverse` from the task HEAD with a clean tree (expected exit 0).
- Patch families are not mixed: `per-commit\*` apply with `git am`; `aggregated\*` and `merges\*` apply with `git apply`.
- **The Git history is the source of truth; patches are derived safety copies and never replace it.**
- `format-patch --binary --full-index` is accepted by Git 2.56.1 and produces valid mbox output; a real binary payload has not been exercised in the recorded proofs — treat binary-content behavior as unverified until first use.

## 9. Merge commits

Ordinary commits export individually (`format-patch -1`). For every merge commit M on a `rel/*` branch:

```powershell
git -C C:\Strata-Cline log -1 --format="commit=%H parents=%P date=%ci subject=%s" <MERGE-SHA>
git -C C:\Strata-Cline diff --binary --output="<archive>\merges\<MERGE-SHA-short>-vs-p1.patch" "<MERGE-SHA>^1" "<MERGE-SHA>"
git -C C:\Strata-Cline diff --binary --output="<MERGE-SHA-short>-vs-p2.patch" "<MERGE-SHA>^2" "<MERGE-SHA>"
```

- `diff M^1 M` = merge result vs the **release before the merge**: contains the integrated activity contribution and any conflict resolutions.
- `diff M^2 M` = merge result vs the **task branch before the merge**: contains changes coming from the release and the resolutions. It does NOT represent the activity's original contribution.
- The two diffs are **alternative representations of the same merge**, never patches to apply consecutively. The authoritative reference remains the Git history (the merge commit with its parents).
- **The activity's original contribution vs its base** is documented exclusively by `diff BASE → HEAD-task`, generated before the merge (§8 aggregated). Changes made while resolving conflicts exist only in the merge commit: the parent diffs above are what preserves them.
- Merges inside `work/*` branches: forbidden by default (§3.1); with authorization, the full §9 archival applies.

## 10. Backport between releases; branch migration

Backport preparation happens **on a task branch dedicated to the target release**; never cherry-pick
directly onto `rel/*` (that is an integration-branch change, §17).

```powershell
git -C C:\Strata-Cline switch rel/v0.2.38
git -C C:\Strata-Cline switch -c work/v0.2.38/<area>-<slug>
git -C C:\Strata-Cline rev-parse HEAD                  # BASE2 into the registry
git -C C:\Strata-Cline cherry-pick -x <SHA-originale>  # on the task branch
# export patches per §8 + registry line: "backport <SHA-originale> (rel/vX) → <SHA-new> on work/..."
# integration into rel/v0.2.38: only via the authorized Phase C merge (§11)
```

- **No automatic synchronization** of an open `work/*` branch by cherry-picking new release commits: it would introduce duplicate commits and complicate the later merge.
- **Migration when the reference release changes mid-activity** (safest procedure, no history rewriting):
  1. keep the old branch **intact** (no rebase, no reset, no deletion);
  2. register old BASE and last HEAD in the registry;
  3. create the new branch from the new release base; register the new BASE;
  4. transfer **selectively only the activity's own commits**, in order, with `cherry-pick -x <SHA1> <SHA2> …` (never merge the old branch);
  5. register the old→new linkage and every SHA involved; export patches per §8;
  6. **stop immediately** on unresolved conflicts or content ambiguity — the old branch remains the intact reference.

## 11. Closing and integration of an activity

**Phase A — archive** (ordinary procedure, no merge): base coherence check (§5); exports `individual/` +
`series/` + aggregated patch with the three-level verification (§8); registry updated (final HEAD, files,
patches with SHA256, build/test state explicit).

**Phase B — technical verification** (distinct from saving): the repository's full check — `python tools/check`
(AGENTS.md rule: the whole check, not the changed folder) — output saved under dated names in the local
archive log folders. Steps that cannot run for missing tooling are recorded as "not run", never as "passed".

**Phase C — integration** (requires explicit authorization; never automatic):

```powershell
git -C C:\Strata-Cline switch rel/v0.2.37
git -C C:\Strata-Cline merge --no-ff work/v0.2.37/<task> -m "Merge <task> in rel/v0.2.37"
# immediately after: merge-commit registration + archival of both parent diffs (§9)
```

The task branch is **not deleted** right after the merge: it stays until integration and archiving are
verified; any deletion is a separately authorized operation.

## 12. Recovery and emergency procedures

Safety hierarchy: regular commits on identifiable branches → certified tags → archived patches →
remote backup → registry. **The reflog is an immediate tool, NOT a backup** (it expires; unreachable
objects can be garbage-collected). Any commit recovered via reflog is anchored immediately:

```powershell
git -C C:\Strata-Cline reflog --date=iso                  # investigate recent states
git -C C:\Strata-Cline branch rescue/<name> <SHA>         # anchor a recovered commit permanently
git -C C:\Strata-Cline format-patch --binary --full-index -1 <SHA> -o "<archive>"   # off-repo copy at once
git -C C:\Strata-Cline show <SHA>:<path>                  # extract a single file
git -C C:\Strata-Cline cherry-pick -x <SHA>               # selective recovery (onto a task/rescue branch; onto rel/* only with authorization)
```

Emergency rules: never `reset --hard`/`clean` to "fix" a state — stop, classify (§7), analyze; a switch
or branch change must never cause loss or overlap of unsaved changes; if a destructive operation seems
necessary, it requires explicit authorization and prior anchoring of everything recoverable.

## 13. Archive and three-level backup

| Level | Location | Protects against | Status rule |
|---|---|---|---|
| 1 | local archive (`C:\Strata-archive`): registry copy, patches, logs, private documentation | loss of the `.git` directory | active by default; **same volume: does NOT protect against volume failure** |
| 2 | GitHub remote (`origin`) | loss of the local volume | only per §17 authorization (pushes); strategy: `rel/*` at each integration, tags at certification, task branches at merge or earlier for long work |
| 3 | independent copy (another volume or NAS) | volume failure | any transfer of historical material requires explicit authorization |

Archive initialization is safe and idempotent: check existence first; if the archive or a file exists,
catalog before writing, integrate never replace; create only missing folders; verify after each step.
Logs use dated names and are never overwritten. Remote/push specifics and credential handling follow
§17/§18 — credentials never appear in documents, commits, conversations or the archive.

## 14. Registry: docs/dev/INDEX.md (official, versioned)

- The official registry is `docs/dev/INDEX.md` **in the repository**; updates are controlled edits
  (read → preserve → modify), one docs-only commit per significant update, when authorized.
- An external copy lives in the local archive (resilience, level 1); it is synchronized from the
  versioned file and its identity is verified by SHA256 at every synchronization, with a gate on the
  previous hash before overwriting.
- Registry sections: releases; activities (status, branch, immutable BASE, HEAD, intermediate/final
  commits, merge commits with parents, patches with SHA256, files, build/test state, open issues,
  backports, migrations); known exceptions; backup level; working-tree state; connection state
  (technical facts only, per §18); contributions; assignments; revision history.
- When the repository is unavailable, the archive copy is the reference (with SHA256 verification and
  the §2 no-access rule).

## 15. Multi-agent collaboration and external contributions

Principles: provenance always traceable; original contributions **immutable**; separate branches and
working trees per collaborator/activity; selective integration; complete lineage.

**Intake procedure (any contributor: AI agent or human):**
1. **Receive and preserve:** the original artifact (patch, mbox, bundle, report) is copied read-only into the archive's `contributions\<origin>\<date>\` and **never modified**; its SHA256 is recorded.
2. **Recognize the format:** mbox `format-patch` → `git am` (preserves author/date/message); simple diff (also `--binary`) → `git apply` (after `--check`) + commit citing provenance, declared base and patch SHA256; original commits reachable → `cherry-pick -x` or ref fetch. Unrecognizable format → stop and ask.
3. **Register in the registry:** origin and author; tool/model used; delivery mode; target release; declared base SHA; original commits (or "not available"); original patch + SHA256; verifications performed; import branch; adaptations; integrations; status.
4. **Verify the declared base with three distinct checks, recorded separately:** (a) exact identity — string comparison of the declared full SHA against `git rev-parse`; (b) ancestry — `git merge-base --is-ancestor` (a weaker relation, never a substitute for (a)); (c) applicability — trial import in an **isolated temporary worktree** at the declared base (`git worktree add --detach <tmp> <BASE>`, apply there, `git worktree remove --force <tmp>` afterwards); the operational working tree is never touched. Any divergence: stop, analyze, report.
5. **Anti-fabrication rule:** never invent SHAs, Git identities, dates or test results not supplied by the contributor; missing information is registered as "not available".
6. **Import** on a dedicated branch `work/<release>/import-<origin>-<slug>`; **Phase B** verification; **Phase C** integration only with authorization.

**Actual collaboration modes (recorded reality, not assumptions):**
- *External chat agents (e.g. Claude Free):* read-only consultation of the public fork; development on their own internal copy; delivery of patches and reports **manually by the operator**. They never write to the fork, never access the operational repository, never share a working tree. Their reports are contribution material: archived as-is, not trusted before verification.
- *Agents with repository access (operational):* full §15 procedures apply.

**Continuing another agent's work:** the imported branch is never rewritten; continuation happens on it or on a derived branch with BASE = imported HEAD, registered; lineage `<original patch + SHA256> → <import SHA> → <continuation SHA>` in the registry, patches per segment.

**Parallel agents:** separate branches always; physical parallelism via `git worktree add <path> <branch>` (own worktree, own branch); assignments and locks recorded in the registry (one agent per activity at a time). Two agents never share a working tree.

**Comparing and integrating selectively:** `git range-diff <BASE> <A> <B>` or aggregated-patch comparison; selective integration via `cherry-pick -x` of chosen commits; different contributions to the same area are never merged automatically (explicit selection + Phase B + authorized Phase C).

## 16. Multi-tool documentation and entry points

- Central documents (`GIT-WORKFLOW.md`, `docs/dev/INDEX.md`) are standard Markdown, tool-agnostic, without vendor-proprietary instructions.
- Tool-specific files are **pointers only — never duplicated rules**: each contains "before modifying the project read GIT-WORKFLOW.md and INDEX.md; if unavailable, report and stop".
  - Cline workspace: `AGENTS.md` (auto-loaded) — fork-local pointer section; touching that upstream-managed file requires explicit authorization.
  - Claude Code / Claude chat: `CLAUDE.md` at the root — guidance for the manual flow (references to the public repository and the central documents; no assumption of auto-loading or of fork write access).
  - Other environments: same convention when a tool appears.
- No-access rule (§2) applies to every tool.

## 17. Authorization tiers and prohibited operations

| Tier | Scope | Operations | Authorization |
|---|---|---|---|
| **T0 — autonomous** (within an authorized activity) | ordinary local work | read-only inspection (`status`, `log`, `diff`, `show`, `branch -vv`, `rev-parse`, `ls-files`, `merge-base --is-ancestor`, `apply --check`, `hash-object`, `range-diff`); task-branch creation from the registered base; selective `git add`; `wip:`/final commits on the own branch; patch exports to the archive with §8 rules; controlled registry updates; safe archive initialization; `rescue/` branches; own `worktree add/remove`; `fetch` (updates remote-tracking refs only) | automatic within the activity's scope |
| **T1 — publication** | push to GitHub | push of `work/*` branches, never force; tags only via T2 | per operation or standing per namespace, revocable |
| **T2 — integration & configuration** | integration branches and config | merges into `rel/*` and the default branch; cherry-pick onto `rel/*`; backports modifying integration branches; tags; refspec/remote config; `.gitignore`; `AGENTS.md` sections; anything introducing changes on an integration branch | explicit, separate, never standing |
| **T3 — destructive / history / historical material** | always protected | `reset --hard`, `clean`, rebase, branch/tag deletion, history rewriting, force push (forbidden on shared branches in any case), touching desktop/historical material, copies to other volumes/NAS, operations on uncatalogued archive | explicit, separate, never standing |

**Prohibited absolutely:** working or switching activities with unsaved changes; `git add -A`; `git stash` as a working mechanism; PowerShell `>` redirection for patches; relative references (`rel~n`) to delimit activity patches; deleting task branches right after merge; committing known exceptions, binaries or snapshots; undocumented merge commits; overwriting archived material; auto-synchronizing `work/*` branches by mass cherry-pick; credentials in any file, commit, conversation or archive.

Scope mechanism: each activity authorization states the granted T0/T1 scope; standing approvals per namespace are allowed and revocable at any time. Prerequisite for T0 commits: the repository-local Git identity configured (values recorded in private documentation, never in public documents).

## 18. Public/private documentation separation

| Scope | Location | Content |
|---|---|---|
| **Public** (in the repository) | `GIT-WORKFLOW.md`, `CLAUDE.md`, `docs/dev/INDEX.md` | general Git security rules; least-privilege principle; prohibition of tokens/credentials in files; general secure-authentication procedures; project technical state |
| **Private** (outside the repository, local archive) | private setup documents (connection/credential setup notes, environment plan) | operational local configuration: credential scopes and storage, tool installations, permission verifications, expiries, renewal procedures |

Rules: (1) hard boundary — anything allowing reconstruction of the account or machine setup lives only in private documents; the public registry records at most non-sensitive technical facts. (2) Private documents follow the §13 non-overwrite rules. (3) **The token itself never appears in any document, public or private: it resides only in the credential manager.** (4) Every future documentation revision must respect this separation.

## 19. PowerShell cookbook (verified on this environment)

Environment facts (2026-12-22): Git 2.56.1.windows.2; Windows PowerShell 5.1 (no `Tee-Object -Encoding`, no `&&` pipeline operator — use `;`); console capture may truncate long outputs — keep commands compact or read produced files afterwards; use forward slashes inside git path arguments when in doubt about escaping layers.

```powershell
# status and classification
git -C C:\Strata-Cline status -sb
git -C C:\Strata-Cline status --porcelain=v1
git -C C:\Strata-Cline diff --cached --stat        # staged
git -C C:\Strata-Cline diff --stat                 # unstaged
git -C C:\Strata-Cline ls-files --others --exclude-standard   # untracked

# branches and SHAs
git -C C:\Strata-Cline branch -vv --no-abbrev
git -C C:\Strata-Cline rev-parse HEAD
git -C C:\Strata-Cline merge-base --is-ancestor <BASE> HEAD   # exit 0 expected
git -C C:\Strata-Cline log -1 --format="commit=%H parents=%P author=%an <%ae> subject=%s"

# safe commit flow (gates included)
git -C C:\Strata-Cline add <file1> <file2>         # selective, never -A
git -C C:\Strata-Cline diff --cached --name-status # verify staged set BEFORE committing

# patches (never '>' redirection)
git -C C:\Strata-Cline format-patch --binary --full-index -1 HEAD -o "<dir>"
git -C C:\Strata-Cline diff --binary --output="<file>" <BASE> <HEAD>
git -C C:\Strata-Cline apply --stat "<patch>"
git -C C:\Strata-Cline apply --check --reverse "<patch>"

# file identity
Get-FileHash -LiteralPath <file> -Algorithm SHA256
git -C C:\Strata-Cline hash-object <file>

# merge-commit archival
git -C C:\Strata-Cline log -1 --format="commit=%H parents=%P" <MERGE>
git -C C:\Strata-Cline diff --binary --output="<file>" "<MERGE>^1" "<MERGE>"

# registry sync (gate pattern: stop if the destination hash differs from the expected one)
$h = (Get-FileHash -LiteralPath <dest> -Algorithm SHA256).Hash
if ($h -ne '<expected>') { Write-Output 'ARRESTO' } else { Copy-Item -LiteralPath <src> -Destination <dest> -Force }
```

## 20. Environment-specific procedure (C:\Strata-Cline)

- Operational clone: `C:\Strata-Cline` (single-branch clone: refspec limited to `origin/gpu-pv/v0.2.37`; the fork's public default branch `main` is not present locally until an authorized refspec change + fetch).
- Remote: `origin → https://github.com/denosys/Strata.git` (public fork). Historical branch `gpu-pv/v0.2.37`: never touched.
- Repository-local Git identity configured (values in private documentation per §18); no global/system identity is set.
- Known working-tree exception: one untracked local file unrelated to any activity, excluded from every commit, never modified or deleted (§7 state 2).
- Local archive: `C:\Strata-archive` (registry copy, patches tree, dated logs, contributions, private documents including the environment-reorganization plan — suspended, documented).
- Build toolchain in use (unchanged): TheRock ROCm venv at `C:\Strata-src\.rocm-win` (frozen; referenced by existing build trees), CMake + Ninja (WinGet, on PATH), MSVC BuildTools 2022 (via vcvars64 for the check). Environment-reorganization steps S0–S6 are SUSPENDED per operator decision; do not install or reconfigure anything for this protocol's ordinary work.
- Full technical check: `python tools/check` from the repository root; on this machine several steps report "not run" for missing tooling (pytest, torch, Node.js/npm, CUDA/HIP toolkits, Metal) — recorded as "not run", never as "passed"; CUDA is excluded by design (AMD-only machine).

## 21. Revision history

- **1.0 — 2026-12-22:** first edition. Consolidates protocol family C2.5 r5: architecture and naming (§3–4), activities and immutable BASE (§5), saving (§6), working-tree states (§7), patches and non-overwrite (§8), merge commits (§9), backport/migration (§10), closing/integration (§11), recovery (§12), archive and backup levels (§13), registry (§14), multi-agent collaboration (§15), multi-tool entry points (§16), authorization tiers (§17), public/private separation (§18), PowerShell cookbook (§19), environment specifics (§20). Supersedes: none (first version); earlier discussion drafts (C2.1–C2.5 r5) are not part of the repository history and are superseded by this document.