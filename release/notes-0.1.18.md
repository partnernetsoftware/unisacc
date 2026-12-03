# unisacc v0.1.18 Release Notes

Note: Development measurements below are from earlier Linux x86_64 development experiments; known-gap observations include earlier public releases (such as v0.1.17). Release-candidate and cross-platform qualification results are in the published evidence files.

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
- cJSON compilation: Known gap (observed in Linux x86_64 `realprog` on the v0.1.18 development candidate: `cJSON.c:234:32: error: comparison of distinct pointer types`; outside the v0.1.18 fix set).
- Undefined `extern` data in selected single-unit modes: Known gap (earlier Linux development observation: undefined external data symbols are not rejected in all single-unit compilation modes).
- Multi-unit count boundary: Known gap (earlier development probes with 129, 255, and 256 sources refused with `malformed unit frame`, while the 128-source fixture passed).
- `environ` symbol binding: Known gap (earlier Linux development probe: direct `extern char **environ` reference was not bound in the tested link mode).
- Calls with seven or more arguments between separately compiled `-c` objects: Known gap (Linux x86_64, measured in direct calls between unisacc and GCC objects with seven and eight integer arguments, on v0.1.17 and a v0.1.18 development build; also seen when unisacc `-c` objects are linked natively). The arguments are passed incorrectly. Final executables that unisacc links from its own `-c` objects with `-o` were not affected in the tested case. Other argument kinds, targets and argument counts were not measured.
- Platform coverage and limits: Windows uses the PE entry point rather than the POSIX shell unpacker, macOS x86_64/ARM64 use system `/bin/bash`, and the `noexec` mount check is a Linux-only fixture. Release-candidate qualification results across `lnx/x86_64`, `lnx/arm64`, `osx/x86_64`, `osx/arm64`, `win/x86_64`, and `win/arm64` are in the published evidence files.
- Textual `#include` headers in `-run` cache receipts: Known gap (observed in Linux x86_64 samples on v0.1.17 and an earlier v0.1.18 development candidate). In tested `.cx` invocations that include a textual header, running from another working directory recompiled rather than hitting the `-run` cache because textual header paths are recorded relative to the current working directory.

## Qualification Retries

Nine batches passed only on a second attempt after a first attempt produced no result (UNKNOWN, `rc=3`): seven `netregen` variants (an old-product-material race), `pragma-spelling` (prebuild budget), and `opt-frame4-o2-negative-label` (cause not established); the first attempts remain in the strict evidence, and 21 batches were never run.
