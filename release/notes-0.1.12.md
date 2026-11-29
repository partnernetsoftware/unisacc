# unisacc 0.1.12 release notes

unisacc 0.1.12 addresses tooling and test gaps from 0.1.11, fixes three instances of undefined behavior in cryptographic code, and lets the compiler front end accept both `#pragma cx` and `#pragma unisa`. The previous public release is 0.1.11. Overall verdict is NOT_QUALIFIED pending the formal evidence.

## Release identity

| Item | Identity |
| --- | --- |
| Version branch | `v0.1.12` |
| Freeze commit | 203a756934e1f57bed05e730f61ba6243bc753a2 |
| Freeze base | `b694c2bd51bf0119c213d8fbc19571fff357a233` |
| Source snapshot SID | 9dd21a4adfd8a81fa514ef59d79fd9dbddcc9b74eac023b36f05bb47af42e7a0 |
| Candidate APE SHA256 (unisacc.com) | 924b684a22cf594242486fb1b99612eba5f7812c45a8a8a375eae1eddfd7f7b9 |
| Candidate APE size (bytes) | 9719592 |
| Packaging revision | 203a756934e1f57bed05e730f61ba6243bc753a2 |
| CI run ID and checkout | Recorded with the CI evidence at Y1. |
| Public asset readback | Recorded after publication in the evidence commit Y2. |
| Final release decision (Y2) | Recorded after publication in the evidence commit Y2. |
| pkg.bin | 2f57286695502e49747fe1f18950bf7e771c5fef7613cb41d4f19df630669e32 |
| slice-win-arm64 | 6288b74cb344dc817f49d8260b959eabc2279be1843a65725270429a05c628ad |
| SHA256SUMS | 9f176ccd9246f50b985a77b928e0c89fd51085337e9b25e33fde35d78d71a3d5 |

## Product changes

| Change | Reviewed evidence |
| --- | --- |
| Front-end pragma compatibility | `92d6ca609` makes `cx/compiler/cxmod.cx`, `cx/cx0/plan.cx`, and the generated `src/cxmod.c` recognize both spellings. Existing diagnostics are unchanged. `check-cxmod-tri` passed 30 core and 22 export checks. The generated C front end projected back to its .cx source exactly. Four mutation controls and near-spelling cases checked exact keyword matching. |
| Big-integer borrow | `97c439b3d` widens `borrow` to `long long` before shifting it left by 32 in `ext/crypto/bn.cx:199`. Host GCC and Clang comparisons exposed incorrect modular exponentiation and RSA results under the old code. The unisacc build outputs compared in review were byte-identical. |
| X25519 carry | `97c439b3d` replaces a signed left shift of a negative value with an unsigned shift and conversion back in `ext/crypto/x25519.cx:33`. Object bytes matched in all 12 comparisons across six targets. |
| DER lengths | `97c439b3d` switches four-byte length accumulation to unsigned arithmetic in `ext/crypto/der.cx:41` and preserves the `-ERANGE` check after conversion back. The cross-target fixture checks that length bytes `84 80 00 00 01` return `-EINVAL`. Linux and macOS objects matched in the comparisons. Objects for `win/x86_64` and `win/arm64` change by design. |
| Rotate and decode contracts | `ac889f5de` documents that `cs_ror`, `cs_rotl32`, and `xs_rot` accept rotation counts from 1 through 31 and that `fastdecode` requires `bitcnt < 8` on entry. Non-comment tokens matched. Four checks across six targets produced 24 byte-identical object comparisons. |

## Tooling for developers

(1) Tools and checks share `tools/cxlib/pragmaword.cx` to parse both spellings. The three counts for the dependency set used to build the product stayed at 1733/18/1852, and batch selection matched before and after integration. Generators still emit the old spelling during the compatibility period. See `881439518`, `7b9e7046d`, and `50b615759`.

(2) The `gcc_cx` and `clang_cx` host drivers forward `-fsanitize`, `-fno-sanitize`, `-coverage`, and `-flto` to the link step. They skip the prelude PCH under sanitizers and offer `--cx-safe` for warnings plus address and undefined-behavior sanitizers. See `7c33852df`.

