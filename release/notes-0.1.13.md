# unisacc 0.1.13 release notes

unisacc 0.1.13 starts the move from `#pragma unisa` to `#pragma cx` (a tool that rewrites sources, a compiler warning for the old spelling, rewritten generators), generates `cx --help` from one option table, restores the 69-token parse vocabulary, and hardens the release tooling (registry compile-plan precheck, extra derive checks in the freeze gate, a streaming prerun runner). The previous public release is 0.1.12. Overall verdict is NOT_QUALIFIED pending the formal evidence.

## Release identity

| Item | Identity |
| --- | --- |
| Version branch | `v0.1.13` |
| Freeze commit | 0651f20e81f0514648203fc2bd1bed11c6145a8c |
| Source snapshot SID | 98fa285a88e29ffe0fdbae74379694a9c609afc463639578ebab73379ea1ed10 |
| Candidate APE SHA256 (unisacc.com) | 425cd4890fb880908615562bbae5cbd1ff7ebf808da4fd53bf3666687847965b |
| Candidate APE size (bytes) | 9761592 |
| CI run ID and checkout | 46321295611 (candidate-native.yml on 0651f20e81f0514648203fc2bd1bed11c6145a8c, six targets success). Recorded with the CI evidence at Y1. |
| Public asset readback | Recorded after publication in the evidence commit Y2. |
| Final release decision (Y2) | Recorded after publication in the evidence commit Y2. |
| pkg.bin | 2f57286695502e49747fe1f18950bf7e771c5fef7613cb41d4f19df630669e32 |
| slice-win-arm64 | dc80dbdf788ad8c0812ade0970bfe0c8b991046aafafc4739f6ae908bf5a2829 |
| SHA256SUMS | 75b5cf09a81866ae04e6448e0ad7692a5970626315193ec2cae757e2298c6095 |

## Product changes

| Change | Reviewed evidence |
| --- | --- |
| Old pragma spelling warning | `b2d744ef6` makes the compiler (`cx/compiler/cxmod.cx`, `cx/cx0/plan.cx`, `src/cxmod.c`) print a notice when a source uses `#pragma unisa`. Both spellings still compile and behave the same. The original check passed 12 of 12 behaviors and two named negative controls failed as intended. `cbf42efd1` caps the warning at four lines per compilation plus a summary so compiler errors remain visible. The updated warning check passed 18 of 18. |
| Generated `cx --help` | `e750df92b` generates the option help from one option table that the parser also reads. The two-way check (every parsed option is listed, every documented option is accepted) has three named mutants that went red and were restored green. Product inputs: `cx/driver/cli.cx`, driveargs, runexec, `src/drive.cx`. |
| Parse vocabulary 69 | `da6f32d44` adds `__asm__` to the token list of `seed/gold_parse_label.c`, regenerates `weights/gold/parse.tsv` (345 keys) with `gold-table --write`, and regenerates the kernel and weights (`STAGE_VN[9]` and `NTOKV` are 69). All 18 network model checks passed. Deleting the `__asm__` key row failed the named `net.parse` assertion. |
| Generators emit `#pragma cx` | Four commits (`d3041487e`, `a433d4f9e`, `9a54a9279`, `b417a7aa0`) and two more (`a478e7f23`, `83116edb4`) respell the `use` and `module` lines of generator sources together with their regenerated products (including the surface generator and its 52 products in the compiler and runtime). Directives only; comments and strings are untouched. |

## Tooling for developers

(1) `tools/pragma-respell.cx` (`c11cc91ba`) rewrites `#pragma unisa` directives, string literals and prose mentions on request. It is a dry run by default. Since `ff85753d8` the dry run and the write run also print a read-only hazard report: stale length constants next to rewritten literals, scanners that search only the old spelling, absence assertions that become vacuous, generators that still emit the old spelling, and fixtures that quote the spelling. The hazard list comes from the moltbaby rewrite; `plans/p3-lane-notices.md` explains it for the lanes that rewrite their own sources.

(2) Documentation examples: `26bbf9126` respells 79 current-use examples in 18 docs, plans and skills files with the tool in docs mode. Historical mentions, old-spelling fixtures and the tool and warning texts are excluded per path.

