# unisacc 0.1.18 release notes

Final strict fold of the frozen candidate: 936 batches, of which 915 have a recorded run (913 PASS, 2 known failures) and 21 have no producer and were never run. Nine batches passed only on a retry. Cross-platform CI had not run when this text was written, and this document states no platform result.

Note: Development measurements below are from earlier Linux x86_64 development experiments. The unit-boundary and cJSON items under Known Gaps were measured on the frozen candidate; other gap observations include earlier public releases (such as 0.1.17).

## Release identity

| Item | Identity |
| --- | --- |
| Version | 0.1.18 (tag v0.1.18) |
| Previous public release | 0.1.17 (tag v0.1.17), APE SHA256 `9bcc1c9ce0ad2eefb7a5e3fe227e60a39831b99f534867678c1068101a55c024` |
| Previous release tag commit | `8ba191775b180b3b061e45650e63ed5c80ff60ca` |
| Freeze commit F | `9ea5e3dc27d9b68c21d4a706b5d4e27f5fb7cecd` |
| Source snapshot SID | `33eda3d546bf663be0f87b876f5b2e4fa2666b0a05e73136e75d69517d819a4e` |
| Candidate APE SHA256 (unisacc.com) | `82e067514b9d16cba7798c78b15e37af07bd23fae559b25670f7c74ef05f18d9` |
| Candidate APE size (bytes) | 9808616 |
| Package SHA256 | `3a599a86f92f6953a1de0ab0c680ae6dbcd7d2a541c36310180ee4f4d05f2ab3` |
| CI run ID and checkout | Not yet run; recorded in the evidence commit after CI. |
| Publication time and public asset readback | Recorded after publication in the evidence commit Y2. |

## Strict results

- The final fold has 936 batches: 913 PASS, 2 FAIL, and 21 UNKNOWN with no producer. The 913 and 2 are the 915 batches with a recorded run on the candidate APE; the 21 produced no run record and are not counted as passes.
- The 2 failures are count-class known gaps with the same counts as 0.1.17: `unit-boundary` at 7/2 (two failed assertions) and `realprog` at 3/0 (cJSON, see Known Gaps). Both were re-measured on the frozen candidate; the leaves are `count0.1.18-unit-boundary.tsv` and `count0.1.18-realprog.tsv` in the evidence directory.
- The 21 batches without a producer are `cx0-e2`, `cx-model-decode`, `illegal-action`, `link-sourceless-tu`, `p3-library-api`, `p3-library-members`, `p3-library-members-cxcodec`, `p3-library-members-cxruntime`, `ri-capture`, `ri-consumers`, `ri-flow-e3-absent`, `ri-flow-e3-empty`, `ri-flow-e3-missing`, `ri-flow-e3-to-lower`, `ri-standalone`, `run-comm`, `stream-e4-io-cc`, `stream-e4-o1`, `stream-prune-io-cc`, `stream-prune-library`, and `unipp2-reference`. They are the same 21 ids as in 0.1.17.
- Nine batches passed only on a second attempt after a first attempt returned no result (UNKNOWN, `rc=3`); see Qualification Retries.

## Candidate QA

A separate run on the candidate APE: `as-limit` (7 assertions), `cx-resolver` (16), and `runcache-root` (44) passed. `install-ape` was UNKNOWN on its first run (`transport=-1`, child timed out at 83 s). A second run with `install-ape` and `install-ape-split2` alone passed both (110 and 48 assertions). Both results are kept; the first UNKNOWN is not removed because of the later PASS.

## Recovery and rollback

The recovery plan is `release/rollback.txt`: return v0.1.18 to draft, set Latest back to v0.1.17, delete neither tag nor release, and revert forward on Y2, Y1, and X. Steps 6 (draft readback), 7 (CI), and 8 (public readback) were pending when this text was written.

## What Changed

### Faster Cross-Directory `-run` Caching
- Equivalent eligible `.cx` invocations without textual `#include` headers run by absolute path from another working directory, or from a second identical copy of the same source tree (with matching maps, `#pragma cx use` module dependencies, options, and inputs), now reuse the `-run` cache instead of recompiling from scratch.
- Cache keys anchor relative paths to the nearest ancestor `cxroot.tsv` of the source file, disable tree anchoring when `..` normalization is needed or when sources span multiple roots, bind `cxroot.tsv` contents, and keep `__FILE__`-dependent units pinned to their exact paths.
- The cache key format version was bumped to 16 so entries from earlier formats are invalidated rather than misread.

