# unisacc 0.1.17 release notes

unisacc 0.1.17 expands offline verification of pinned cx-pkgs mirrors and improves development and release tooling. The final fold covers 933 batches: 901 PASS, 11 FAIL (9 prior, 2 count-class), and 21 UNKNOWN that were never run.

## Release identity

| Item | Identity |
| --- | --- |
| Version branch | v0.1.17 |
| Previous public release | 0.1.16 (tag v0.1.16), APE SHA256 `69bd63566fca2596692b628cc68fa48c4cc7ffbb79aa24397ace337a34a7de76` |
| Scope baseline | v0.1.16 tag commit `eb072b1caf172ead0c693c8f781dc75def975460`; v0.1.17 integration merge `04bb7ace361b649ade0192bc3c57bececf65da64` |
| Freeze commit | `8ba191775b180b3b061e45650e63ed5c80ff60ca` |
| Source snapshot SID | `2c63638d5402a0f969ebb2d1bc71f74913e0f35f907f89ae10b4acc6fbb5888a` |
| Candidate APE SHA256 (unisacc.com) | `9bcc1c9ce0ad2eefb7a5e3fe227e60a39831b99f534867678c1068101a55c024` |
| Candidate APE size (bytes) | 9775272 |
| CI run ID and checkout | Recorded in the freeze evidence commit after the candidate build. |
| Publication time | Recorded after publication in the evidence commit Y2. |
| Public asset readback | Recorded after publication in the evidence commit Y2. |
| Final release decision (Y2) | Recorded after publication in the evidence commit Y2. |

The package SHA-256 is `9b23dec7b2984fb01ba569080d750c065e5ed5465ffede6dd0e96387dc9ee707`. The re-freeze changed tests and tools; the APE is byte-identical to the first candidate.

## Install and first run

