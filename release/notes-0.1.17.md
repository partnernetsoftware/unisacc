# unisacc v0.1.17 Release Notes

- Candidate APE sha256: `{{CANDIDATE_APE_SHA256}}`
- Source commit: `{{SOURCE_COMMIT}}`
- Merge commit: `04bb7ace361b649ade0192bc3c57bececf65da64` (parents `8cba9cee9` + `e51b61692`)
- CI run: `{{CI_RUN_ID}}`

## Product changes

- **Library packages mirrored to `partnernetsoftware/cx-pkgs` and pinned in `build/ext-package-pins.tsv`**:
  - Nine `scope=chain` packages pinned with manifest SHA-256 verification: `argx`, `fsx`, `net`, `os`, `path`, `sqlite`, `testx`, `textx`, and `tsvx` (`83512cd55`, `3992c9b93`, `92dcefb19`).
  - `sysx` pinned under `scope=kernel` (`build/ext-package-pins.tsv`); its 6 local alias symlinks remain local in `ext/sysx`.
  - `ext/fsx` link integrity and `ext/textx` core-retained files verified (`3992c9b93`); package layering and roster updated (`92dcefb19`).
- **Precommit cost reduction and preview ledger isolation**:
  - Batched precommit reads and isolated preview ledger (`16965b19f`, G7).
- **Reusable cache pruning tool**:
  - Added `tools/cache-prune.cx` (dry-run by default; `--execute` required) to prune `~/.cache/unisacc/{prerun,chains}` for published versions with evidence while protecting the newest two versions, live-process dirs, and dirs younger than 24 h (`b8529beee`, dup-census cleanup `e51b61692`).

## Release train fixes

Landed on `origin/v0.1.17` (`9de923d0f..e51b61692`), merged into `main` at `04bb7ace361b649ade0192bc3c57bececf65da64`:

- **Package pinning and snapshot locks**:
  - `2c0cfba98`: MIG-B generator registration (`tools/ext-package-pin.cx`, `tools/ext-manifest-gen.cx`) and `tools.cxlib` interface version bump.
  - `83512cd55`: external package pin table (`build/ext-package-pins.tsv`) and `testx` mirror registration.
  - `3992c9b93`: `fsx` link check and `textx` core-retained file check.
  - `92dcefb19`: MIG-E package layering and roster.
  - `ebcfa16d0`: G5a U5b staged external package pin (`tools/extpin-staged.cx`), chain snapshot reader lock (`tools/cxlib/chainsnaplock.cx`), and tools-compile shard 221.
  - `7632de57c`: step 12 lane compile-list deferral check and daily compile smoke shard 16.
  - `a68b17b37`: `ext-manifest-gen` batch link registration.
  - `b677b8843`: pin fixture seed verification (`EXT_PIN_CHECK` 11/46 fixed).
  - `834d1f093`: precommit extpin fixture `sysx` test inputs (`PRECOMMIT_EXTPIN` 4/4 fixed).
- **Prerun reliability and lease handling**:
  - `6d303dfdd`: P2b-a2 check that snapshot symlink targets stay within root.
  - `16950a7f5`: bounded preheat for prerun lease client.
  - `9841e73a1`: prerun multi-red policy and resume markers.
  - `c5aea1452`: prior published-product evidence generator (`prior-evidence-gen`) and prerun validation.
  - `3d3d3c341`: window lanes and window packing updates in `tools/prerun-drive.cx`.
  - `100613158`: direct prerun lease connection and socket verification.
- **Release execution, post-release, worktree adoption, and freeze board**:
  - `c90e20a03`: release freeze owner, evidence path manifest, and 10 release-chain check shards.
  - `4c0608901`: `release-post --dry` no-write guard and dual-entry check.
  - `4f4ecb2cd`: restored 3-version `INDEX` path recognition in release-commit fixtures.
  - `231a675ab`: G5b U2 advisory release-input contract (`tools/release-inputs.cx`) and U5 dynamic command/recipe buffers in `tests/unit-boundary.cx` and `tests/workspace-inputs.cx`.
  - `506f44949`: U1 release executor (`tools/release-exec.cx`) and `release-post` backup-evidence fixture fix (resolved `full-e2e-upgrade-then-thaw` and `full-e2e-freeze-tsv-thawed`).
  - `bdd31ab20`: v0.1.17 plan (`plans/v0.1.17.md`), rollback draft (`release/rollback.txt`), prior-product asset registration, and `build/pkg-gaps.tsv` rows.
  - `b8529beee`, `e51b61692`: `tools/cache-prune.cx`, synthetic fixture check, and `dup-census` duplicate-helper removal (`new=0`).
  - `c81940a3f`: G8 push-replay and worktree adoption binding.
  - `64a248960`: v0.1.17 units roster update (`plans/v01x-units.md`).
  - `b372cc3ea`: worktree-adopt verification of old Git admin dirs and ledger preservation.
  - `f0eeeaddb`: `freeze-readiness` rebind to current version and item owners.