(3) Single-node `devsvc x` requests now clean up unregistered descendants on normal exit, timeout, and cancellation. Registered service instances and background jobs are exempt by PID and kernel start time. Follow-up checks cover a stale start time and a missing registration directory. The registered batch passed 13 assertions. Single-node `flow` remains outside this cleanup coverage. The exemption relies on callers following the registration contract. See `47d052b59` and `adda19e88`.

(4) Prerun preparation now adds the applicable shards and witnesses together and checks parity with the release gate. The release gate retains the `prior` class from 0.1.11. Each entry must bind to the published 0.1.11 APE and match the candidate's failure signature on the same frozen test tree. The gate verifies the evidence digest and records the result as FAIL. The `release-exec-p` check shard is now registered. See `3c7ef4d40` and `0a003bd81`.

(5) In 0.1.11, `clock-targets` and `source-bom` exceeded the 55-second window. Each now has two shards and a check that verifies their combined coverage. The budget remains 55 seconds. The source-bom shards and combined check took 7.7, 2.7, and 4.9 seconds in development. In the final fold they passed with 18, 17, and 1 assertions, respectively. The clock-targets shards, combined check, and parent batch timed out and remained UNKNOWN. See `ee0b22c1d` and `0a003bd81`.

(6) The `nets` batch became eligible to run with prepared inputs in 0.1.11. This release adds checks for consistent admission across package-material generation, daily preparation, and nightly batch selection. PREPARED means the batch is eligible to run. See `d9fb62851` and `d11af17eb`.

(7) The Linux arm64 qualification entry returns to `tests/lnx-arm64-native-ci.cx`, replacing the special tool mode used in 0.1.11. It carries forward the 21 named passes, four skips, and receipt binding. The registered check with prepared materials passed 29 assertions with zero failures in a 48-second cold run. Formal native CI timing remains UNMEASURED. See `eca626eb3`.

## Tests and checks

| Batch | Development and final candidate evidence |
| --- | --- |
| `stream-e1-lex-tokens`, `stream-e1-lex-bytes`, `stream-e1-lex-refusals` | 225, 495, and 877 assertions passed, respectively. The token and byte checks derive the 69-token domain from its table and retain malformed inputs. The refusal batch verifies E1 diagnostic frames, E3 rejection, and recovery under the same candidate. See `c269b8da4` and `78f832ab6`. |
| `cx-deflate` | 14 assertions passed using the real module path. See `d59bb0902`. |
| `cx-model-lifetime`, `cx-model-lifetime-runtime` | 7 and 3 assertions passed, respectively, covering release, zeroing, and slot identity. See `d59bb0902` and `53b4b66fd`. |
| `lower-fnreuse` | 14 assertions passed. The check identifies `main` and `__init` as the two differing segments. See `1e6c922d6`. |
| `unitobj` | 22 assertions passed after the probe removed declarations that conflicted with the implicit runtime. See `ee0b22c1d`. |
| `examples-smoke` | 0.1.11 recorded this batch as an expected failure. For 0.1.12, the fib test now expects 832040. Restoring 55 made the original stdout assertion fail on its own. The final candidate passed 19 assertions. The fix originated in `919b22c62` and entered the 0.1.12 tree in `d1ba9832c`. |

Qualification at the first freeze (`f50836a757b8f389d73c6f4afd8cfea8a6e46d4a`, base `0b05f701454a0dc2d91e027dcf60dc82d1674e34`) exposed a missing daily compile test entry for `tests/release-prep-runner.cx`, which `6d42a78c1` adds and `d15a6f4ca` carries into the new freeze.

The same run found a broken input binding for the source bill-of-materials check, which `3cce8bbdf` fixes by resolving `source-bom-tool:path` to `tests/check-source-bom.cx` and `d15a6f4ca` carries into the new freeze.

## Strict evidence

897 batches: PASS 852, FAIL 20, UNKNOWN 25, INVALID 0.

The strict-evidence check in the release-gate dry run reported `rows=881` and `expected_fail=21`.

## Known gaps and unmeasured results

(1) The initial freeze exposed the daily compile table and source bill-of-materials defects described above. The CI evidence at Y1 records the Linux arm64 native outcome, the candidate binding, and the results for the other targets. Native timing is UNMEASURED.

