English | [Chinese](README_zh.md)

> **DEPRECATED (2026-12-10).** unisacc is no longer developed. Its compiler and its neural-network (nn) arm are being merged into the **cx** repository: https://github.com/partnernetsoftware/cx . Use cx for new work. The last public unisacc release is v0.2.16; it stays available on the releases page but receives no further fixes. Unfinished work is kept, unmerged and not qualified, on its version branches (v0.2.18 to v0.2.21). After the migration, this repository's full content moves to the `deprecated` branch and `main` keeps only this notice.

<!--
maintenance: keep README.md and README_zh.md in lockstep: same section ids in the same order, same link targets, same table rows; edit both in the same commit.
section correspondence (id -> English heading -> Chinese heading):
  what     -> unisacc            -> unisacc
  builtin  -> Built-in capabilities
  download -> Download and verify
  commands -> Common commands
  index    -> Index
  targets  -> Targets
-->

<a id="what"></a>
# unisacc

A C99 compiler for six targets, {Linux, macOS, Windows} x {x86-64, arm64}: its own encoder writes ELF, Mach-O (ad-hoc signed) and PE directly, it is self-hosting, and the whole product is a single file, `unisacc.com`. The default product is model-driven: fact tables -> generators -> transition/action programs executed on a generic VM; nothing is trained. The current version, its qualification status and known gaps are not on this page; see the prd documents in the table below and the releases page.

We believe many existing C99 and POSIX projects can benefit from Rust's design ideas without migrating to Rust. We use neural networks (NNs) to implement compiler logic while keeping the project in the C99 and POSIX ecosystem. In cx, we learn from Rust's approach to modularity and memory safety. We make module boundaries, ownership and lifetimes explicit, and use runtime checks for handles and bounds.

<a id="builtin"></a>
## Built-in capabilities

Measured on 2026-11-29 with the installed `unisacc 0.1.12` (the public v0.1.12 build, APE 9719592 bytes, sha256 recorded in `release/evidence/0.1.12/`; Linux x86-64 host). Items marked UNMEASURED were not re-run on 0.1.12. v0.1.13 is in progress and is not described on this page. For the 0.0.83 fixes see [release/notes-0.0.83.md](release/notes-0.0.83.md). Details: [prd.md (section 1)](prd.md), [docs/readme-detail.md (section 2)](docs/readme-detail.md).

| Capability | What it is | Measured state and limits |
|---|---|---|
| (1) Built-in libc | The C99 headers and library bodies travel inside `unisacc.com`; no host libc headers are needed. `-ftrim-libc` (default) keeps only the bodies a program reaches. | Missing: `strings.h` (refused with `no such file for #include`). `regex.h` is present: an include plus one `regcomp` call work on 0.1.12 (spot probe, not a regex survey). On Linux the library calls the kernel directly. |
| (2) Built-in POSIX subset | On Linux and macOS: `unistd.h`, `sys/stat.h`, `fcntl.h`, `poll.h`, `termios.h`, `dirent.h`, processes and `sys/wait.h`, IPv4 sockets, `netdb.h` without DNS, time functions. Windows refuses these headers by name. | POSIX survey (46 probes byte-compared with gcc): 17/29 fully pass, 2 behavior defects (`sigprocmask(SIG_BLOCK)` did not block; `extern char **environ` is NULL), 10 refused or missing. Threads, sync, atomics and TLS are not implemented. Inline asm: 4/17. UNMEASURED on 0.1.12: these figures (including the two defect names) are 0.0.82 measurements and no survey harness is in the tree yet. Spot probes on 2026-11-29 (0.1.12): `sigprocmask(SIG_BLOCK)` now blocks (same result as gcc). `extern char **environ` is still NULL when a program declares it itself, includes neither `<stdlib.h>` nor `<unistd.h>` and calls no environment function (open defect; it is non-NULL with either header or any `getenv` call, and always non-NULL under gcc). Basic `__asm__` and non-whitelisted attributes are named refusals since 0.0.83. |
| (3) cx | A C extension: `#pragma cx module NAME` and `#pragma cx use MOD[::sym [as alias]]` instead of `#include`; layered library `sy_*`, `mm_*`, `tx_*`; runtime (not compile-time) ownership and bounds checks. | Spec: [prd_cx_spec.md](prd_cx_spec.md), [prd_cx.md](prd_cx.md). The module name must equal the file stem. |
| (4) Script mode | `-run` is the default: a `.c` or `.cx` file is compiled in memory and run, nothing is written to disk. Arguments for the program go after `--`. | `-o` writes a file only when asked. |

Also: one APE file runs on Linux and macOS (x86-64, arm64); it writes ELF, Mach-O and PE for six targets; `-c` and `-S` give objects and assembly.

Real runs (0.1.12, 2026-11-29; the cx example needs a `cxroot.tsv` in an ancestor directory of the file, for example the unisacc checkout root):

```text
$ sh ./unisacc.com --version
unisacc 0.1.12
$ sh ./unisacc.com h.c a b          # h.c prints argc
hello c argc=3
$ sh ./unisacc.com hello.cx -- a b  # #pragma cx use text.text::tx_len
hello cx argc=3 len=5
$ sh ./unisacc.com h.c -o h && ./h x
hello c argc=2
$ sh ./unisacc.com h.c -b win/x86_64 -o h.exe   # file: PE32+ executable (console) x86-64
```

<a id="download"></a>
## Download and verify

Releases page: <https://github.com/partnernetsoftware/unisacc/releases>. Download `unisacc.com` and the `SHA256SUMS` file from the same page, verify, then use:

```sh
shasum -a 256 -c SHA256SUMS --ignore-missing   # only checks the files you downloaded
```

To uninstall, delete the downloaded files; to roll back, restore the files of the previous release. How to launch on macOS and Windows, and what has been tested there, is written in each release's notes.

<a id="commands"></a>
## Common commands

```sh
sh ./unisacc.com hello.c [args]               # default -run: compile in memory and run
sh ./unisacc.com hello.c -o hello             # write a native executable
sh ./unisacc.com hello.c -b osx/arm64 -o hello # choose a target
sh ./unisacc.com -E file.c                    # preprocess only; for -c/-S objects and tape behavior see the manual (docs/readme-detail.md)
sh ./unisacc.com tools/FILE.cx -- ARGS        # tools and scripts are .cx, also -run by default
sh ./unisacc.com tests/run.cx -- --smoke      # test entry; also --all, --list
```

<a id="index"></a>
## Index

Reading order for newcomers (by role; every other file is on demand, not a front page):

- Users: this page -> clauses and limits in [prd_spec.md](prd_spec.md), [prd_release.md](prd_release.md).
- Contributors: this page -> [prd_arch.md](prd_arch.md) -> [prd.md (section 2, capability quick reference)](prd.md) -> for `.cx` read [prd_cx_spec.md](prd_cx_spec.md), structure questions in [prd_cx.md](prd_cx.md) -> terms in [docs/glossary.md](docs/glossary.md) -> current version in [plans/INDEX.md](plans/INDEX.md).
- Agents: [AGENTS.md](AGENTS.md) -> [prd_mempalace.md](prd_mempalace.md) -> [prd_cx_spec.md](prd_cx_spec.md) -> [plans/devsvc.md](plans/devsvc.md); numbers in [prd_hist.md](prd_hist.md) and [docs/readme-detail.md](docs/readme-detail.md) are frozen, not current status.
- Releasers: [prd_mempalace.md](prd_mempalace.md) -> [prd_release.md](prd_release.md) -> release tool rows in prd.md 2 -> current version plan in [plans/INDEX.md](plans/INDEX.md).

One hop to each destination. Link targets are Chinese documents; the anchors are unchanged.

| Topic | Where |
|---|---|
| Current status, thinking tree (read first every round) | [prd_mempalace.md](prd_mempalace.md) (formerly prd.md 9.1) |
| Memory palace (the single index of all entry points) | [prd.md 9.2 entry index](prd.md) |
| Build and chain tools, capability quick reference | [prd.md (section 2, capability quick reference)](prd.md) |
| Tests, ratchets (13), batches | [prd.md (section 2.2, tests)](prd.md), [prd.md (section 7, test suite design)](prd.md), [tests/README.md](tests/README.md) |
| Structure: five layers, six slices, seven streams, eighteen nets, executor | [prd.md (section 3, structure)](prd.md) |
| Architecture and how files relate | [prd_arch.md](prd_arch.md) |
| Repository layout and "I want to do X, where do I go" | [prd.md section 8.1](prd.md#repo-map) |
| The cx language and cx-side structure | [prd_cx.md (section 0, cx core PRD)](prd_cx.md), [cx/spec.md](cx/spec.md), [docs/cx/prd.md](docs/cx/prd.md) |
| cx design documents | [design-core](docs/cx/design-core.md), [stability](docs/cx/stability.md), [ref-cpython](docs/cx/ref-cpython.md), [ref-node](docs/cx/ref-node.md), [ref-quickjs](docs/cx/ref-quickjs.md), [ref-rust](docs/cx/ref-rust.md) |
| Release process and CI handbook | [prd_release.md (section 1, release chain)](prd_release.md), [release/README.md](release/README.md) |
| Past releases and history | [prd.md 9.2 entry index](prd.md), [prd_hist.md](prd_hist.md) |
| Toolchain internals (object files, assembler, linker) | [docs/toolchain.md](docs/toolchain.md), [tools/kernels.md](tools/kernels.md), [tools/packages.md](tools/packages.md) |
| Formats and interoperability | [docs/tapebin-v1.md](docs/tapebin-v1.md), [docs/host-interop.md](docs/host-interop.md), [docs/glossary.md](docs/glossary.md) |
| Task board, ledger, workflow | [prd_mempalace.md](prd_mempalace.md) (the only coordination entry; `archive/agentwork-retire-2026-11/` is retired, history only) |
| Agent working rules | [AGENTS.md](AGENTS.md) (`CLAUDE.md` is a symlink to it) |
| Current version plan and release notes | [plans/INDEX.md](plans/INDEX.md) (current version plan row), [release/README.md](release/README.md) |
| Prior-work survey | [research/prior-art.md](research/prior-art.md) |
| Detailed usage manual and known-limits reference: all options, headers, `-c`/`-S`/objects and archives | [docs/readme-detail.md (section 2, usage manual)](docs/readme-detail.md), [docs/readme-detail.md (section 7, known limits)](docs/readme-detail.md), Chinese original [docs/readme-detail_zh.md](docs/readme-detail_zh.md) |
| Frozen historical notes: decision-net tables, old test-suite table, corpus observations, C99 coverage table | [docs/readme-detail.md](docs/readme-detail.md), Chinese original [docs/readme-detail_zh.md](docs/readme-detail_zh.md) |

<a id="targets"></a>
## Targets

| System | x86-64 | arm64 |
|---|---|---|
| Linux | yes | yes |
| macOS | yes | yes |
| Windows | yes | yes (via `slice-win-arm64` and `pkg.bin`, see the release notes) |

Qualification and untested scope of each target are defined only by the releases page and prd_release.md; this page does not claim native Windows self-hosting.
