# unisacc 0.1.16 release notes

unisacc 0.1.16 delivers runtime system-interface and header compatibility fixes (seven product paths, listed under Product changes) and the development-service, prerun, freeze and release tooling prepared in this version: the lane merge pipeline, the deferral ledger and retirement receipts, worktree governance, prerun window evidence and its sampler, and release cache retention receipts. Against the v0.1.15 tag commit the version differs in paths under `tools/`, `tests/`, `release/`, `plans/`, `build/`, `exec/`, `include/`, `cx/`, `archive/`, `skills/` and `research/` plus the file `prd_spec.md`. When this text was written, the freeze, the candidate build and the full chain had not run, so nothing below is a candidate-level conclusion; each item states only what a commit changes or what a repository tool printed.

## Release identity

| Item | Identity |
| --- | --- |
| Version branch | v0.1.16 |
| Previous public release | 0.1.15 (tag v0.1.15) |
| Scope baseline | v0.1.15 tag commit 3d2dba6a59a1a12c16b8127a96dac118d0e0d8a1; final pre-numbering version tip 4499c71e4b1de886fd92ae0f6e906541f35f51bd |
| Freeze commit | Recorded in the freeze evidence commit. |
| Source snapshot SID | Recorded in the freeze evidence commit. |
| Candidate APE SHA256 (unisacc.com) | Recorded in the freeze evidence commit after the candidate build. |
| Candidate APE size (bytes) | Recorded in the freeze evidence commit after the candidate build. |
| CI run ID and checkout | Recorded in the freeze evidence commit after the candidate build. |
| Publication time | Recorded after publication in the evidence commit Y2. |
| Public asset readback | Recorded after publication in the evidence commit Y2. |
| Final release decision (Y2) | Recorded after publication in the evidence commit Y2. |

## Product changes

The A class of this version (runtime system-interface and header compatibility) is exactly seven product paths, taken from `plans/v0.1.16.md` (the A-class list capped at seven, drawn from the difference between the v0.1.15 tag commit and the content inventory commit and registered as A in `build/lane-inputs.tsv`, excluding `exec/` and `kernel/`):

| A-class path | Content anchor |
| --- | --- |
| `cx/sys/fs.cx` | `508909100`: L0 `sy_rename` keeps the platform error code |
| `cx/sys/landlock.cx`, `cx/sys/sysnums.cx` | `48c35a92c`: Linux Landlock L0 interface and syscall numbers |
| `include/cx-flat.h` | `38a1e2e24`, `46c3d708e`: flat header kept in sync |
| `include/stdio.h`, `include/stdlib.h`, `include/sys/_environ.h` | `46c3d708e`: shared `environ` guard and initialization reachable through `stdio.h` alone |

No other product source, kernel or nn change is claimed here. The remaining changes are developer tooling, listed in the next section.

## Tooling for developers

Lane merge pipeline (devsvc):
- Merge preparation runs in stages per batch and resumes unfinished items (4b77f6638); a qualification retry reuses the bound layout and the prepared materials (92587996f); a batch qualification refusal keeps the actual command and the output tail (ac5070652); lane batch qualification failures are reported by stage (29d5f3468).
- A lane merge regenerates the input tables and keeps deferred-gate errors (f965e68bd); a merge that adds tools fills in the missing compile shards (863e76707); lane tool-library interface differences are bound to the merge derive receipt (8948ee57c, 3392d6189).
- The merge path and the write preconditions refuse by name with DISK_LOW when free space is below a threshold and keep errno on a failed write (6d1f44bc7).
- Batch warm-up in register: every warm-up has its own time limit and the warm-ups of one batch share a named total cap; a warm list and a single-warm command were added (1cfd02403). The merge tool does not call these new commands yet, so they do not take effect in the merge flow.

