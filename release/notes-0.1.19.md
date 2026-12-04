# unisacc v0.1.19 release notes

Final strict fold of the frozen candidate: 965 batches, of which 944 have a recorded run (942 PASS, 2 known failures) and 21 have no producer and were never run. Five batches passed only on a retry.

This release is about build speed and the development fast path and adds no new capability. Product output bytes are intended to stay unchanged, with one stated exception (strdup, below). No speed claim is made about the frozen candidate: no timing comparison was measured on it.

## Release identity

| Item | Identity |
| --- | --- |
| Version | 0.1.19 (tag v0.1.19) |
| Previous public release | 0.1.18, APE SHA256 `82e067514b9d16cba7798c78b15e37af07bd23fae559b25670f7c74ef05f18d9` |
| Freeze commit F | `42ad7b0f0b5ca838e9835608fd768273456ccab4` |
| Candidate APE SHA256 (unisacc.com) | `9182485735a8e6774df6baf17fc93a4bf8789abfa786c9144ef2e63b73c8214b` |
| Candidate APE size (bytes) | 10482820 |
| Package SHA256 | `7f35514b36a67c416243bb4e98509218d06fba410ebe0a4d3dfba6b5513b7bfb` |

## Strict results

- 965 batches: 942 PASS, 2 FAIL, 21 UNKNOWN with no producer. Failures and unknowns are not counted as passes.
- Failures, with counts as recorded by the batch runner: `unit-boundary` 7/2 and `realprog` 3/0, the same counts as in 0.1.18.
- The 21 batches without a producer are the same ids as in 0.1.18: `cx0-e2`, `ri-capture`, `ri-consumers`, `ri-standalone`, `ri-flow-e3-empty`, `ri-flow-e3-absent`, `ri-flow-e3-missing`, `ri-flow-e3-to-lower`, `p3-library-members`, `p3-library-members-cxcodec`, `p3-library-api`, `stream-e4-io-cc`, `stream-prune-io-cc`, `stream-e4-o1`, `stream-prune-library`, `p3-library-members-cxruntime`, `cx-model-decode`, `illegal-action`, `run-comm`, `link-sourceless-tu`, `unipp2-reference`.
- `check-gen-all-pass`, `check-gen-all-ready`, `opt-frame4-o1-negative-label`, `opt-frame4-o2-negative-eof` and `opt-frame4-o1-positive` returned no result on the first attempt (UNKNOWN, rc 3) and passed on a retry; the first attempts remain in the strict evidence. The cause of the first attempts was not diagnosed.
- The developer-tool batches `devfast` (all shards), `devfast-pg`, `devbatch`, `devbatch-launcher-material` and `bad-package` (18 batches) each passed a separate qualification run on this candidate before the strict run.

## Earlier candidates of this version

- An earlier freeze point failed `devfast`, `devfast-pg` and `devbatch`; the fixes changed developer tools and tests only.
- The candidate with APE SHA256 `29b46f6a80d8f3accba928227e8f29486182952d109496125fc845e18cfd1eb5` failed `stream-pipe` on both macOS cells of candidate CI (run 47272184391) and was never published. The fix is described below.

## Candidate QA

`as-limit`, `runcache-root`, `cx-resolver`, `install-ape` and `install-ape-split2` passed on the candidate APE, one run each. On an earlier candidate, `cx-resolver` failed once on the timing assertion `run-hot-dir-within-1.2x` (ratio 1.222, loaded host) and then passed twice.

## What changed

- Native kernel: stream-receipt digests of large blocks use the native kernel SHA, resident model caching moved into a runtime module, and ten models are carried in the natively compiled kernel image. Plain (non `-funit`) unit objects no longer carry a `.unisa.tape` section.
- Development fast lane (`devfast`, `devbatch`): a runner that reuses a batch contract with incremental planning, checked formatting in launcher modules, run deadlines and an environment classification table. `devsvc-core` receive and wait no longer depend on the FFI package, and about 1700 lines of index derivation moved to a separate module.
- Compiler planning and run cache: hash chains replace linear symbol scans, canonical paths are memoized per plan, split run objects are keyed by header and module content, and the affected-test selector is faster.
- `strdup` in units compiled by unisacc was forwarded to the host libc while `free` is the runtime allocator. The fix changes object bytes of units that use `strdup`. Byte comparison of other units against the previous release was not run on the frozen candidate.
- macOS launcher fix: on hosts without `/proc`, the APE shell launcher printed an extra redirect error on stderr at every start. The three affected redirections were reordered (`2fbd14433`).
- Test infrastructure: install-recovery fixtures, child reaping checks, preparation-summary binding and a native-kernel evidence verdict tool. The development-plan cap on hand-edited product-input files was raised from 8 to 22 after the scope was declared; this is a limit raised to fit the work, not a measurement.

## Known gaps

- `unit-boundary` 7/2: builds with 255 and 256 sources are refused with `malformed unit frame`. The failing assertions are the same as in 0.1.18.
- cJSON compilation (`realprog` 3/0): `cJSON.c:234:32: error: comparison of distinct pointer types`, the same message as in 0.1.18.
- 21 batches have no producer, were never run and are not counted as passes.
- Calls with seven or more arguments between separately compiled `-c` objects may pass arguments incorrectly (measured on Linux x86_64 development builds of earlier versions; not re-measured here).
- Damaged package bytes with a warm run cache may still return a previously cached `-run` result (carried from 0.1.18, not re-measured).
- Sweep batches outside the prerun, and the Linux speed of the native-kernel changes, were not measured on the frozen candidate. Formal-chain net equality for the models changed in this release is not shown by this document.
- arm64 has no native kernel translation; arm64 runs use the previous execution path.
- Windows `.cx` cross-compile with `-b lnx/...` (carried from 0.1.18) was not re-measured; treat it as open.
- Also carried from 0.1.18 and not re-measured: malformed execution model files, undefined `extern` data in selected single-unit modes, `environ` symbol binding, and textual `#include` headers in `-run` cache receipts.
- The v0.1.x closure gate is not met; remaining closure items moved to v0.1.21 with unchanged criteria.
- No comparison with bun, Python or Node was measured.
- A user-defined `strdup` must be written directly in the C source file that uses it; definitions produced by a macro, brought in by `#include` or by `-include` are refused (as stated in the version plan; not re-measured here).

## Platform checks

On the candidate APE and commit F, the `native-kernel-ci` workflow (run 47280387964) and the `candidate-native-qualification` workflow (run 47280392768) both succeeded. Sub-checks that the run logs mark NOT_RUN are not claimed: among them the Windows POSIX-only parts of the stdio and stream-pipe checks, the Windows fixed-base check and the previous-release APE comparison. `native-kernel-ci` covers native-kernel evidence only, not `.cx` compile evidence for Windows. Candidate CI runs again against the release draft before publication; that run is recorded in the evidence files.

## Recovery

The recovery plan is `release/rollback.txt`: return v0.1.19 to draft, set Latest back to v0.1.18, delete neither tag nor release, and revert the release records forward. Draft readback and public readback were pending when this text was written.