### Faster Core Executor
- Inlined common core executor actions on x86_64 and added the matching ARM64 implementation.
- Earlier Linux x86_64 development A/B measurements (e3 inference only on `tools/status.cx`, cache-disabled development objects, identical output SHA): 4.502 s -> 3.802 s and 4.439 s -> 3.691 s. Full compile/run wall times, ARM64 runtime, and release-candidate timings are in the published evidence files.

### Built-In Assembler and Viewer Size Guards
- The built-in `as`, `nm`, and `objdump` now refuse inputs exceeding 262,143 bytes and outputs exceeding 1,048,576 bytes with a non-zero exit and an error naming the limit, instead of silently truncating them.

### Safer POSIX First-Start Unpacking and Win64 PE Wrapping
- Fixed a race when multiple processes unpack the APE binary concurrently into an empty cache, rejected malformed or partial cache files, added a fallback to a usable executable private temporary directory when the cache is read-only or mounted `noexec` (with a named refusal otherwise), and preserved PE RVA/header/raw gap boundaries.
- Added `--host-pe` support to `ape-pack` to wrap unsigned cross-linked Win64 PE hosts within the supported PE32+ layout, without product metadata or model payload (PE/APE structure checked locally; not yet executed on Windows).

### Test Infrastructure and CI Gates
- Added prepared-tool declarations for repeated helper tools, expanded untimed prewarm coverage, and added POSIX cold-unpack race, Linux `noexec`, and native ARM64 workflow gates. Platform qualification results are in the published evidence files.

## Known Gaps

- Damaged package tail with warm cache: Known gap (observed on an earlier APE release in tested damaged-kernel variants; not yet re-measured on the frozen candidate). If a cached run already exists for a healthy APE, subsequent corruption of the appended kernel/package tail can return the cached artifact while cache-off refuses, because the fast product identity only reads the header prefix.
- Malformed execution model files: Known gap (observed in earlier development testing with deliberately malformed execution models; no identified path from normal C/`.cx` inputs, though reachability from source is not proven impossible).
- cJSON compilation: Known gap (measured on the frozen candidate in Linux x86_64 `realprog`, count 3/0: `cJSON.c:234:32: error: comparison of distinct pointer types`; outside the v0.1.18 fix set).
- Unit boundary: Known gap (measured on the frozen candidate: `unit-boundary` count 7/2, two failed assertions, same as 0.1.17; see the multi-unit and seven-argument items below).
- Undefined `extern` data in selected single-unit modes: Known gap (earlier Linux development observation: undefined external data symbols are not rejected in all single-unit compilation modes).
- Multi-unit count boundary: Known gap (earlier development probes with 129, 255, and 256 sources refused with `malformed unit frame`, while the 128-source fixture passed).
- `environ` symbol binding: Known gap (earlier Linux development probe: direct `extern char **environ` reference was not bound in the tested link mode).
- Calls with seven or more arguments between separately compiled `-c` objects: Known gap (Linux x86_64, measured in direct calls between unisacc and GCC objects with seven and eight integer arguments, on v0.1.17 and a v0.1.18 development build; also seen when unisacc `-c` objects are linked natively). The arguments are passed incorrectly. Final executables that unisacc links from its own `-c` objects with `-o` were not affected in the tested case. Other argument kinds, targets and argument counts were not measured.
- Platform coverage and limits: Windows uses the PE entry point rather than the POSIX shell unpacker, macOS x86_64/ARM64 use system `/bin/bash`, and the `noexec` mount check is a Linux-only fixture. Release-candidate qualification results across `lnx/x86_64`, `lnx/arm64`, `osx/x86_64`, `osx/arm64`, `win/x86_64`, and `win/arm64` are in the published evidence files.
- Textual `#include` headers in `-run` cache receipts: Known gap (observed in Linux x86_64 samples on v0.1.17 and an earlier v0.1.18 development candidate). In tested `.cx` invocations that include a textual header, running from another working directory recompiled rather than hitting the `-run` cache because textual header paths are recorded relative to the current working directory.

## Qualification Retries

Nine batches passed only on a second attempt after a first attempt produced no result (UNKNOWN, `rc=3`): seven `netregen` variants (an old-product-material race), `pragma-spelling` (prebuild budget), and `opt-frame4-o2-negative-label` (cause not established); the first attempts remain in the strict evidence, and 21 batches were never run.
