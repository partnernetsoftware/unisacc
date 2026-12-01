# v0.1.16 门卫 W1 至 W5

源为当前 `plans/v01x-units.tsv`、 `plans/version-roadmap.md`，及 `/tmp/cdx-work/` 中的 `V16-gatekeeper-waves-runbook.md`（主手册）、`V16-gatekeeper-dependency-graph.md`（依赖图）、`V16-sc-gatekeeper-runbook.md`、`V16-W1-readiness.md`、`V16-W1-readiness-current.tsv`、`V16-W3b-inventory.md`。以下均为门禁预期。新一轮执行结果和未明输入、窗口标 `UNMEASURED`。

按依赖图第 48 至 54 行，等 cc2 解除 v0.1.15 发布静默后再执行。重波最多两个，只允许 W1+W2b、W2a+W2b、W2a+W3a。W3a 后排 W3b，W4、W5 串行。每窗口复用唯一工作树，隔离验收各用独立源归档、索引、缓存和服务实例。每仓唯一写者合入。原着陆顺序为 W4 的 A-docs/B/A3 -> W5 -> G1（含 A-include）-> R3 -> 最终 strict。当前裁定以版本路线图第 386 至 387 行和名册为准，W5、A-include、U5b、P2b-a2、U6、U8 与 B1/B2 顺延 v0.1.17。下表保留顺延项的验收合同。

表内 `T(FILE ARGS)` 逐条替为 `./tools/bound 55 sh ./unisacc.com FILE -- ARGS`。`B(ID)` 逐个替为 `./tools/bound 55 sh ./unisacc.com tools/affected.cx -- --ids ID --prepare-materials --run -j 1`，使用登记的更紧内限。`C(FILE OUT)` 逐条替为 `./tools/bound 55 sh ./unisacc.com FILE -o OUT`。按读集跑 `tables-gen`、`batch-packages-gen`、`links-gen` 的 `--write` 与 `--check`，核对新工具源表与分片。每个 unisacc 波均跑 `T(tools/derive.cx --check)`、`T(tools/ratchets.cx)`，预期退出 0、无漂移与棘轮拒绝。记录 Git 基线、APE 与输入摘要、原始输出、rc、毫秒及具名负控。

