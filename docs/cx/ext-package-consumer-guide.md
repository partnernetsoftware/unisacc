# unisacc Consumer Guide for Extension-App Packages (`cx-pkgs`)

Applies to `unisacc` `tools/` and chain consumers using `tier=ext-app` packages migrated to `cx-pkgs`.
Grounded in `tools/ext-package-pin.cx` (v6.3).

## 1. Pin Table and Manifest Fields

### `build/ext-package-pins.tsv`
Exact header: `package\trepo\tcommit\tupstream_path\tmirror_path\tmanifest_sha256\tscope`
- `package`: 1..63 bytes `[a-z0-9_-]`, strictly sorted and unique.
- `repo`: 1..127 bytes `[a-zA-Z0-9._/-]`, no `..`, no leading/trailing `/`.
- `commit`: 40 lowercase hex chars; all-zero OID is refused (`is_all_zero_hex`).
- `upstream_path`, `mirror_path`: canonical relative paths (no leading/trailing `/`, no `.`/`..`/`\`).
- `manifest_sha256`: 64 lowercase hex SHA-256 of `build/ext-package-files/<package>.tsv`.
- `scope`: `chain`, `product`, or `kernel` (`chain` for tooling/chain packages).

### `build/ext-package-files/<package>.tsv`
Exact header: `upstream_relative\tmirror_relative\tmode\tsha256`
- `mirror_relative`: flat filename (no `/`), strictly sorted and unique.
- `mode`: `100644`.
- `sha256`: 64 lowercase hex SHA-256 of NUL-free source bytes.
Both tables must be pure ASCII with trailing `\n`.

## 2. Offline Mirror Rules

- `unisacc` never falls back to an ambient sibling `../cx-pkgs` checkout; consumers resolve tracked mirrors under `ext/<pkg>/` (or dedicated split mirror directories mapped in `cxroot.tsv`).
- Committed mirror files must be Git mode `100644`; snapshot (`SNAP`) files must be regular non-executable files (`(mode & 0111) == 0`, allowing `0644` or `0444`).

## 3. Import-Time Dual-Hash Proof

Before staging any pin addition or bump, record two separate digests against the published `cx-pkgs` commit `<OID>` (confirmed on `origin/main` via `git ls-remote origin refs/heads/main`):
1. Upstream blob vs manifest row: `git ls-tree <OID> -- <upstream_path>/<upstream_relative>` is `100644 blob`, and `git show <OID>:<upstream_path>/<upstream_relative> | sha256sum` equals the `sha256` column in `build/ext-package-files/<pkg>.tsv`.
2. Manifest file vs pin row: `sha256sum build/ext-package-files/<pkg>.tsv` equals `manifest_sha256` in `build/ext-package-pins.tsv`.

## 4. Meaning of `scope=chain`

`scope=chain` binds provenance and chain identity without entering `unisacc.com` product/kernel inputs (`seed/ident.c` and `tools/cxlib/kernelinputs.cx` remain untouched). Bumping a `scope=chain` pin changes `EXT_PIN_SET sha256` while keeping native kernel context equal.

## 5. Pin Bump Procedure

1. Publish and push the upstream commit to `cx-pkgs` `origin/main` (passing package `check-*.cx` and `tools/verify-index.cx`).
2. Record the dual-hash import proof (Section 3).
3. Copy exact source bytes into `<mirror_path>`, update `build/ext-package-files/<pkg>.tsv` and `build/ext-package-pins.tsv`.
4. Verify with `tools/ext-package-pin.cx -- verify --repo . --rev "$(git rev-parse HEAD)" --root .` and re-run the package's `tools/check-*.cx` consumers.
5. Commit only own paths; confirm zero diff on `seed/ident.c` and `tools/cxlib/kernelinputs.cx`.

## 6. Common `EXT_PIN REFUSE` Reasons

| `reason=` | Meaning |
| --- | --- |
| `pin-table-missing` / `pin-table-unreadable` | Missing or unreadable `build/ext-package-pins.tsv` |
| `manifest-missing` / `manifest-unreadable` | Missing or unreadable `build/ext-package-files/<pkg>.tsv` |
| `invalid-pin-row` | Bad header/columns, non-ASCII/no trailing LF, unsorted/duplicate key, invalid `repo`/`scope`, nested `mirror_relative`, or all-zero OID |
| `manifest-digest-mismatch` | Pin table or manifest digest differs from declared value or `git --no-replace-objects show REV:<path>` |
| `git-object-missing` | Missing pin table, manifest, mirror tree, or blob in `REV` |
| `mirror-file-missing` / `mirror-unreadable` | Missing/unreadable mirror file or directory read error |
| `mirror-digest-mismatch` | Mirror SHA-256 mismatch, committed blob size mismatch (`cat-file -s`), or embedded NUL byte |
| `invalid-mirror-mode` | Non-`100644` committed mode, executable `SNAP` file, or symlink in `SNAP` root/path |
| `unexpected-mirror-file` | Unlisted file present in `mirror_path` or `REV` tree |