(2) The expected-failure policy records ten Windows arm64 image fingerprint exceptions carried forward from 0.1.10. The five cases are `small`, `nested`, `multi`, `module`, and `boundary` in each of the `netregen-*-win-arm64` and `netregen-opt-*-win-arm64` families. Each expires at `0.1.13`. The policy also records two expected assertion counts, in pass/fail order: `realprog` at 3/0 and `unit-boundary` at 7/2. The policy file is `release/evidence/0.1.12/expected-fail.tsv`.

(3) Eight batches reproduced failures found with 0.1.11 on the same test tree: `nets`, `cx-process-group-osx`, `cx-l0-sys-net`, `cx-l0-sys-spawn`, `cx-l0-sys-sig`, `bad-package`, `constexpr-sizeof`, and `ext-net-httpd`. For `nets`, the first diagnostic matched. The parser's reference vocabulary has 69 tokens, while the model has 68. A fix is planned for 0.1.13.

(4) The evidence records 21 leaves whose required test inputs had no producer, three leaves for test windows that timed out, and one parent evidence leaf for those timeouts.

(5) Workflow write-permission checks will be extended beyond the literal `contents: write`. Equivalent forms such as `write-all`, quoted values, and permissions at other YAML scopes still lack coverage. The automated measurement collector moves to 0.1.13 to test applying results, tie measurements to the tested commit and repository, verify the end of the evidence log, and fit the collection budget. Automated collector acceptance remains UNMEASURED. Automatic capture of the first diagnostic and the remaining tests for prior failures are also deferred.

(6) The release-text tooling's mutation gate scored 0.62 against a 0.60 minimum and exercised all 15 targeted functions, with the separate mutation-quality assessment recorded as INCONCLUSIVE.

## Release process and next steps

(1) Release integration ran on branch `v0.1.12`, merging main up to `eca626eb3` before recording the release slot and initial freeze.

The build chain and prerun ran on frozen source `d82a76d55da88ee60299612937c55a19e8b755a3`, followed by four commits for release tooling, test registration, and evidence, then one commit updating the rollback record.

(2) Tooling support for both pragma spellings landed in three commits covering core tools, other parsers and checks, and registered tests. The parser checks exercise real tool entry points. See `881439518`, `7b9e7046d`, and `50b615759`.

(3) New cx sources can use `#pragma cx use text.text`. The full source rewrite to `#pragma cx` is scheduled as the first commit on main after 0.1.12 is public and installed as the compiler used to build the repository. The installation check requires `ROOT_CURRENT PASS` and a real compile probe that imports `text.text` with `#pragma cx use` and calls `tx_len`. The plan is to warn on the old spelling in 0.1.13 and reject it with a named diagnostic in 0.1.14 once the participating repositories have cleared their remaining uses. The release commit includes the follow-up plan at `plans/v0.1.13-plan.md`.

## Install and first run

(1) Download `unisacc.com` and `SHA256SUMS` from the same [partnernetsoftware/unisacc release](https://github.com/partnernetsoftware/unisacc/releases/tag/v0.1.12). The layout also includes `pkg.bin`, `slice-win-arm64`, `tapemode.so`, `m53.tapeslice`, `tape-manifest.tsv`, `build.json`, and `unisacc.com.build.json`. Most users need only `unisacc.com`. Keep the previous release files. To roll back, restore the previous 0.1.11 assets and repeat the checksum and version checks. See `release/rollback.txt` for withdrawal. The command below should report `unisacc 0.1.12` after the checksum check succeeds.

```sh
test -f unisacc.com && shasum -a 256 -c SHA256SUMS --ignore-missing && sh ./unisacc.com --version
```

(2) Compile and run a C program, write a native executable, or run a cx tool:

```sh
sh ./unisacc.com hello.c
sh ./unisacc.com hello.c -o hello
sh ./unisacc.com tool.cx -- ARGS
```

Keep `--` before program arguments. The run cache key ends there, so changing the arguments can reuse the compiled tool. A `cx` wrapper on `PATH` can run `sh /path/to/unisacc.com "$@"`.

The CI receipts are filed in `release/evidence/0.1.12/` at Y1.