| 波次与单元 | 等待输入及窗口 | 命令和预期 |
| --- | --- | --- |
| W1 分段栈。U1a v6 -> U1e v3 -> U2 v5 三片 -> U3 v4 三片 -> lock-persist -> U2/U3 最终增量 -> U3 v6 -> U4 r1 -> U4 r2-v2。 | U1a 的 OLD 绑定 `COMMIT_OWN_TREE`，U1e 的 hook 快照根/Git 目录/索引/scratch 绑定，U2/U3 的 supervisor/作业回执与锁恢复。原基线 `76b2680c5`，r2-v2 前像 `76c072f7d2c840dbdcf6d16991357dd09e210056`。最终合流 `UNMEASURED`。分段提交栈 `cdx-devsvc`（路线图第 334 行），独立复核窗口 `UNMEASURED`。 | `T(tools/check-commit-own-emit.cx)` 老预期 `COMMIT_OWN_EMIT_CHECK asserts=6 failed=0`，现版 8 断言（见对账）。U1e 按源兼容手册的快照四参数跑十个场景。`C(tools/stagecommit.cx "$SESSION/stagecommit")`、`C(tools/devsvc-core.cx "$SESSION/devsvc-core")` 后逐个 `B(stagecommit-MODE)`，MODE 为 positive、qualify-fail、hook-fail、snapshot-mutated、hook-timeout、pgid、cas、stale、binding、expired、post-cas-rollback、commondir、restart-lock。每批 `STAGECOMMIT_CHECK assertions=1 failed=0`，观察真实 hook、PID 和回收。CAS 回执丢失且 ref 回 OLD 须 rc 1、UNKNOWN，保留意图。 |
| W1 固定路径 bound-whole main-v2。 | 独立基线 `c3a65f44a`，集成前重基到分段栈。合流等 commit-own 与 devsvc-core 的共同前像和生成物，独立 owner `UNMEASURED`。 | `C(tools/commit-own.cx "$SESSION/commit-own")`、`C(tools/devsvc-core.cx "$SESSION/devsvc-core")`、`B(commit-own-bound-whole)`、`B(devsvc-bound-receipt)`。`CHECK_COMMIT_OWN failed=0`、`CHECK_DEVSVC_GIT failed=0`，真实 hook 成功行唯一，保留 UNKNOWN、RUNNING、index-pending 区别。 |
| W2a U5a v4 -> U5b v3。 | `76b2680c5` 上 argx、sqlite、tsvx 的 pin 与 verifier。owner `UNMEASURED`。 | `B(ext-package-pin)`、`B(extpin-wrapper)`、`B(extpin-3pkg)`（40 秒）、`B(extpin-staged)`（30 秒）。各 failed=0，staged 6 项，缺绑定、删 pin、读错视图须红，保留离线和 lazy-fetch 拒绝。 |
| W2b cx-pkgs U6 v4。 | 外仓 `af9c040`、只读 APE、net.httpd、网络闭包及 textx.chunked，交包索引、摘要和可从远端读取的完整发布 OID。外仓写者 `UNMEASURED`，放行 `cc2`。 | 外仓根 `"$SRC/tools/bound" 55 sh "$APE" pkgs/net/check-httpd.cx --`，`CHECK_NET_HTTPD failed=0`。包索引重生及外仓单独变异入口 `UNMEASURED`。 |
| W3a P2b migration gate v3 -> setup-count -> safe-v4 -> a1 v2 -> a2。R1 random-expr 三路 v4 -> R2 hosttcc 退役 v3 单独验。 | P2b 等清单与 layer API/iface-hash/tlib 投影。R2 等 R1 三路合同与合流前像，重生域索引及登记。migration gate 最终路径、impl-v3 关系、各 owner `UNMEASURED`。 | `T(tools/check-pragma-warning.cx)`、`B(pragma-snapshot)`（55 秒，a2 子限 40 秒），`CHECK_PRAGMA_SNAPSHOT failed=0`，摘要/文件模式/根外链接负例拒绝。`T(tests/run.cx --list)`、`B(random-expr)`、`T(tools/check-affected.cx --part materials)`、`T(tools/check-s9-nightly.cx map)`，预期 `metadata_valid=1`、`CHECK_RANDOM_EXPR ... status=PASS`，两边界种子 0/4294967295、确定性复跑、目标存在拒绝。用 `T(tools/affected.cx --files tools/affected.cx tools/s9-nightly.cx tools/random-expr.cx)` 查 f4c 分片，精确 ID `UNMEASURED`。 |
| W3b PF-NOTES、members-evidence、PF-RP、RE-ARM，及当前名册另列的 no-tcc 清查。 | 分别等说明/CI、pinned prerun 与 lane、limits 投影、reader 及同一 F/两检出/许可摘要。配套窗口为 `cdx-b`（预检再授权）、`cc3`（装箱/runnerprep）、`cdx`（no-tcc 清查）。旧补丁明确 owner `UNMEASURED`。 | PF-NOTES 用 `C(tools/release-notes-preflight.cx "$SESSION/notes-preflight")`、`T(tools/check-release-notes-preflight.cx --tool "$SESSION/notes-preflight")`、`B(release-notes-preflight)`、`T(tools/release-notes-preflight.cx --version "$VER" --root "$TREE" --pre-freeze)`，预期两 PASS，保留冻结后回归。members 用 `C(tools/prerun-drive.cx "$SESSION/prerun-drive")`、`T(tools/check-prerun-drive.cx --main --tool "$SESSION/prerun-drive")`、`B(check-prerun-drive)`，须 START、W0010/W0025 完整 CSV、plan_lanes=3、WALL、END。逗号 rc 2。PF-RP 用 `T(tools/limits-gen.cx --check)`、`B(runnerprep)`（40 秒）、`T(tools/check-runnerprep.cx --build-timeout "$SESSION/rp-negative")`，冷构造、热 reused=1，负例内部 rc 142 无映像。RE-ARM 编译 `C(tools/freeze-renew.cx "$SESSION/freeze-renew")`、`C(tools/check-freeze-renew.cx "$SESSION/check-freeze-renew")`，跑 `./tools/bound 55 "$SESSION/check-freeze-renew"` 与其加 `--prepare-fixture "$SESSION/freeze-renew" "$SESSION/fixture"` 两臂，预期 31/0、6/0。清查跑 `B(compiler-reference-audit)`、`B(no-tcc-cosmo)`、`B(random-expr)`，均 `BATCH_RUN status=PASS rc=0 transport=0`，全树 `findings=0`，保留 28 夹具与历史证据。 |
| W4 A-docs -> B v2 -> 档案更名 -> A3-1/2/3，R3 v2 最后激活。 | 老 Slice A v2 `f63946b4` 缺失，拆 A-docs/A-include，后者随 G1。R3 等 A-include、A-docs、B、A3、R1/R2 与 G1。archive-refs/doclinks 配套 `cdx`，其余 `UNMEASURED`。 | `T(tools/doc-links-gen.cx --check)`、`B(doc-links)`、`B(check-archive-refs)`、`C(tools/check-no-tcc-cosmo.cx "$SESSION/no-tcc-cosmo")`、`T(tools/check-check-no-tcc-cosmo.cx --tool "$SESSION/no-tcc-cosmo" --root . --fixtures-only)`、`B(no-tcc-cosmo)`、`T(tools/check-dup-census.cx --check)`。A3 批次逐个 `B(optimization-closure-0-4)`、`B(optimization-closure-5-9)`、`B(optimization-ccdiff)`、`B(optimization-ccdiff-2)`、`B(optimization-ccdiff-3)`、`B(optimization-ccdiff-4)`、`B(optimization-cli)`、`B(release-flow)`、`B(release-flow-notes)`。各 PASS，非 closure 六参数负例 rc 2。最终 R3 零发现，保留 7999/8000 NUL、跟踪 symlink、固定档案摘要等具名负控。 |
| W5 U6 unisacc v2 -> U8 textx pin -> G1。 | 等 W2a pin 验证，以及 W2b **已发布且远端可达的 U6 cx-pkgs 完整 OID**、包索引和摘要。另等 **独立可达的 U8 textx 输入及该输入自己的 OID、包摘要**。另等 `cdx-b` 的 U5b。两份最终补丁、基线和实际可达性 `UNMEASURED`。新名册的 v0.1.17 执行窗口 `cdx-c`，合入 `cc2`。 | `T(tools/check-ext-net-httpd.cx)`、`T(tools/check-ext-net-httpd.cx --mut)`、`T(tools/check-tier-census.cx)`、`T(tools/reg-manifest.cx --check)`，逐跑 `T(tools/check-textx-NAME.cx)`，NAME 为 dkfeed、http、isotime、json-build、json-edit、json-emit、regex、zlfeed。零失败，`EXT_NET_HTTPD_MUT failed=0`，manifest `bad=0 hard=0`。重算基础 SID，预期内核上下文不漂移，G1 的自举和六目标验证以实际身份绑定。G1 精确命令 `UNMEASURED`。 |