(3) Registry compile-plan precheck (G26): `b3a670855` adds the precheck in `affected.cx` as sharded optional entries. The merge refuses missing or duplicate shards and the digest is recomputed at merge, so tampering with one output is refused (six negative controls; three of three mutants killed and restored). `af730e461` makes the plan domain explicit (1164 plannable entries; it fixes 13 entries that were silently dropped). `cb29217d9` adds the sharded runner and the explicit `chain-ready` entry: the full run on `af730e461` plus the runner takes 253 s for 32 shards and 1166 entries. The entry is called explicitly after candidate construction; the default freeze roster is unchanged.

(4) Freeze gate: `f69614ede` adds four `--check` runs (daily-compile-smoke, d3-masonry, migration-admission-table, units-gen) to the derive stage of the freeze gate (about 27.5 s cold for the four together, inside the 45 s cap). `2b322e005` splits `chain-ready-freeze-m3` into two shards with a slow-split witness. `344ce3e68` moves the clock-targets manifests to the release-prep runner.

(5) `tools/prerun-run.cx` (`8f433399d`) streams output instead of a 10800 s capture, checks the lease against the remaining deadline, verifies product identity in the launcher repair, and writes resume markers itself; its check has a named mutant (dropping the strict-digest comparison is red).

(6) `devsvc`: `git commit --whole-from FILE` lifts the command-line argument limit (`f45470290`), and `f write` and `f edit` take an explicit, logged `--no-compile-check` (`a03a23604`); the default still refuses.

(7) Smaller items: `state-gen` sizes its version table from `build/version-seq.tsv` and refuses on overflow (`376c5a517`); `tools/nn-oracle.cx` is a tool-side exhaustive comparison for finite-domain slices (`fe8b21749`, no product input); the memory palace file became a map with its old body archived in `c1e780482`; the public README and `docs/readme-detail.md` are English by default with Chinese originals kept as `README_zh.md` and `docs/readme-detail_zh.md` (`c9b663bcc`).

## Tests and checks

| Batch | Development evidence |
| --- | --- |
| `pragma-respell` | the tool's check, registered with its manifest (`c11cc91ba`); hazard fixtures passed 15 of 15 with a named distance-3-to-2 negative control red (`ff85753d8`). |
| `check-pragma-warning` | 12 of 12 behaviors; whole-tree receipt selected 14868 directives and 0 outside directives; derive 19 of 19 and gen-all 48 of 48 at `b2d744ef6`. |
| `registry-plan` and `check-registry-plan` | six negative controls; three of three mutants killed (`b3a670855`). |
| `check-prerunresume` | registered with its own batch (`8f433399d`). |
| `check-nn-oracle` | five assertions including two named negative controls (`fe8b21749`). |
| Chain 2 (REV 62921e54) | 501 of 501 phases, about 29 min (03:55 to 04:24); candidate APE sha256 begins 425cd489, 9761592 bytes, source SID begins 98fa285a. |
| G26 explicit gate (on chain 2) | READY=yes; closure rows 2225, producers 178, refused 0; merge PASS with 32 shards and 1169 entries; 224 s. |
| Prerun round 2 | 909 batches in 381 windows, started 04:30, ended about 06:24, rc 0; 398 done markers; no unclassified red result. |

Figures above are development evidence quoted from the commits and from the integrator's chain and prerun records. The qualification of the frozen candidate is recorded by the integrator.

## Strict evidence

The second prerun recorded 10 Windows arm64 image fingerprint differences, 7 failures reproduced with the previous published product (`cx-process-group-osx`, `cx-l0-sys-net`, `cx-l0-sys-spawn`, `cx-l0-sys-sig`, `bad-package`, `constexpr-sizeof`, `ext-net-httpd`), and 2 failures with unchanged counts (`unit-boundary` 7/2 and `realprog` 3/0). Before the `cx-core-run-diff` and `random-expr` supplements passed, the fold had 867 PASS, 19 FAIL and 23 UNKNOWN. The remaining 21 UNKNOWN batches have no material producer and are named in `release/evidence/0.1.13/expected-unmeasured.tsv`.

909 batches: PASS 869, FAIL 19, UNKNOWN 21, INVALID 0

## Known gaps and unmeasured results