After publication, download `unisacc.com` and `SHA256SUMS` from the same [partnernetsoftware/unisacc release](https://github.com/partnernetsoftware/unisacc/releases/tag/v0.1.17) and confirm that `SHA256SUMS` matches the evidence directory record:

```sh
test -f unisacc.com && grep -E '^[0-9a-f]{64}  unisacc\.com$' SHA256SUMS | shasum -a 256 -c - && sh ./unisacc.com --version
```

Contract examples (not run receipts for this release):

```sh
sh ./unisacc.com hello.c
sh ./unisacc.com hello.c -o hello
sh ./unisacc.com tool.cx -- ARGS
```

## Product changes

- `build/ext-package-pins.tsv` records upstream commits and manifest SHA-256 digests. Offline verification checks committed objects and snapshot files and supports `chain`, `product`, and `kernel` scopes.
- Nine packages have `chain` pins: `argx`, `fsx`, `net`, `os`, `path`, `sqlite`, `testx`, `textx`, and `tsvx`. `sysx` has a `kernel` pin. Its six repository-local alias symlinks stay in `ext/sysx` outside the upstream manifest. The verifier checks the `fsx` path symlink and keeps core-owned `textx/deflate.cx` outside the textx pin. Package layering and the roster were updated (`83512cd55`, `3992c9b93`, `92dcefb19`).
- At publication, `partnernetsoftware/cx-pkgs` is a private repository. The pinned package mirrors ship in this repository.

## Developer and release tooling

- `tools/ext-manifest-gen.cx` generates a manifest from two local Git commits or compares it byte for byte with an existing one. Its dedicated fixture recorded 16 passes and zero failures at `64a248960`. The general generator sweep skips it because it needs an upstream repository and revision. Both manifest generation and pin verification are registered tools.
- Staged package verification binds an explicit Git index and records its tree and pin-set digest. Chain snapshot readers use a lock, and snapshot checks verify that symlink targets stay inside the snapshot root.
- Prerun adds bounded warm-up and cold-acceptance checks, lane-aware window packing, resume markers, and verification of evidence from the previous published product. The prerun lease client connects directly and verifies the socket.
- The release executor is bounded. Release-chain checks are split into ten shards, and `release-post --dry` is checked for writes. Release tooling also records the freeze owner and evidence path manifest, recognizes three release versions in index-path fixtures, advises on release inputs, and uses dynamic command buffers in the boundary and workspace fixtures.
- A lane compile-list deferral check and daily compile-smoke shard were added. Push replay and worktree adoption verify their binding, preserve the ledger, and check the old Git administration directories. Freeze readiness is bound to the current version and item owners.
- Precommit batches Git reads and isolates the preview ledger (`16965b19f`). The `w/` derive-policy selects the unique active version reference from the unfinished roster. Release-post upgrade/thaw fixtures and the external pin and precommit pin fixtures were corrected.
- `tools/cache-prune.cx` defaults to dry-run and requires `--execute` to remove eligible prerun and chain cache entries for published releases with evidence. It protects the two newest release versions, active process directories, and directories younger than 24 hours (`b8529beee`, `e51b61692`).

## Prerun restart and preparation

The 11:00 hourly cleanup removed the first run's directory; an archive retains 38 strict-result files and logs. The first run's 128 windows were excluded from this release, so the cleanup does not affect its results.

The first prerun used `d285271cfbe9da91a6ba3c30d391c0b2fd68dc87` and stopped at W0128 after four `notcovered` window timeouts. Even a quiet isolated run took 53.9 seconds. None of the 128 completed windows from that attempt count toward the replacement, whose plan contains 593 windows and 933 batch IDs.

The replacement splits `notcovered` in two, splits the resource checks into `resources --replay-only` and `resources-ledger-state`, and divides `chain-ready-freeze-m0` into three batches. It keeps the assertions and time budgets. The new direct `notcovered` runner removes a devsvc flow cold startup of about 49 seconds. Cold measurements were 10.6 seconds for `notcovered-a` and 10.5 seconds for `notcovered-b`.

`split-packing-authority` retained its assertions. Prewarming two entries alone left it near 53 seconds. Preparation uses three warm entries and a full execution whose result is discarded; the subsequent qualification window took 30.0 seconds (`baseline=13`, `emitted=13`, `neg=5`). The unchanged `speed-ledger` entry was prewarmed; its warm run passed 12 assertions in 12.5 seconds. Both results qualify the warm path only.

The six supervisor prewarm sweeps prepared 60, 58, 60, 60, 58, and 59 of 60 entries, respectively. The corresponding failure counts were 0, 2, 0, 0, 2, and 1; none timed out. These sweeps populated the run cache; none is an executed test result.

## Strict results, policy exceptions, and recoveries

- The replacement policy has 32 evidence-bound rows as of `4f4bb2dd3`: 21 `no-producer`, nine `prior`, and two `count-class`. The 21 `no-producer` batches produced no `BATCH_RUN` record: they were not executed and were admitted by policy, not counted as passes.
- The nine prior FAILs are `bad-package`, `constexpr-sizeof`, `cx-l0-sys-net`, `cx-l0-sys-sig`, `cx-l0-sys-spawn`, `cx-process-group-osx`, `ext-net-httpd`, `check-gen-all-drift-lane-sync`, and `prerun-prewarm`. Three prior receipts report zero assertions: `cx-process-group-osx` returned 2, and `cx-l0-sys-net` and `check-gen-all-drift-lane-sync` each returned 1. They establish earlier failures but not assertion-level signatures.
- W0176 (`check-gen-all-drift-lane-sync`) remains a strict FAIL. A fixture wrote an extra file into the pinned `ext/net` mirror; `EXT_PIN` rejected it. The published v0.1.16 APE failed on the same frozen source. The mid-run policy change `da37040ba` added this one `prior` row, from 30 to 31, without turning the failure into a pass. The v0.1.18 fixture follow-up moves the write outside pinned mirrors.
- The two `count-class` receipts say FAIL: `unit-boundary` at `7/2` and `realprog` at `3/0`. `realprog` stopped supervisor-04 once at W0293; the policy-generated resume marker retained its FAIL and let the supervisor continue. The six supervisor logs contain 32 policy-generated resume markers, including this one and the W0592 marker. The hand-written W0420 marker is separate. This counts recorded resume events, not PASS results or policy rows.
- Across all six replacement supervisor logs there were 21 timeout attempts (`rc=124`) across 18 distinct windows. Fifteen passed on retry within the same supervisor: W0074, W0120, W0121, W0122, W0172, W0196, W0203, W0206, W0210, W0220, W0230, W0232, W0236, W0283, and W0294. W0426 recovered within supervisor-05 via two serial runs for its unfinished batches. The other two windows stopped their supervisors and passed only after operator action. None of these recoveries qualifies cold compilation within the original window budgets.
- W0198 (`chain-ready-freeze-m1`) stopped supervisor-02 with `rc=124`. In total it hit the 58-second limit three times across two supervisors. After operator intervention and discarded warm-up runs, supervisor-03 recorded a pass in 29.556 seconds (26.862 seconds in the batch).
- W0209 (`devsvc-git-commit-local`) timed out twice and stopped supervisor-03 with an UNKNOWN batch result (`rc=3`). During manual diagnosis a separate timed-out invocation built the prepared `devsvc-core` material. With that material in place, supervisor-04 recorded a pass in 35.485 seconds (32.877 seconds in the batch). The unprepared path is not qualified.
- W0420 (`cx-core-run-diff`) is UNKNOWN in the original strict prerun window (both attempts: `no-BATCH_RUN rc=3`; kernel material required multi-phase preparation). The operator wrote `done.W0420` by hand and recorded it in the resume ledger. A separate same-source, same-APE supplemental execution recorded `CORE_RUN_DIFF` PASS (`rc=0`), with 21.887 s batch time and 45.239 s external wrapper wall time (`strict-X9002`). The publication fold includes that PASS; both original UNKNOWN rows remain visible as attempt history.
- W0592 (`prerun-prewarm`) remains a strict batch FAIL (`rc=1`). All four candidate window attempts failed the batch: supervisor-05 recorded wrapper durations of 26.887 s and 7.482 s, and supervisor-06 recorded 7.602 s and 6.935 s. Each attempt returned a result (wrapper `rc=0`); that is not a batch pass. After both supervisor-06 attempts failed, the policy marker closed the window and retained the FAIL. The closing supervisor pass reran no windows. This is neither an `rc=124` window nor a supervisor cache-preparation sweep.
- W0592 exposed a product cache-key defect present in both v0.1.17 and v0.1.16. Two concurrent first starts can both unpack the APE; the second `mv -f` replaces the first extracted executable (`tools/ape-pack.cx:209`). The product cache key includes the running executable's inode when identity falls back to file metadata (`cx/runtime/rcident.cx:86-91`), so the replacement changes the key and triggers one extra compile. No incorrect compiler output was observed. Separately, the check can overcount because of a plan-age artifact. The product fix is planned for v0.1.18.
- Follow-up executions with the v0.1.17 candidate: one standalone direct FAIL, a separate five-run series with 2 FAIL and 3 PASS, and one `dvqualify` PASS. With the published v0.1.16 APE: one standalone direct PASS and a separate five-run series with 3 FAIL and 2 PASS. The v0.1.16 failure on the same frozen source supports the `prior` row added by `4f4bb2dd3`, from 31 policy rows to 32. The row does not change the strict W0592 FAIL.

The resumed prerun reported `DONE` with all 593 planned windows accounted for. The publication fold covers 933 batch IDs: 901 PASS (including the separate W0420 supplement), 11 FAIL, 21 UNKNOWN (all `no-producer`), and 0 INVALID. Without the supplement the corresponding counts are 900 PASS, 11 FAIL, and 22 UNKNOWN. The supervisor logs span about 3 h 59 min 10 s on the clock, including pauses and recoveries; that span is not cumulative batch execution time. The fold's 45.239 s timing is from the supplement, not the whole prerun.

During release preparation on a quiet machine, the devsvc core build timed out at the 55 s limit. The retry built the same core in 60.4 s after the preparation limit was raised to 85 s (`e47a6fadd`, release tooling only).

Multi-target CI and public release readback are recorded in the evidence commits after publication. This document states no result for either.

## Known gaps

- The clean-archive `check-chain-ready` baseline did not finish within 280 seconds and remains UNMEASURED. `real-commit` was not in this prerun; its cold `devsvc-core` path exceeded 55 seconds. `piece-d` and `funit-noprologue` were also outside the prerun.
- Cold `split-packing-authority` approached its 53-second inner limit and cold `speed-ledger` failed. Neither result qualifies cold execution. The `devsvc-git` umbrella and the two `precommit-gates` variants (`na` and `canary-cxlib`) also remain near their time budgets; their cold core compile is UNMEASURED.
- The direct `notcovered` runner still has a process-group ID reuse window between reaping the leader and signaling the group. A follow-up will observe exit without reaping, signal the original group, then reap the leader.
- Library follow-ups include `crypto-adopt`, the `net-httpd` split, and product-scope snapshot replay B2. The `prepared-entry` station and the `devsvc-core.cx` split do not ship in this version. Cross-platform release-tier coverage requires separate multi-target CI evidence.
