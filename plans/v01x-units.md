# 单元名册

单元名册以本 Markdown 表为准。开发服务按单元查属主和分支，冻结就绪看板按版本读取状态和依赖。

| id | ver | goal | owner | branch | state | waits_on | last_sha |
| --- | --- | --- | --- | --- | --- | --- | --- |
| I1 | - | tape-units.tsv 15 cols, stage words | agyneon3 | w/agyneon3-iface-i1-i8 | FROZEN | - | 731dcb41e |
| I2 | - | slice-units.tsv new cols | ccogweco | w/ccogweco-i2-slice-units | FROZEN | - | - |
| I3 | - | host call table format | agyneon2 | w/agyneon2-u14-hostcall | FROZEN | - | - |
| I4 | - | pure guest contract (path/driveutil) | agyneon3 | - | FROZEN | - | - |
| I5 | - | L0 names, package admission | agyneon | w/agyneon-i5 | FROZEN | - | 81475ff5e |
| I6 | - | shared/derived table protocol | cc | - | FROZEN | - | - |
| I7 | - | exit gate criteria, gate naming | ccogweco | w/ccogweco-i7-exit-gates | FROZEN | - | - |
| I8 | - | executor-selection vocab + receipts | agyneon3 | w/agyneon3-iface-i1-i8 | FROZEN | - | 731dcb41e |
| U9 | 9 | v0.1.9 chain, prerun, G1, publish | agy-flow | v0.1.9 | RUNNING | - | 7645c4c78 |
| U10-1 | 10 | win stack probes | agyneon2 | w/agyneon2-v0110-win-probe | REVIEW | - | b2b456c00 |
| U10-2 | 10 | win runtime gate | agy-h | w/agy-h-win-runtime | REVIEW | - | 33a14a107 |
| U10-3 | 10 | seq_next_version + guard w/ | agyneon | w/agyneon-seq-next-version,w/agyneon-guard-w | DOING | - | 8a3b9a603 |
| U10-5 | 10 | v0.1.10 exit gate red-first | agyneon | - | QUEUED | - | - |
| U10-4 | 10 | stack, freeze, chain | agy-flow | v0.1.10 | WAIT | - | - |
| U11-1 | 11 | unit-table pipeline + cdx2 final | agyneon3 | v0.1.11 | DONE | - | 4bd5d2ccc |
| U11-2 | 11 | lnx/arm64 S3 wiring | agyneon3 | v0.1.11 | DONE | - | b0dcda7ea |
| K2 | 11 | chain-facts definition order and iface table sync | cc | v0.1.11 | DONE | - | 0f889708d |
| K4 | 11 | U14-2/U15-1 stack removed from v0.1.11 | cc | v0.1.11 | DONE | - | 19f6d04e5 |
| A2 | 11 | executor status out of product bytes | cc | v0.1.11 | DONE | - | 16bf4b561 |
| U11-8 | 11 | six-target executor measurement | cdx | - | QUEUED | - | - |
| U11-3 | 11 | path S2 | ccogweco | w/ccogweco-v0111-path-land | DONE | - | bf2e6ae1e |
| U11-4 | 11 | driveutil S2 | ccogweco | w/ccogweco-v0111-driveutil | DONE | - | 0eccafe14 |
| U12-1 | 12 | de-libc rebase + replay script | agyneon2 | w/agyneon2-u12-delibc | DOING | - | - |
| U12-2 | 12 | tx_casecmp/ncasecmp | agyneon | - | READY | - | - |
| U13-1 | 13 | sy_sha256_bytes + check-exit-dedup red | agyneon | - | READY | - | - |
| U13-2 | 13 | consumers to single copy + replay | agyneon | - | QUEUED | - | - |
| U14-1 | 14 | host-calls facts/gen/check | agyneon2 | w/agyneon2-u14-hostcall | QUEUED | - | - |
| U14-2 | 14 | route + modelnumber guests | ccogweco | w/ccogweco-u14-2-route-modelnumber | READY | - | - |
| U14-3 | 14 | calls_per_run, marginal host cost | agyneon3 | - | QUEUED | - | - |
| U15-1 | 15 | m20, m54 guests | ccogweco | - | QUEUED | - | - |
| U15-2 | 15 | split plan table | agy-h | - | QUEUED | - | - |
| U15-3 | 15 | split by plan + replay | agy-h | - | QUEUED | U15-2 的最终拆分单元清单、旧新路径映射及入口签名 | - |
| U16-1 | v0.1.17 | per-function profile | agyneon | - | QUEUED | - | - |
| U16-2 | v0.1.17 | sha guest + diff oracle | agyneon3 | - | QUEUED | - | - |
| U16-3 | v0.1.17 | other cold guests | - | - | WAIT | U16-1 同候选逐函数画像，含单元归属、原生与 VM 计时和墙钟分母 | - |
| U17-1 | 17 | stateful guest ABI probe | agyneon2 | - | WAIT | I3 按 plans/v0.1.17-stateful-guest-plan.md 的 TODO-U17 两回调交付槽 ID、形状、生命周期和可见写入合同 | - |
| U18-1 | 18 | check-v01x-exit + stay-native gen | ccogweco | w/ccogweco-u18-1-exit | DOING | - | - |
| U18-2 | 18 | six-target executor measurement | agy-h | - | QUEUED | - | - |
| T1 | tool | prerun ids derived, counts derived | agy-flow | - | QUEUED | - | - |
| T2 | tool | continuous qualifier | agyneon2 | - | QUEUED | U12-1 的去 libc 重基结果与 replay 脚本，包含可复跑基线 OID | - |
| T3 | tool | commit gate cost | ccogweco | w/ccogweco-precommit-rk-once | DOING | - | 7e94dc7df |
| T5 | tool | P-384, SHA-384/512 | agy-h | - | QUEUED | - | - |
| T4 | tool | cx doc | agyneon | - | QUEUED | - | - |
| T6 | tool | glue packages | ccogweco | - | READY | - | - |
| T7 | tool | core lease + affinity (dev never pauses) | ccogweco | w/ccogweco-t7-core-lease | DOING | - | - |
| T8 | tool | devsvc remote-check on GitHub | agy-h | w/agy-h-t8-remote-check | QUEUED | - | - |
| T9 | tool | product-input-id + cross-chain artifact identity | agyneon3 | w/agyneon3-t9-input-id | QUEUED | - | - |
| T10 | tool | cross-chain reuse of jobs/build artifacts (identity-verified) | agyneon3 | w/agyneon3-t10-chain-reuse | QUEUED | T9 的产品输入身份、跨链材料身份和摘要校验接口 | - |
| T11 | tool | chain phase CPU/width sampling | agy-flow | - | WAIT | plans/v016-freeze-train-plan.md S2 的正式链 F、OWNER/EXIT 及逐相位原始采样 | - |
| T12 | tool | release from version-branch ref (main never frozen) | agy-flow | w/agy-flow-relref | DOING | - | - |
| V12-A1 | 12 | 预跑 prepare 从冻结表补齐适用 split 组的子批和 witness，并用私有夹具验证与 G1 一致 | cdx | v/cdx | READY | - | - |
| V12-A3 | 12 | 起草 clock-targets 的 tools 分片并保留原 8 项断言，登记留待解冻 | cdx | v/cdx | READY | - | - |
| V12-A5 | 12 | 静态核对 prepared-admission 与 prepared-consumers 补丁及四个预编译材料键 | cdx-devsvc | v/cdx-devsvc | READY | - | - |
| V12-A6 | 12 | 只读核对 devsvc-git-commit-local 与 devsvc-freeze-entries 的 manifest、cadence 及材料键 | cdx-devsvc | v/cdx-devsvc | READY | - | - |
| V11-PACK | 11 | release pack root: writable work tree at the release REV for release-run --pack | cc | w/cc-v11-pack | READY | - | - |
| V12-B | 12 | cdx-b lane: v0.1.12 first-wave units A2 A7 A8 C12 C13 (one lane branch per window) | cdx-b | v/cdx-b | READY | - | - |
| U12-P1 | 12 | pragma spelling: tools accept both #pragma unisa and #pragma cx through one helper tools/cxlib/pragmaword.cx (about 25 parsers), check-pragma-spelling batch | cdx-b | v/cdx-b | READY | - | - |
| U12-P2 | 12 | pragma spelling: compiler frontend accepts both spellings (cxmod.cx, cx0/plan.cx, src/cxmod.c), four new cases, check-cxmod-tri exact | cdx | v/cdx | READY | - | - |
| U12-P3 | 12 | pragma spelling: tools/pragma-respell.cx plus check and batch; full dry-run of the rewrite on private archives of unisacc, moltbaby, cx-pkgs with a private root built from the v0.1.12 branch | cdx-b | v/cdx-b | READY | - | - |
| U12-H1 | 12 | cxcc host compat tools part: sanitizer and coverage flag forwarding, PCH skip under sanitizers, --cx-safe preset (from the cx-pkgs window patch cxcc-host-compat.patch); tools only | agy-cage | - | READY | - | - |
| U12-H2 | 12 | investigate ext/crypto/bn.cx:199 borrow << 32 shift-count-overflow: undefined behaviour or benign; crypto correctness | cc | - | READY | - | - |
| U12-H2b | 12 | ext/crypto/x25519.cx:33 cs_gf_carry o[i] -= c << 16 with negative long long c: undefined left shift (C99 6.5.7p4), found by the UBSan scan of the cx-pkgs window; fix c * 65536 or an unsigned conversion; same class as U12-H2 | agy-cage | - | READY | - | - |
| U12-H3 | 12 | host compile gaps of three checks (cx/driver/sys/mem.cx __mmap undeclared, cx/sys/ffi.cx needs unisacc_ffi.h, check-source-frame int-to-pointer under clang): tooling compatibility only, low priority | agy-cage | - | QUEUED | - | - |
| U12-H4 | 12 | latent shift hazards from the static review: cs_ror (ext/crypto/sha256.cx:42), cs_rotl32 (chacha20poly1305.cx:30), xs_rot (cx/stream/pipe.cx:68) are undefined for n == 0 (x << 32): guard or mask the count; cx/runtime/codec.cx:201 fastdecode is safe only while bitcnt < 8 on entry: assertion of the invariant; product inputs: lands on a version branch after review; low priority | agy-cage | - | QUEUED | - | - |
| U12-D2 | 12 | tools/deliver-check.cx: private main copy with the window patch set applied, stage 1 apply, stage 2 window-fixable gates via precommit-preview, stage 3 integrator obligations as an APPLY list, ends DELIVER_OK or DELIVER_BLOCKED; check-deliver-check six fixtures (P1 replay, C19 replay, docs only, conflict, blocked-count mutant, shared checkout unchanged); devsvc forwarding subcommand; dispatch skill rule (5f) | cdx-devsvc | - | QUEUED | - | - |
| U12-H5 | 12 | six (long)byte << 24 sites undefined on LLP64 (win) when the byte is >= 0x80: cx/compiler/winprocess.cx:11, cx/runtime/frameparts.cx:103, frames.cx:86-87, holdframe.cx:21,221,222, cx/driver/drivestream_m1_impl.cx:199; same form of fix as der.cx; windows bytes change by design; product core: evaluate before v0.1.12 | agy-cage | - | QUEUED | - | - |
| V12 | 12 | version branch v0.1.12: product-input changes only (P2 frontend dual-accept, H2 bn.cx shift, H2b x25519 shift, der.cx length shift, rotate and fastdecode contract comments); everything else lands on main | cc | v0.1.12 | READY | - | - |
| V16-b12 | v0.1.16 | chain-ready enum strict b12 landing with regenerated tables | omp-ggl-api | w/omp-ggl-api-b12 | DONE | - | fc9a55af6 |
| V16-archive-refs | v0.1.16 | archive-refs history exemption fact table and generator | cdx | w/cdx-archive-refs | DONE | - | 30d271ef5 |
| V16-landlock | v0.1.16 | Landlock L0 v2 reconstruction (source patch 9e9aa7a4) after the toolsreg lane deferral | cdx | w/cdx-archive-refs | DONE | - | ae2b1eff6 |
| V16-release-post-backup | v0.1.16 | release-post step 3 backup-evidence precondition | cdx | w/cdx-release-post-backup | DONE | - | 46d33ee32 |
| V16-prerun-policy | v0.1.16 | prerun allowlist expiry rule and previous-public registration check | cdx | w/cdx-prerun-policy | DONE | - | 285903cd9 |
| V16-devsvc-branches | v0.1.16 | devsvc per-window branch default base and integrator-only version worktree | cdx-devsvc | v/cdx-devsvc | DONE | - | de1cb91b7 |
| V16-devsvc-deferred-freeze | v0.1.16 | 冻结前核对已合入窗口的延期账本和验收树，拒绝待核销记录 | cdx-devsvc | - | DONE | - | 348dda1d6 |
| V16-devsvc-lane-facts | v0.1.16 | 补齐窗口头文件事实门的检查或延期，并在集成合并验证 | cdx-devsvc | - | DONE | - | d9a05823b |
| V16-devsvc-lane-toolsreg | v0.1.16 | 窗口新工具携带登记事实，集成投影并核对工具清单与分片 | cdx-devsvc | - | DONE | - | 1f2afa3a6 |
| V16-prerun-pack | v0.1.16 | prerun parallel-8 outer 58 s window packing, runnerprep cap, prerun STOP alert (root cause of W0160/W0162/W0169/W0219/W0227 rc=124) | cc3 | w/cc3-prerun-pack | DONE | - | ce10124d2 |
| V16-preflight-rearm | v0.1.16 | freeze-aware preflight, owner RE-ARM verb, retire three win-arm64 allowlist rows | cdx-b | w/cdx-b-preflight-rearm | DONE | - | 4e4306403 |
| V17-prep-stateful-guest | v0.1.16 | v0.1.17 stateful guest plan: unit list, dependencies on v0.1.16 deliverables, what can start now | cdx-c | w/cdx-c-prep-stateful-guest | DONE | - | c3d2fb262 |
| V16-doclinks-derive | v0.1.16 | derive default check covers tracked build/doc-links.tsv (real generator instead of derived-query), red on stale and green after write | cdx | w/cdx-doclinks-derive | DONE | - | 118e6ddd7 |
| V16-chain-ready-negfix | v0.1.16 | chain-ready core part negfix failures and 55 s overrun: only if reproduced in the real worktree with history | cdx | w/cdx-chain-ready-negfix | DONE | - | 1334fccbd |
| V16-W3b | v0.1.16 | no-tcc closeout inventory and fixtures (zero active dependencies) | cdx | w/cdx-w3b | DONE | - | - |
| V16-prerun-alert-surface | v0.1.16 | prerun-run surfaces STOP.alert in status and summary with a dedicated exit code | cc3 | w/cc3-prerun-alert-surface | DONE | - | 8c72970b6 |
| V16-cache-retention | v0.1.16 | release-train cache retention tool with dry-run default, receipts before delete, DISK_LOW advisory (root disk reached 100 percent) | cdx-b | w/cdx-b-cache-retention | DONE | - | 06d06038f |
| V16-product-map-root-refresh | v0.1.16 | recompute the local product-map export after a root install; mismatch red and green (independent-bytes-mismatch) | cc3 | w/cc3-product-map-root-refresh | DONE | - | 6e6245107 |
| V16-chain-ready-core-budget | v0.1.16 | chain-ready core part fits 55 s without reducing coverage: split or remove repeated fixture cold starts | cdx | w/cdx-chain-ready-core-budget | DONE | - | 28ed8d673 |
| V16-sy-rename-errno | v0.1.16 | L0 sy_rename keeps errno (prelude wrapper discards it: strace shows EISDIR, sy_rename returns -1) | cdx | w/cdx-sy-rename-errno | DONE | - | 53516d138 |
| V16-prerun-prewarm | v0.1.16 | prerun-run prewarm phase: warm the tools/run-cache of the product tools before the first window so the first window does not time out cold (0.1.15 W0160 class) | cc3 | w/cc3-prerun-prewarm | DONE | - | 0e67591cf |
| V16-prerun-evidence-load | v0.1.16 | record load average, running tasks and concurrent batch count per window in strict evidence so the UNPROVEN contention cause in 0.1.15 windows can be answered next time | cc3 | w/cc3-prerun-evidence-load | DONE | - | 7591ed564 |
| V16-product-map-install-wiring | v0.1.16 | call the product-map-query --refresh verb after the root swap in release-post step 5 and the root install flow, with fixture | cdx | w/cdx-product-map-install-wiring | DONE | - | 1e6acae3a |
| V16-chain-ready-mixed-lane-fixture | v0.1.16 | deterministic preparation failure before real child rc and stderr capture within 55 s (p1-mixed-lane assertion is a judge control today) | cdx | w/cdx-chain-ready-mixed-lane-fixture | DONE | - | 60bc8da79 |
| V16-install-order-audit | v0.1.16 | read-only audit: list every release-post and root-install step that changes shared root bytes and which derived or local exports depend on root identity | cdx | v/cdx | DONE | - | /tmp/cdx-work/V16-install-order-audit.md |
| V16-check-prerun-run-split | v0.1.16 | split prerun-drive-dependent self-test fixtures of check-prerun-run into their own batch so each cold batch is under 40 s | cc3 | w/cc3-check-prerun-run-split | DONE | - | c0773e0b6 |
| V16-root-snapshot-reconcile | v0.1.16 | reproduce changed-root snap-cache-stale on the pinned release route and fix or prove | cdx | w/cdx-root-snapshot-reconcile | DONE | - | 03e4214b7 |
| V16-derived-query-root-key | v0.1.16 | measure whether a root change can alter generator bytes without changing the generic content-query cache key | cdx | w/cdx-derived-query-root-key | DONE | - | 2994a735d |
| V17-snapshot-reader-lock | v0.1.17 | 快照读取与清理共用同一锁 | cdx-b | w/cdx-b | PREPARED | v0.1.16 公开后集成，并实跑锁竞争与释放检查 | 6263c0996 |
| V16-freeze-disk-column | v0.1.16 | freeze-readiness board disk line: free GiB, planned reclaim bytes per retention class (read-only), READY gate on DISK_LOW constant; new helper tool plus check, interface agreed with cdx-c | cdx-b | w/cdx-b-freeze-disk-column | DONE | - | c21a3493c |
| V16-train-disk-estimate | v0.1.16 | from 0.1.15 train evidence compute bytes one full train needs and print next to free space; read-only tool plus check | cdx-b | w/cdx-b-train-disk-estimate | DONE | - | 2bbbb6d48 |
| V16-prerun-window-peak-load | v0.1.16 | peak load sampling during the prerun window child (bounded periodic /proc/loadavg read), fixture and mutant | cc3 | w/cc3-prerun-window-peak-load | DONE | - | b4271e95e |
| V16-unit-roster-gate | v0.1.16 | freeze-readiness checks every roster row of the version is DONE or waived with a reason (no silent QUEUED at freeze) | cdx-c | w/cdx-c-unit-roster-gate | DONE | - | 79f63fc9c |
| V16-merge-kit-prepare-residue | v0.1.17 | find the descendant left behind (rc 125) or cold bound (rc 142) in merge kit-prepare; reproduce with cold HOME; retry rule only if residue proven benign | cdx-devsvc | v/cdx-devsvc | QUEUED | plans/v016-gatekeeper-waves.md W1 的 U2 v5 绑定树及 register --qualify-tree --prepare-kit 原始 rc=125 或 142 回执 | - |
| V16-split-rollback-product-map | v0.1.16 | audit legacy --rollback-split against local product-map export refresh; fix only if stale | cdx | w/cdx-split-rollback-product-map | DONE | - | 317b7ea4b |
| V16-merge-tools-compile-shard-register | v0.1.16 | merge-time tools-compile cold shard witness with named hint | cdx-devsvc | w/cdx-devsvc-branches | DONE | - | 64a07fc72 |
| V16-layout-selftest-hint | v0.1.16 | layout self-test refusal prints child tail, expected marker, first lines and replay command | cdx-devsvc | v/cdx-devsvc | DONE | - | a3aa35928 |
| V16-register-warm-bound | v0.1.16 | register.cx gives each warm its own 55 s bound with a named total cap | cc3 | v/cc3 | DONE | - | 1cfd02403 |
| V16-worktree-one-per-agent | v0.1.16 | devsvc branch create reuses the single owner worktree, merged lane branches deleted, WORKTREES check on the board | cdx-devsvc | v/cdx-devsvc | DONE | - | de1cb91b7 |
| V16-cache-retention-recheck-diagnostic | v0.1.16 | recheck-refused names the failed recheck (lock, freeze, lease, class change, accept-tree) | cdx-b | v/cdx-b | DONE | - | e988badba |
| V16-gatekeeper-waves-runbook | v0.1.16 | write plans/v016-gatekeeper-waves.md: W1..W5 units, gate commands with expected values, awaited data, owner | cdx-c | v/cdx-c | DONE | - | 9390ae3a8 |
| V16-freeze-train-plan | v0.1.16 | ordered train steps with measured seconds from 0.1.15 evidence, bounds, changes this version | cdx-c | v/cdx-c | DONE | - | f88fa9af8 |
| V16-win-arm64-allowlist-retire | v0.1.16 | list and fix or evidence the three win-arm64 and ten image-class allowlist rows | cdx | v/cdx | DONE | - | eea8356a6 |
| V16-e3cache-growth-measure | v0.1.16 | measure historical e3cache growth and peak per phase from 0.1.14 and 0.1.15 evidence, read-only tool and check | cdx | v/cdx | DONE | - | eea8356a6 |
| V16-A3-1-purge-landing | v0.1.16 | land A3-1 from red/green evidence /tmp/cdx-work/v016-purge-landing.YLQtgy/a3-1-*.out (A3-2 and A3-3 already landed: 52a7df1e5, 009e49ba2) | cdx | v/cdx | DONE | - | 50b851be7 |
| V17-U5b-redo | v0.1.17 | 绑定私有索引的离线包钉检查，W5 前置 | cdx-b | w/cdx-b | PREPARED | 集成后重生登记投影，实跑 extpin-staged 并绑定 W5 私有索引 | 306ad1bcc |
| V17-P2b-a2 | v0.1.17 | 按现存合同重建快照链接边界检查 | cdx | w/cdx | PREPARED | 原 runbook 行已失；集成须重生 layer-api，并实跑根外链接检查 | c5249eae7 |
| V17-U6-httpd | v0.1.17 | net.httpd migration (queue-index:26); external repo release, base SID recompute | cdx-c | v/cdx-c | QUEUED | plans/v016-gatekeeper-waves.md W2b 的 cx-pkgs net.httpd 已发布完整 OID、包索引与摘要 | - |
| V17-U8-textx | v0.1.17 | textx mapping switch; textx not in cx-pkgs yet | cdx-c | v/cdx-c | QUEUED | plans/v016-gatekeeper-waves.md W5 的独立 cx-pkgs textx 包入口、可达 OID 和包摘要 | - |
| V17-W5 | v0.1.17 | gatekeeper wave W5 | cdx-c | v/cdx-c | QUEUED | V17-U6-httpd、V17-U8-textx、V17-U5b-redo 已交付，含各自登记的源 OID 和摘要 | - |
| V17-A-include | v0.1.17 | A-include (dependency graph W4 row) | cdx | v/cdx | QUEUED | V17-W5 完成并交付同树 G1 验证输入和回执 | - |
| V17-B1B2-locate | v0.1.17 | 检索已关闭 CLOSED-LOST。原栈遗失，未重建；仅在具名失败说明缺失行为时重开 | cdx | w/cdx | DONE | - | b9354754f |
| V17-lane-shared-tool-facts | v0.1.17 | 两个批次共用一个工具时保留 tools-compile-inventory 的延期验证，覆盖 --part a/b | cdx-devsvc | w/cdx-devsvc | PREPARED | v0.1.16 公开后集成 | 7690c8a3d |
| V17-STD-1 | v0.1.17 | cx-pkgs std/sys 镜像 | cc | v/cc | DONE | - | 0e9caefcd8ee603c64e118dc8c84714be689eb11 |
| V17-STD-2 | v0.1.17 | cx-pkgs std/mem 与 std/stream 镜像 | cc | v/cc | DONE | - | 0e9caefcd8ee603c64e118dc8c84714be689eb11 |
| V17-STD-3 | v0.1.17 | cx-pkgs std/text 镜像，mem 保留符号链接 | cc | v/cc | DONE | - | 4ee0c64af6af16e7c0a0793c2f642794c6b2babd |
| V17-STD-4 | v0.1.17 | cx-pkgs std/core 镜像，mem 保留符号链接 | cc | v/cc | DONE | - | 4ee0c64af6af16e7c0a0793c2f642794c6b2babd |
| V17-STD-5 | v0.1.17 | 核对闭包内扩展包与核心保留项 | cc | v/cc | DONE | - | 91df8cfb6 |
| V17-STD-6 | v0.1.17 | 离线验证器与生成器，补齐六个 chain 包、kernel sysx 与 fsx/path 符号链接规则 | cdx-c | w/cdx-c | DOING | V17-MIG-B 的 sysx 交付已备；待核六个 chain 生成映射和 fsx/path 后实跑 | 69374149d |
| V17-STD-7 | v0.1.17 | 核对 seed/ident.c 与镜像映射，确认 SID 输入路径 | cc | v/cc | DONE | - | 91df8cfb6 |
| V17-STD-8 | v0.1.17 | 集成钉表、清单、镜像及迁移规则 | cc | v/cc | QUEUED | 上游 main 5a80cfb1e13858a0979472076f2d3bec83fedb2f 须再核发布引用；MIG-B 最终校验、MIG-CD fa4932be8 与 MIG-E 草案须同树验收 | - |
| V17-prerun-accept-warm | v0.1.17 | 预跑首次租约查询前预热固定客户端 | cdx | w/cdx | PREPARED | 集成后跑冷查询红绿，保持查询 15 秒限时 | cd16ed9a1 |
| V17-prerun-multired | v0.1.17 | 逐批核对多红项授权并写 v2 标记 | cdx | w/cdx | PREPARED | 集成后跑监督器、共享读取器和再授权夹具 | 2b7b2bec0 |
| V17-prerun-lanes | v0.1.17 | 按 CPU 和实测内存预算在计划时选预跑宽度 | cdx | w/cdx | PREPARED | 单车道真实峰值 UNMEASURED，待集成实跑 | dfafe5f39 |
| V17-W5-order | v0.1.17 | U8、U6、U5b 顺序的静态核对和 W5 取证清单 | cdx | w/cdx | PREPARED | 已检查静态应用；正式 W5 尚需已发布上游 OID 和同树收据 | 3c106ba44 |
| V17-crypto-adopt | v0.1.17 | 独立采纳 cx-pkgs 的 16 个 crypto 库文件 | cdx | w/cdx | DONE | 已裁定延至 v0.1.18；定向检查通过，清单生成器与验证器缺 crypto 映射 | cac365901 |
| V17-precommit-cost | v0.1.17 | 分片读取暂存 blob，压缩逐路径 Git 进程数 | cdx | w/cdx | PREPARED | 300 路径冷门低于 55 秒 UNMEASURED | d6ec6c740 |
| V17-devsvc-cold-accept | v0.1.17 | 预跑租约读取直连现有开发服务 | cdx-devsvc | w/cdx-devsvc | PREPARED | 集成后实跑冷态租约读取 | 3f827bb5d |
| V17-prerun-allowlist-gen | v0.1.17 | 预跑授权表生成和历史回放 | cdx-devsvc | w/cdx-devsvc | PREPARED | 集成实跑；设计说明 4c107fd1e | 808b87e94 |
| V17-freeze-readiness-rebind | v0.1.17 | 冻结就绪看板重绑定 | agy-cage | w/agy-cage | PREPARED | 集成后实跑 | 30e00bbe5 |
| V17-merge-dup-rows | v0.1.17 | 合并时的重复行检查 | cdx-b | w/cdx-b | PREPARED | 集成后实跑重复行负控 | d0a0c192e |
| V17-release-post-dry-no-write | v0.1.17 | 发布后 dry 的防写修复 | cdx-devsvc | w/cdx-devsvc | PREPARED | 集成后跑只读负控 | 140ed6bab |
| V17-MIG-A | v0.1.17 | cx-pkgs 上游镜像，sysx 只收常规叶 | agy-cage | w/agy-cage | PREPARED | last_sha 是 cx-pkgs main，发布引用可达性须在钉入前读回 | 5a80cfb1e13858a0979472076f2d3bec83fedb2f |
| V17-MIG-B | v0.1.17 | 范围验证和 sysx 别名隔离 | cdx-c | w/cdx-c | PREPARED | 以 adfebf012 为基点应用差异；cee0835d5、fd7d3935d 为前置；STD-6 剩余包映射与实跑未完成 | 69374149d |
| V17-MIG-CD | v0.1.17 | C/D 共用交付，准备 pin 和六包清单 | cdx-b | w/cdx-b | PREPARED | 继承 13e3b923d 的草稿合同；核对发布 OID，sysx 通过内核范围检查后准入 | fa4932be8 |
| V17-MIG-E | v0.1.17 | tiers、守卫说明、名册与迁移集成顺序 | cdx | w/cdx | PREPARED | a80d06978 为首稿；静态版须在 v0.1.16 发布后集成 | 985843712 |
| V17-cc-integrator | v0.1.17 | cc takes over integration and the 0.1.17 plan dispatch (plan plans/v0.1.17.md) | cc | v/cc | QUEUED | - | - |
| V17-lane-manifest-shape-gate | v0.1.17 | lane staged-manifest shape gate shares field validation with the official registration (a bad row such as budget 0 slips through today); found by cdx-c work-not-shipped review | cdx-devsvc | w/cdx-devsvc | QUEUED | v0.1.16 已公开，见 build/version-seq.tsv 及公开读回 | - |