Deferral ledger and retirement receipts:
- Frozen deferrals are cleared by merge evidence and retirement attempts are recognized (844a3cd07); the common ledger is used to check merge trees and to retire zero-ahead lane deferrals (699910b3f).
- `devsvc deferred retire`: a retirement binds a version tree that has a verification record and records the original digest (6163dd701); it is only allowed for deferrals whose original paths are fully kept and that have two anchors of evidence (348dda1d6). The retirement receipt is a separate file outside the ledger, the ledger itself is append-only, and the freeze readiness report counts every ledger row once.
- A read-only freeze readiness report (b1fe5fbb8); the freeze roster accepts only finished or explicitly waived units (d867d46c5); the freeze board blocks readiness on measured free disk space.

Worktree governance and naming:
- The guard recognizes the v worktree and branch of every owner (fe3f22935); write guard and merge gate are wired to fixed-owner lanes (bc5d5988a); the fixed-owner branch and worktree are reused and the freeze board checks the quota (de1cb91b7).
- Every window has one branch (v/NAME) and one worktree directory (v-NAME). During development extra directories appeared because a worktree was created per unit; they were cleaned up and the commits above constrain this.

Prerun window evidence and the sampler:
- Red-stop alert: a non-zero exit prints PRERUN_STOP_ALERT and writes STOP.alert (return code, core count, loadavg and running/total tasks); `prerun-run --status` and the final summary show it, with the dedicated exit code 3 (00f157372, a7c9a85ab, eacec687b).
- Packing: a batch whose serial time is at least 60 percent of the outer 58-second window gets a window of its own; the threshold is read from `tests/prerun-pack-policy.tsv` and the number of lane-shared windows is capped by the core count. The root-cause note is `plans/prerun-timeout-root-cause.md`.
- Before the first window the run cache of the tools in the plan is warmed (`tools/prerun-prewarm.cx`); it reports PREPARED only, which is not a test result (3af5508b4).
- Each window records loadavg, running/total tasks and the number of run-batch processes before and after it (c81ff4272), peak values sampled every 0.5 seconds during the window (200c6d78b), and the first and last sample of the e3cache and run-cache byte counts, which are UNMEASURED beyond the entry or time cap (a89139d99). The keys are appended to the PRERUN_WINDOW line and to the `.load` and `.peak` files next to the window output.
- Sampler lifecycle: the disk samples share one budget, the stop path is a bounded nonblocking reap that retries EINTR, the sampler leads its own process group and has a watchdog, it ends by itself when its parent is killed or a sample blocks, and its outcome goes only to the side evidence and never changes the window result (449a6d90c, 8b0f24f59).

Release cache retention receipts:
- Release cache inventory, retention receipts and disk capacity hints (e5dbc6cdf); cleanup results are recorded by class (b6c19bb01); an unfinished quarantine is distinguished from a failed post-delete recheck and a post-delete quiet status column was added (0abd5b1da).

Plan files and roster:
- The freeze gate and the development service read the Markdown roster (bc3f02b28); the retired derive row migration-admission-table was removed (15a689c16); `plans/v01x-units.md` is the source of unit state.
- `product-map-query --refresh` recomputes the local product map export after a root change (4da4e48c7); after a root install the product map is refreshed and the receipt is checked (97c376d48).

## Tests and checks

New or split checks and their registered batches (each reflects only the run at the time of its commit, not a candidate conclusion):
- `tools/check-prerun-pack.cx`, `check-prerun-alert.cx`, `check-prerun-prewarm.cx`, `check-prerun-evidence-load.cx`, `check-prerun-window-peak.cx`, `check-prerun-window-disk.cx`, `check-prerun-sampler-lifecycle.cx`, `check-prerun-sampler-parent.cx`, `check-prerun-run-drive.cx`, `check-register-warm.cx`, `check-product-map-refresh.cx`, `check-deferral-retired.cx`.
- Each of these checks has at least one deliberate mutant that turns it red; the `check-prerun-run` self-test was split into a core part and a part that depends on prerun-drive (0387ed95f).
- Two hand mutants proposed in a review of the live prune receipt (post-delete recheck always succeeding, PARTIAL changed to REFUSED) are detected by the check after the fix landed.

