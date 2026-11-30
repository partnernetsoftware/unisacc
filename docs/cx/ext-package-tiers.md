# cx Package Tiering: Core vs Extension-App Packages

Package ownership between `unisacc` and `cx-pkgs` is split into two tiers:

- **Core packages (`tier=core`)**: L0 core layers compiled into `unisacc.com` (`cx/sys/`, `cx/mem/`, `cx/text/`, `cx/core/`, `cx/runtime/`, `cx/stream/`, `cx/compiler/`, `cx/driver/`) plus explicitly retained non-body infrastructure exceptions. Straddling packages (retained in product/SID support and also used by `tools/`) stay `core` in `unisacc` with no duplicate copy in `cx-pkgs`.
- **Extension-app packages (`tier=ext-app`)**: Packages not compiled into `unisacc.com` live in `cx-pkgs` (L1). `unisacc` `tools/` and chain consumers reference them through an offline pin table and tracked in-repo mirrors.

## How to Classify a Package

Run a read-only check against `build/core-closure.tsv` and the product directories (`seed/`, `src/`, `include/`, `cx/`, `kernel/`, `exec/`):

```sh
git grep -n -E 'ext/|#pragma[[:space:]]+(cx|unisa)[[:space:]]+use[[:space:]]+(argx|crypto|fsx|net|os|path|sqlite|stream|sysx|testx|textx|tsvx|workspace)\.' -- seed/ src/ include/ cx/ kernel/ exec/
```

Packages with no product-closure evidence and not listed in the retention exceptions below belong to `tier=ext-app` (`cx-pkgs`).

## Offline Pin and Mirror Locations (`unisacc` Side)

- Pin table: `build/ext-package-pins.tsv` (package, upstream repo, 40-hex commit, upstream path, mirror path, manifest SHA-256, `scope=chain`).
- Per-package manifest: `build/ext-package-files/<pkg>.tsv` (`upstream_relative`, `mirror_relative`, `mode=100644`, `sha256`).
- Tracked offline mirror: `ext/<pkg>/` (split packages use a dedicated mirror directory such as `ext/net-httpd/` or `ext/textx-ext/` mapped via `cxroot.tsv` longest-prefix rules).
- Offline verifier: `tools/ext-package-pin.cx` (network-free; verifies committed tree/blobs and snapshot mirrors, rejects all-zero OIDs).

## Deliberately Retained or Deferred Packages

| Package | Status | Reason |
| --- | --- | --- |
| `ext/textx/deflate.cx` | `core` (retained by policy) | Explicit SID support in `seed/ident.c:280` (`extra_support[]`); no duplicate in `cx-pkgs` |
| `ext/testx/` | `core` (non-body infra exception) | Reserved test vocabulary (`cxroot.tsv:26`) |
| `ext/workspace/driver.cx` | `core` (non-body infra exception) | Repo-specific build driver (`cxroot.tsv:12`); generic root-walk lives in `cx-pkgs` (`workspace.cxrootwalk`) |
| `ext/sysx/` | Deferred (post-`v0.1.17`) | 6 lane-A aliases (5 `.cx` + 1 `sys` dir) and `tools/cxlib/netpack.cx` kernel-construction input; requires `scope=kernel` schema bump |
