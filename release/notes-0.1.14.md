# unisacc 0.1.14 release notes

unisacc 0.1.14 starts the nn slice migration with `routespan` and the three-way text-tag classifier in `cxmn_tag`, adds a checked-in signature-shape table for tape host calls, fixes post-publication root installation to preserve `unisacc.com.build.json`, and isolates `check-run-split` cache state (`03aaa4095`). The previous public release is 0.1.13. This release does not claim full release qualification: the strict fold carries 19 known FAIL and 21 known UNKNOWN batches listed below, and the final Y2 verdict is recorded after publication.

## Release identity

| Item | Identity |
| --- | --- |
| Version branch | `v0.1.14` |
| Freeze commit (F2) | `5a6befbd9219e7b82d98a865335d75d7b6d1662c` (base numbering commit `f078e34b4cfec1aa8a9d995f60fa3499f93008e3`; supersedes `1f89210a9` with identical APE digest) |
| Source snapshot SID | `858ba507ebaef79aa1c8fa8e4c699045f0509a3b305827a19ace99bff1352cc6` |
| Candidate APE SHA256 (`unisacc.com`) | `6929841ee425d68f6049ed61c152b98c00670d5ddddd79f64afd73b10ed9bfa5` |
| Candidate APE size (bytes) | `9774664` |
| CI run ID and checkout | 46380564733 (candidate-native.yml on 6dc01c41dbeff7c9f0b58211d7456cb9704b51db, six targets success) |
| Publication time | Recorded after publication in the evidence commit Y2. |
| Public asset readback | Recorded after publication in the evidence commit Y2. |
| Final release decision (Y2) | Recorded after publication in the evidence commit Y2. |
| pkg.bin | `2f57286695502e49747fe1f18950bf7e771c5fef7613cb41d4f19df630669e32` |
| slice-win-arm64 | `d8374fc25c4fe35d12be1624cf5ab71b4d5de40e97435e8322a723eebe6f12d7` |
| SHA256SUMS | `70d4a2e1f69711630740dd1f274e96a7969cebd34a4ea9ccae0117b68fa5775c` |

## Product changes

| Change | Reviewed evidence (development scope; candidate fold results in the Strict evidence section) |
| --- | --- |
| `routespan` finite decision slice | `56c94bf27` adds `RSPANM1B1` (valid return bound 15); `cd923eaed` routes S2 comparison through the production wrapper. Linux x86_64 development check compares native, portable, and assembly paths across 40 keys and 4 boundary cases. Frozen root object: `routespan.o` (`111e6c7b7`). |
| `cxmn_tag` text-tag slice | `2b71436b3` separates the three-way classifier as `CXMNTAG1` preserving calling ABI, cursor behavior, binary handling, and result writes. Production wrapper still takes the native path; Linux x86_64 development check compares two direct tape-probe executors across 768 keys with named negative controls. |
| Tape host-call shapes (U14-1) | `521917435` adds generator `tools/tape-host-shapes.cx` and table `tools/tape/facts/host-call-shapes.tsv`, checked by `tape-host-shapes` (`tools/check-tape-host-shapes.cx`). |
| Post-publication root installation | `0dcc3f2f2` fixes `release-post` step 5 to install from the packaged layout with its matching `unisacc.com.build.json` and verify the installed build-record digest (`layout-install-preserves-candidate-build-json`; regression fixture, not a v0.1.14 install receipt). |

## Tooling for developers

(1) `tools/nn-oracle.cx` (`fe8b21749`) is carried forward from baseline (not a new product input).
(2) `03aaa4095` isolates the empty baseline cache and per-worker TMPDIR in `check-run-split` while preserving byte-exact stderr assertions; formal single-lane P2 `W0111` passed (11/0 assertions, 46.604 s batch / 48.589 s strict, attempt 1).

## Tests and checks

Development S2 comparisons are not six-target admission receipts. Candidate chain F2 exited 0 with APE SHA256 `6929841ee425d68f6049ed61c152b98c00670d5ddddd79f64afd73b10ed9bfa5`. Final G26 (`REGISTRY_PLAN_MERGE PASS`) and the full strict prerun fold (`strict-final.tsv`, counts in the Strict evidence section) are recorded; six-target native CI run 46380564733 completed with conclusion success.

## Strict evidence

Full strict fold: batches=913, PASS=873, FAIL=19, UNKNOWN=21, INVALID=0 (candidate APE `6929841ee425d68f6049ed61c152b98c00670d5ddddd79f64afd73b10ed9bfa5`, version `unisacc 0.1.14`).

## Known gaps and unmeasured results

(1) **New nn slices (`routespan`, `cxmn_tag`)**: all five non-Linux-x86_64 routes remain `not-wired`. `cxmn_tag` has direct tape-probe coverage rather than production-wrapper coverage. Production S3, six-target execution cost, and candidate size delta are `UNMEASURED`. Six-target admission rows in `plans/migration-admission.tsv` remain `PENDING` (historically keyed as `m26.o` for `routespan.o`).