## 名册对账

| 状态 | 原计划行 | 当前名册或路线图行 | 处置 |
| --- | --- | --- | --- |
| DRIFT | 依赖图 37/38，主手册 32 至 87，W1 老栈且 U1a 6 项。 | 名册 `V16-devsvc-branches DOING`，版本名册第 99 行 `V16-merge-kit-prepare-residue v0.1.17 QUEUED / U2 v5`（`4743c89d2`）。路线图 358 记 U1a 8 断言、U1e CLI/环境 rc=0。 | 用现版 8 断言合同。W1 现状表基线 `9869db817` 为 4 CLEAN、8 DRIFT，正例两次 SNAPSHOT 前停，当前整波 `UNMEASURED`。kit-prepare 残留调查随 v0.1.17。 |
| DRIFT | 依赖图 39，U5a -> U5b。 | 路线图 358 已记 U5a v4。版本名册 111 `V17-U5b-redo v0.1.17 cdx-b QUEUED`，原补丁缺失。 | U5b 由 `cdx-b` 重做，纳入 v0.1.17 的 W5 前置。 |
| DRIFT | 依赖图 41，P2b a1/a2 与 R1/R2 全闭合。 | 路线图 358 记 P2b-a1 已落，349/357 记宿主退役与 W3a/W3b 收口。版本名册 112 `V17-P2b-a2 v0.1.17 cdx QUEUED`，原件缺失且需重生 layer-api。 | a2 由 `cdx` 在 v0.1.17 接续，以原证据认定各子项。 |
| DRIFT | 依赖图 42，W3b 四个预冻结项目。43 把 R3 列在 W4 末项。 | 名册 83 `V16-W3b ... no-tcc closeout inventory and fixtures ... cdx DONE`。78、79 列装箱/runnerprep 和冻结感知再授权 DONE。 | 同名清查与四个历史工具门分别核证。 |
| DRIFT | 依赖图 43，G1 后激活 R3，老 Slice A 单片缺失。 | 路线图 357 有 Slice B/no-tcc 审计。路线图 386 与版本名册 110 指定 `V16-A3-1-purge-landing cdx QUEUED`，A3-2/3 已合入。版本名册 116 另列 `V17-A-include cdx QUEUED`，等 W5。 | 本版到 A3-1。保留既有审计身份，后续 R3 和 strict 跟最终 G1。 |
| DRIFT | 依赖图 40、44 等 U6 发布 OID、U8 可达输入，顺序 U6 -> U8 -> G1。 | 路线图 387 和版本名册 113 至 115 把 `V17-U6-httpd`、`V17-U8-textx`、`V17-W5` 登记为 `cdx-c QUEUED`，并把 U5b 加为 W5 明确前置。 | v0.1.16 延后 W5。v0.1.17 收齐已发布 U6 OID、可达 U8 输入和 U5b 后启动，实际可达性 `UNMEASURED`。 |