- **Precommit and lane hygiene**:
  - `16965b19f`: G7 precommit batch reads and preview ledger isolation.
  - `305a5fdbb`: `w/` derive-policy anchor fix (selects unique active version ref from unfinished roster; resolved `lane-version-anchor` 9/1 -> verified `CHECK_PRECOMMIT_DERIVE ok=12 failed=0` on `04bb7ace3`).
- **Roadmap and v0.1.16 closure merged from `origin/main` (`4a247a3b1`)**:
  - `394353c69`, `f35860ce8`, `8d23fa35b`, `8cba9cee9`: v0.1.16 evidence correction, team scorecard, and v0.1.17/v0.1.18/v0.1.19 roadmap alignment.

## Known gaps

- **Deferred to `v0.1.18`**:
  - `crypto-adopt` (`ext/crypto` adoption of `cx-pkgs/pkgs/crypto`, `cac365901`).
  - `net-httpd` split (`cx-pkgs` `7b4d3f8`, `V17-U6-httpd`).
  - `prepared-entry` station (proven, not shipped; `devsvc-core.cx` split deferred).
  - `merge-dup-rows` (`d0a0c192e`, 6-file gate-adjacent change).
- **Near-bound batches and pre-existing cold-entry behavior**:
  - Three whole-batch near-bounds: `devsvc-git` (umbrella), `precommit-gates-na`, and `precommit-gates-canary-cxlib` (`UNMEASURED` cold core compile).
  - Four prerun near-bound/timeouts: `resources`, `notcovered`, `chain-ready-freeze-m0`, and `cx-booter-ape`.
  - Pre-existing `guard-hook` cold-entry stderr (`92dcefb19`): cold-start stderr from the older binary causes a false red in `read-repo`; passes (`301/0`) once the executable is prepared.
- **Previously red items resolved in `v0.1.17`**:
  - `precommit-lane-version-anchor` (previously `9/1`): **fixed in `305a5fdbb`**; verified `CHECK_PRECOMMIT_DERIVE ok=12 failed=0` on `04bb7ace361b649ade0192bc3c57bececf65da64`.
  - `release-post` `full-e2e` reds (`full-e2e-upgrade-then-thaw` / `full-e2e-freeze-tsv-thawed`): **fixed in `506f44949`**.
  - `EXT_PIN_CHECK` (`11/46`) and `PRECOMMIT_EXTPIN` (`4/4`): **fixed in `b677b8843` and `834d1f093`**.
- **Qualification and platform scope (to be filled after chain)**:
  - Strict prerun qualification summary: `{{FINAL}}` non-PASS batches (`{{FINAL}}` FAIL, `{{FINAL}}` UNKNOWN); UNKNOWN results are unverified and are never counted as PASS.
  - `no-producer` (`{{FINAL}}` UNKNOWN): `{{FINAL}}`
  - `prior` (`{{FINAL}}` FAIL): `{{FINAL}}`
  - `count-class` (`{{FINAL}}` FAIL): `{{FINAL}}`
  - Not-run scope: cross-platform `release`-tier batches are covered separately by multi-target CI qualification.

## Measured during this release

Decision metrics for `v0.1.18` release-train planning (to be filled from `v0.1.17` execution evidence):

- Rollback rows recorded: `{{MEASURE}}`
- Hand-written `INDEX.tsv` rows: `{{MEASURE}}`
- Manual resume (`MANUAL_RESUME`) markers: `{{MEASURE}}`
- `rc=124` timeout windows: `{{MEASURE}}`
- `WAIVED` rows in `INDEX.tsv`: `{{MEASURE}}`
