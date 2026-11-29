# P3 lane notices: apps/csih and ujs (pragma spelling rewrite)

Notice only. No window exists for these lanes, so this file is the notice; it lives in the tree so the lane maintainers find it.

## Common facts

- The spelling `#pragma unisa` is being replaced by `#pragma cx`. unisacc v0.1.12 is public and accepts both spellings (double recognition in the front end and in the tool parsers); the installed root is 0.1.12.
- The compiler warning in v0.1.13 (in progress) already prints the old-spelling notice at build time. v0.1.14 is planned to reject the old spelling by name. Until then both spellings compile.
- Tool: `tools/pragma-respell.cx` (landed in v0.1.13): dry run by default; `--write` only after a dry run whose counts you checked. Options: `--dry-run|--check|--write [--mode directives|literals|docs|all] [--include DIR] [--exclude DIR] [--root DIR] [--compiler APE] [--details]`. Modes: `directives` rewrites `module`/`use`/`dock` directive lines; `literals` rewrites old spelling inside string literals of checkers and generators; `docs` rewrites prose mentions.
- Rule of thumb for scanners: any check that greps for the old spelling must accept both spellings during the window, and any length passed with a spelling literal must be recomputed (the tool changes the text, not a hard-coded length such as `tx_prefix(t, tl, "#pragma unisa dock", 18)`).
- Done elsewhere as examples: cx-pkgs (17 files, 101 directives, one commit, six checks green); moltbaby (390 files, 2302 directives plus generator and checker sites in the same commit).

## apps/csih (maintainer only; the unisacc side does not edit it)

- Scope: about 135 `.cx` files, about 731 directive lines under `apps/csih`; no logic change.
- Run (maintainer, from the unisacc tree): `sh ./unisacc.com tools/pragma-respell.cx -- --dry-run --mode directives --include apps/csih`, compare counts, then `--write`; then the same with `--mode literals` and read every changed literal (probes that assert the spelling).
- Verify: no `#pragma unisa` left in `apps/csih` except documented history; run the csih test suite on the rewritten tree.
- Rollback: keep it as one commit; `git revert <commit>`.

## ujs (paper B lane: notice only, no action on the unisacc side)

- Scope: about 633 `.cx` files, about 2387 directive lines under `ujs`. The unisacc side will not edit `ujs`.
- Run (ujs maintainer, on the ujs branch, at their own timing): same tool with `--include ujs`, dry run, compare, `--write`, one commit.
- Verify: no `#pragma unisa` left in `ujs`; the ujs self-checks. Rollback: `git revert <commit>`.

## Respell hazards (read before `--write`)

The tool is mechanical; code that depends on the spelling is not. Found in moltbaby, each with a grep (run from the tree root, exclude archives and historical patches):

1. Literal mode leaves length constants stale: `tx_prefix(t, tl, "#pragma cx dock", 18)` after the rewrite (the literal is 15 bytes, not 18; `unisa` is 3 bytes longer than `cx`). Find: `git grep -nE '"#pragma (unisa|cx)[^"]*"[[:space:]]*,[[:space:]]*[0-9]+' -- '*.cx'`.
2. Scanners that search only the old spelling (for example a caller scan for `unisa use lib.X`): after the rewrite every unit looks unreferenced. Find: `git grep -nE '"[^"]*unisa (use|module|dock)' -- '*.cx' '*.sh' '*.ts' '*.py'`. Search both spellings during the window.
3. Absence assertions become vacuous (they assert the old spelling is absent and can never fail again). Find: `git grep -nE '!\s*[a-z_]*(contains|find|has|strstr)[a-z_]*\(.*(unisa|cx) (use|module|dock)' -- '*.cx'`. Assert both spellings absent.
4. Generators that emit the old spelling into generated files, fixtures and tables that quote it: `git grep -nl 'pragma unisa' -- '*.tsv' '*.txt' '*.golden' '*.json' '*.md'`; rewrite documentation, regenerate generated output, keep historical evidence.
5. Content hashes (package indexes) change with every rewritten file: recompute in the same commit. Removing unused imports shifts line numbers: do it as a separate step.
Full list with fixes: the hazards note maintained with the tool (`pragma-respell-hazards`); during the window both spellings compile, v0.1.14 rejects the old one by name.

Questions: through the integrator window (`2:cc`).