(2) **Prerun window observations (`W0000`, `W0085`, `W0112`, `W0130`)**:
- `W0000` (`sys-reslive`): P1 early log retained two parent timeouts (58.035 s, 58.029 s, `rc=124`); two overwritten attempts and warm-up causality are `UNMEASURED`. Verified PASS: P1 3.010/4.977 s, P4 4.513/6.520 s, P2 3.612/5.573 s (batch/strict, 22 assertions, attempt 1).
- `W0085` (`chain-ready-freeze-m0`): verified PASS: P1 7.369/9.353 s, P4 7.524/9.468 s, P2 37.539/39.547 s (batch/strict, 3 assertions, `attempts=2`); prior unlogged attempt details `UNMEASURED`.
- `W0112` (`unit-frontcache-equiv0`): verified PASS: P4 27.717/29.699 s, P2 28.464/30.451 s (batch/strict, 6 assertions, attempt 1); prior unlogged timeout details `UNMEASURED`.
- `W0130` (`chain-ready-freeze-m3`): verified PASS in P2 at 11.129/13.132 s (batch/strict, 6 assertions, attempt 1); prior cold first-try timeout causality and sustained cold stability across these windows remain `UNMEASURED`.

(3) **Co-scheduling anomaly and single-lane replan (`W0114`)**: under historical 4-lane P4, `check-gen-all-drift-lane-sync` failed (`rc=1`, 0 assertions, 47.662 s batch / 49.594 s strict). Formal single-lane P2 (planned at 8 jobs per normal window) passed `W0114` at 14.886/16.939 s (batch/strict, 1 assertion, attempt 1). Exact contended resource remains `UNMEASURED`.

(4) **`W0244` and `W0263` (explicit-input supplement PASS rows folded in `strict-Z92`/`strict-Z91`; never in `expected-unmeasured.tsv`)**:
- `W0244` (`cx-core-run-diff`): executed in P2 as strict `UNKNOWN` (`rc=3`, strict 6.302 s), `MANUAL_RESUME` (`MULTIPHASE_REQUIRED`); explicit kernel supplement PASS (`strict-Z92`, 21.288 s batch, `CORE_RUN_DIFF cases=5 failed=0`).
- `W0263` (`random-expr`): executed in P2 as strict `UNKNOWN` (`rc=3`, strict 6.365 s), `MANUAL_RESUME`; explicit supplement PASS (`strict-Z91`, 20.763 s batch, `CHECK_RANDOM_EXPR status=PASS`) using a pinned legacy external reference compiler not installed on the release machine (scheduled to be replaced by in-repo oracles in 0.1.15).

(5) **Carried non-PASS classes**:
- 10 Windows arm64 `netregen` batches (`W0025`, `W0031`, `W0037`, `W0043`, `W0049`, `W0056`, `W0062`, `W0068`, `W0074`, `W0080`): executed in P2 as strict `FAIL` (`rc=2`); all 10 fingerprint pairs match 0.1.12/0.1.13 (`{old-product}` bound version `UNMEASURED`; native Windows arm64 qualification `UNMEASURED`; F2 `MANUAL_RESUME` allowlist `expires_ts=1796610000`, distinct from G1 `expected-fail.tsv` `expires=0.1.15`).
- Remaining 0.1.13 carried batches in P2 `W0282-W0311` (folded: 21 `UNKNOWN`, 19 `FAIL` including the 10 `netregen` rows): 21 `no-producer` `UNKNOWN` (`W0282-W0297`, `W0299`, `W0305-W0308`), 7 `prior` `FAIL` (`W0298`, `W0300-W0302`, `W0304`, `W0309`, `W0311`; `cx-process-group-osx` and `cx-l0-sys-net` were `weak=yes` in 0.1.13 and must be re-verified against published 0.1.13), and 2 `count-class` (`W0303` `unit-boundary`, `W0310` `realprog`; 0.1.13 diagnostic counts `7/2` and `3/0`).

(6) **Tooling and installation carried items**: `register --tool --sync` hit its 55 s outer limit twice (`build/pkg-gaps.tsv`, `U14-REGISTER-SYNC-OUTER-TIMEOUT`, split still open); `W0146` (`cx-l0-sys`, `239034b04`) passed in P2 (strict 39.470 s, attempt 1, `RAW assertions=0`), while dedicated long-`TMPDIR` candidate evidence remains `UNMEASURED`; `v0.1.14` actual installation, `ROOT_CURRENT`, and thaw receipt are `UNMEASURED`.

## Release process and next steps

(1) Freeze history: first freeze `a9d532bc1` was retired (`dc02b1b17`) after the `m26.o` key collision (`111e6c7b7` -> `routespan.o`, `977d29054`); second freeze `1f89210a9` was retired (`1f0032a64`) and re-cut to F2 `5a6befbd9` (`f078e34b4`) after `03aaa4095`. Identical APE digests do not allow cross-freeze test reuse.
(2) Next versions (settled direction, not commitments): 0.1.15 focuses on offline `ext/` package pins (`sqlite`/`argx`/`tsvx`), legacy `#pragma unisa` migration preparation (retaining dual-accept), and prerun/release tooling hardening; 0.1.16 focuses on by-name `#pragma unisa` rejection activation, precommit pin gate, Step C1/C2 migrations, and runtime link/header fixes (`environ`, undefined extern data).

## Install and first run

After publication, download `unisacc.com` and `SHA256SUMS` from the same [partnernetsoftware/unisacc release](https://github.com/partnernetsoftware/unisacc/releases/tag/v0.1.14), confirm `SHA256SUMS` contains exactly one 64-hex line for `unisacc.com`, verify it, and print the version:

```sh
test -f unisacc.com && grep -E '^[0-9a-f]{64}  unisacc\.com$' SHA256SUMS | shasum -a 256 -c - && sh ./unisacc.com --version
```

Contract examples (not run receipts for this draft):

```sh
sh ./unisacc.com hello.c
sh ./unisacc.com hello.c -o hello
sh ./unisacc.com tool.cx -- ARGS
```