(1) The old spelling `#pragma unisa` is still accepted in this release and only produces the notice. The repository is not respelled yet: after the documentation sweep (`26bbf9126`) a count of tracked text outside `archive/` finds 3190 files and 16524 physical lines that still contain the old spelling (3201 files and 16587 lines before the sweep, same count method); the lexical dry run of the rewrite tool selects 14886 directives, 771 literals and 89 documentation matches. What was respelled in this release: the generator sources with their regenerated products and 79 documentation examples. These counts were measured on `8f433399d`; the second freeze changed no spelling (only checker and product fixes landed). Rejecting the old spelling by name is planned for 0.1.15, not promised: it first needs the live old imports fixed (`src/drive.cx`, the package decoder `cx/runtime/package_decode.cx`, `tools/derive.cx`, `tests/run-batch.cx`) and the old `sys.io` import that the release smoke probe writes (`tools/release-ape.cx:237`), and the fixtures that deliberately test the old spelling must become named-rejection assertions.

(2) `extern char **environ` still reads NULL when a program declares it itself, includes neither `<stdlib.h>` nor `<unistd.h>` and calls no environment function (open defect, found while re-measuring the README; a fix is planned for 0.1.16). A second finding of the same re-measure: an undefined extern data symbol reads 0 with no link error (only function references are refused); also planned for 0.1.16.

(3) The README capability rows are UNMEASURED on 0.1.12 and 0.1.13: the 46-probe POSIX survey and the inline asm figure (4 of 17) have no runnable harness in the tree yet (planned tool-side units for 0.1.14). The spot probes are in the README: `sigprocmask(SIG_BLOCK)` now blocks, `regex.h` is present, `strings.h` is still refused.

(4) The registry compile-plan runner is not part of the default freeze roster; it is called explicitly after candidate construction. When a registration crosses a multiple of eight tools, the shard manifest is still created by hand or by `register --tool --sync` (an automatic fix is planned for 0.1.14).

(5) Per-target native results are recorded with the CI evidence at Y1. The failing and unmeasured batches are named in `release/evidence/0.1.13/expected-fail.tsv` and `release/evidence/0.1.13/expected-unmeasured.tsv`. The image and prior policy rows have an expiry of 0.1.14.

(6) This release was frozen twice. The first freeze (`dfe330635`) was withdrawn after the prerun found that the documented `-MT` and `-MQ` options were rejected because their dependency-target buffers were unbound in `src/drive.cx`. Commit `4af6c4406` fixed the defect before the second freeze. The deprecation warning also broke checks that compare diagnostic bytes, capture output in fixed buffers, or merge standard error into standard output. Commit `719a919b1` updated the affected checks and fixtures while retaining their diagnostic and exit-code assertions. The strict results come from the second chain and its prerun.

## Release process and next steps

(1) The release ran on branch `v0.1.13` in two freezes. The second freeze was based on `5fce17f13`, and chain construction and prerun used frozen source `62921e541`. The publishing candidate's commit includes the release policy and evidence added after the prerun. The CI and release records are filed at Y1 and Y2.

(2) Next versions as planned (not promises): 0.1.14 carries the first phase of nn slice migrations (routespan and the three-way tag classification of `cxmn_tag`); 0.1.15 carries the by-name rejection of `#pragma unisa`, after the live old imports and probes listed in the known gaps are fixed and the old-spelling fixtures are converted to named-rejection assertions; 0.1.16 carries runtime-library link and header defects (the `environ` guard and the undefined extern data symbol); 0.1.17 carries the static duplicate merge, starting with SHA-256.

## Install and first run

(1) Download `unisacc.com` and `SHA256SUMS` from the same [partnernetsoftware/unisacc release](https://github.com/partnernetsoftware/unisacc/releases/tag/v0.1.13), then check the digest and print the version:

```sh
test -f unisacc.com && shasum -a 256 -c SHA256SUMS --ignore-missing && sh ./unisacc.com --version
```

(2) Compile and run a C program, write a native executable, or run a cx tool:

```sh
sh ./unisacc.com hello.c
sh ./unisacc.com hello.c -o hello
sh ./unisacc.com tool.cx -- ARGS
```

Keep `--` before program arguments. The run cache key ends there, so changing the arguments can reuse the compiled tool. A cx file that imports library modules needs a `cxroot.tsv` in one of its parent directories (for example the checkout root).

The CI receipts are filed in `release/evidence/0.1.13/` at Y1.