## Strict evidence

When this text was written there was no `release/evidence/0.1.16` directory and no candidate build, CI run or public readback. The commit count was recomputed at the final pre-numbering tip `4499c71e4`. The remaining rows are pre-freeze observations from `618a13fc8`, including the host's deferral and disk state. They are not candidate qualification results.

| Item | Count |
| --- | --- |
| Non-merge commits from the v0.1.15 tag to `4499c71e4` (`git rev-list --count --no-merges`) | 202 |
| Paths that differ between the v0.1.15 tag and `618a13fc8` (`git diff --name-only`) | 322 |
| A-class product paths (`plans/v0.1.16.md`) | 7 |
| Units | DONE=43 DOING=0 BLOCKED=0 |
| Deferral ledger | open=42 (open_live=8, open_dead=34), cleared=131, cleared_by_descendant=17 |
| Freeze disk column | ready=yes, need_mib=2048 |
| Chain gates | 49 rows, all UNMEASURED |
| Document counts | migration-admission PENDING=594; migration-admission-meta UNMEASURED=99 |
| Readiness result | READY=no |

## Known gaps and unmeasured results

- The freeze and the full chain have not run: every chain gate is UNMEASURED, and there is no candidate APE, CI result or public readback.
- Open deferrals remain in the ledger (counted in the table above); the per-key reconciliation is in `plans/v016-freeze-deferral-audit.md`. Most of them are covered by content in later commits; whether all of them can be retired depends on how the retirement verb actually runs against the frozen tree.
- The real source of the contention behind the rc=124 results of the v0.1.15 prerun windows W0160, W0162, W0169, W0219 and W0227 has not been established; the window load, peak and disk evidence was added to answer that on the next prerun.
- The `cx-register` batch needs a material, `regprep-dir`, that has no producer; the batch cannot run in this tree and no result for it may be claimed.
- Win/Arm64: `plans/v016-allowlist-carry-zero.md` records that the ten netregen win-arm64 expected-fail rows of v0.1.15 no longer appear after the same-candidate rerun in v0.1.15; the v0.1.16 candidate has not run, so carrying the allowlist at zero has no v0.1.16 candidate-level evidence.
- The merge tool has no caller yet for the register per-warm commands.
- Disk byte counts are the first and last sample during a window, not exact start and end values; the peak load is the maximum at a 0.5-second interval.
- Deferred to 0.1.17: per-function profile, sha guest and the other cold guests (U16-1, U16-2, U16-3); the reader-side shared lock for snapshots (V17-snapshot-reader-lock); the merge kit-prepare residue investigation (V16-merge-kit-prepare-residue); the U5b redo, P2b-a2, the net.httpd migration (U6), the textx mapping (U8), gatekeeper wave W5 and A-include. The reasons are in `plans/v01x-units.md`.

## Release process and next steps

(1) Before the freeze, follow the S0 to S10 steps printed by `tools/freeze-day.cx`; the identity table of this document is completed in the numbering commit and the freeze commit.
(2) The rollback procedure is in `release/rollback.txt` (generated with the freeze commit).
(3) The release decision and the public readback are recorded in the evidence commit Y2; this document does not state a conclusion first.

## Install and first run

After publication, download `unisacc.com` and `SHA256SUMS` from the same [partnernetsoftware/unisacc release](https://github.com/partnernetsoftware/unisacc/releases/tag/v0.1.16) and confirm that `SHA256SUMS` matches the evidence directory record:

```sh
test -f unisacc.com && grep -E '^[0-9a-f]{64}  unisacc\.com$' SHA256SUMS | shasum -a 256 -c - && sh ./unisacc.com --version
```

Contract examples (not run receipts for this release):

```sh
sh ./unisacc.com hello.c
sh ./unisacc.com hello.c -o hello
sh ./unisacc.com tool.cx -- ARGS
```