## 当前批次入口核对

对版本名册 `9760bcfb2` 与主检出名册提交 `f90248bdc` 记录的单元状态，用各待验树的实际 `tests/batches.tsv` 复核入口和内限。下面是版本基点 9760bcfb2 的读查结果，门禁实跑仍为 `UNMEASURED`。

| 状态 | 主手册位置和计划入口 | 版本基点见到的交付入口 |
| --- | --- | --- |
| DRIFT | 第 32 至 87 行。W1 十三条 `stagecommit-*`。 | 当前批次表没有该组，需等 W1 源码和登记一起交付。 |
| DRIFT | 第 91 行。 `extpin-3pkg`、`extpin-staged`。 | 当前有 `ext-package-pin`、`extpin-wrapper` 和 `precommit-extpin`。对照同用例和收据后才能确认替代覆盖。 |
| DRIFT | 第 131 行。PF-RP 的 `runnerprep` 批次计划按 40 秒。 | 当前 `tests/batches.tsv:1000` 外限 55 秒。执行 PF-RP 计划时保留更紧的 40 秒，另认工具真实构造限。 |
| DRIFT | 第 146 行。老批次名 `check-archive-refs`。 | 当前 `tests/batches.tsv:424` 登记 ID 为 `archive-refs`，源码仍为 `tools/check-archive-refs.cx`。当前树使用 `B(archive-refs)`。 |

冻结看板当前没有波次表读取入口。
