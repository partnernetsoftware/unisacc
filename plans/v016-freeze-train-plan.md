# v0.1.16 冻结列车执行表

集成者运行。以下是 v0.1.15 的实测或带明确端点的观察区间。时间缺收据记 `UNMEASURED`。阶段预算取 `plans/v0.1.15.md`，个别调度站预算取 `tools/freeze-day.cx` 的 `g_specs`。工具硬限另列，两者各自生效。全列车设计限为 F 激活后 7200 秒，并保留各工具和子批原限。超出阶段预算保留进程终态和原始证据，回报集成者重排。旧版阶段时间不预测新版达标。

## 输入与命令

`VER=0.1.16`，`PREV=0.1.15`。`F` 为本版最终冻结完整 OID，`PREV_REV` 为上一版已公开标签对象对应的完整提交。`ROOT` 为可信协调器根，`ACCEPT_ROOT` 为绑定 F 的只读源，`CHAIN_BASE` 为链输出基目录，`CHAIN_DIR` 为其 F 子目录，`APE` 为已读回的同候选，`RUN_DIR` 为 F 和 APE 绑定的预跑输出目录，`STAGE` 为单会话发布区，`PACK_SRC` 为从链提升且逐件核过的输入，`LAYOUT` 为打包布局，`STRICT` 为本版折叠输出。路径使用绝对值。

表内 `CX(FILE ARGS)` 表示从相应根执行 `sh ./unisacc.com FILE -- ARGS`。站点预案用 `sh ./unisacc.com tools/freeze-day.cx -- plan --version 0.1.16 --branch v0.1.16 --repo "$ROOT"`，取各 `FREEZE_STEP` 的实际参数。生成后用表内入口核对 F、候选 SHA、阶段回执和门禁。此表只排步骤，没有发起冻结或发布。

| 顺序与站点 | v0.1.15 秒及口径 | 预算 / 硬限（秒） | 执行与放行证据 |
| --- | --- | --- | --- |
| 01 槽号、内容截止、合入预览、合入门、服务和写锁（S0-preview/gates/devsvc-alive/lock） | UNMEASURED | 60 / 300 / 30 / 60 各自为站预算 | 查上一公开版和发布计划，取 `freeze-day plan` 的四条本地命令。预览 READY、棘轮、服务 pong 和 FREEZE_BROADCAST，冻结看板需 READY=yes。磁盘见下面四项改动。 |
| 02 合入、核树、编号与冻结行（S0-merge/verify-tree/freeze-slot） | 9，编号 C0a 1796043829 到 F 1796043838，单独合入 UNMEASURED | 300 / 15 / 120 站预算，全车 7200 自 F 起 | 核实际合并父与 MERGE_TREE_MATCH。`CX(tools/freeze-cut.cx --check --version "$VER" --repo "$ROOT")`，放行后 `CX(tools/freeze-cut.cx --cut --use-existing-plan --version "$VER" --deadline-epoch "$FREEZE_DEADLINE" --repo "$ROOT")`。C0b 仅冻结表，第一父 C0a。 |
| 03 起链前置 S1-light/mid/chain 及登记闭合 | 316，F 到链 OWNER，含等待。各门 UNMEASURED | 阶段 480。S1 分别 45 / 50 / 55 | 按 `freeze-day plan` 的 S1 分组运行 `chain-ready --version "$VER" --only GATE`，全门核对，另跑 `CX(tools/affected.cx --registry-closure)`，拒绝数 0。受监控的 phase、PID/PGID 与输入记录齐全才起链。 |
| 04 正式主链 S2 | 1784，OWNER 1796044154 到 EXIT 1796045938。首分段 1796044197 到 EXIT 为 1741 | 设计 1740。S2 站 1800。历史守护 deadline 6704，分段 270，历史记录的单尝试例限 90 | `CX(tools/bg-candidate.cx start --rev "$F" --root "$ROOT" --base "$CHAIN_BASE" --deadline-s "$CHAIN_DEADLINE_S")`。身份帮手显式传入干净环境，记录 OWNER 与 EXIT。`CX(tools/bg-candidate.cx promote --check --rev "$F" --root "$ROOT" --base "$CHAIN_BASE")`。旧收据 503/503，EXIT rc=0，候选 14 个输入。 |
| 05 候选固定点、G26 收据、预跑输入和装箱（S3-inputs） | UNMEASURED | S3-inputs 60。G26 构造和每波各 55 | 按发布规程 G26 用同一 F/APE 编译 affected，8 波各 4 片，合并须 32 片通过。`CX(tools/prerun-inputs.cx --rev "$F" --version "$VER" --prev "$PREV" --prev-rev "$PREV_REV" --ape "$APE" --dir "$RUN_DIR")`。`CX(tools/prerun-drive.cx plan --ids-file "$RUN_DIR/ids.txt" --times-file "$RUN_DIR/times.tsv" --priority-file "$RUN_DIR/priority.tsv" --out "$RUN_DIR" --normal-jobs 8 --window-lanes 3)`。记录实际计划参数。 |
| 06 预热及暖机窗 W0000 | 历史独立预热 UNMEASURED。材料 61.180。暖机 58.030 / 58.029 超时，后一次 5.461 | 单窗 58。本版预热单工具 40、总上限 240、外层 280，默认 4 路，最多 60 工具 | 新版 `prerun-run` 在首窗前内置 `prerun-prewarm --root "$ACCEPT_ROOT" --plan "$RUN_DIR" --max-tools 60 --total-s 240`，看 `PRERUN_PREWARM`，只写准备状态。 |
| 07 预跑实际窗口、红停、恢复（S3-run） | 最后一次 1934.492，官方 `run.done` 的窗口累计，ran=61 / skipped=178，含各次重启的总墙钟 UNMEASURED。链 EXIT 至最终 run.done 18343 为含等待的整段观察区间。 | 阶段 3000。S3-run 站 2280。内部监督 10800、外层 10830。每窗 58，保留每批子限 | `timeout -k 5 10830 sh ./unisacc.com tools/prerun-run.cx -- --root "$ACCEPT_ROOT" --candidate "$APE" --out "$RUN_DIR" --version "$VER"`。监督器执行 resume/no-keep-going，状态使用 `CX(tools/prerun-run.cx --status --out "$RUN_DIR" --version "$VER")`。红停只按同 F、APE、strict 摘要及有效许可续跑，`MANUAL_RESUME` 不记 PASS。历史逐窗秒为 `release/evidence/0.1.15/prerun-supervise.log` 每行 `wall_ms/1000`，计划成员在 `prerun-windows.tsv`。 |
| 08 并行准备 S3b/S3c | 早 CI、文档预检各 UNMEASURED | 600 / 600 站预算 | 有安排则用 `CX(tools/ci-early.cx --rev "$F" --version "$VER")` 与 `check-release-prep --part notes/rollback` 两条预案命令。正式 X 的六格 CI 在后续另核。 |
| 09 补跑、strict 折叠、预跑归档（S4） | 754，最终 run.done 到 strict-final 文件落点，含补跑与等待。两个显式补跑分别 45.159、19.804。fold 和 archive 各自 UNMEASURED | 阶段 300，S4 站 180。每个实际补批保留登记限 | 先用新 strict 文件补跑，保留旧 FAIL/UNKNOWN。`CX(tools/prerun-drive.cx merge --in-dir "$RUN_DIR" --out "$RUN_DIR" --version "$VER")`，日志关闭后 `CX(tools/prerun-drive.cx archive --in-dir "$RUN_DIR" --repo "$ROOT" --version "$VER")`。历史 340 份、904 批、missing=0，874 PASS / 9 FAIL / 21 UNKNOWN / 0 INVALID。 |
| 10 冻结锁守卫与发布身份（S4b。S8b 发车前再验） | 两次续锁耗时 UNMEASURED。历史主检出合入 M，03:20:19，F 的 SOURCES_SID 在 M 上复验一致 | S4b/S8b 各 30 全站预算，当前锁和冻结到期均须覆盖发车。本表沿用 7200 总设计限 | 查冻结与租约 的实际剩余时限和输入身份。若须重新授权，按集成者具名 RE-ARM 回执处理并核实际引用。历史续期 `c0a7cfd66` 是独立证据，后续不借用它。 |
| 11 提升链输入、打包与预热（S5） | pack、warm 各 UNMEASURED，归档 `pack-run.out` 只给产物和摘要 | pack/warm/dry 阶段 600，S5 站 300，release-chain 每个子 55 | `CX(tools/release-run.cx --pack "$ROOT" release/candidate.tsv "$PACK_SRC" "$STAGE/pack" --chain-out "$CHAIN_DIR")`，如需对照快照用正式 `--snap` 参数。`CX(tools/release-exec.cx --warm "$STAGE/pack/candidate.tsv" --layout "$LAYOUT" --out "$STAGE/warm")`。核 SOURCES_SID、FIXEDPOINT、CANDIDATE、九件资产与回滚。 |
| 12 prep、stage-a、X 提交与推送、stage-dry（S6/S7/S8） | prep、stage-a、dry 各 UNMEASURED。X 提交 03:27:04，发布 INDEX X 行 03:27:58，后者比提交记时晚 54 秒 | S6/S7/S8 各 180 站预算，release-chain 每子 55 | `CX(tools/release-chain.cx run --inputs "$INPUTS" --state "$STAGE/state" --layout "$LAYOUT" --from 1)`，按实际完成步续从 3 或 4，先核 X 的暂存交件、远端父及 `X_PUSHED`。绑定同一 `STRICT`，stage-dry 要在已提交树重跑。 |
| 13 发布执行取 X、草稿上传与首读回（S9 exec-1/2） | 75，INDEX X 行到首条草稿读回。草稿写入自身和读回各自 UNMEASURED | S9 站 720。执行/CI/公开阶段 900。每次前台观察至多 55 | 按 S9 启动后台 `release-exec --execute release/candidate.tsv --layout "$LAYOUT" --out "$STAGE/exec" --strict "$STRICT"`，以实际 job 和 INDEX 为准。核标签和双远端、九件资产 SHA。`--from-step` 从指定步继续整个后缀。 |
| 14 CI 派发并核六格（exec-3） | 630，03:29:13 到 03:39:43，实际 run 46495732375。最终再读取另于 03:42:43 | 沿用 S9。release-chain 在源码注明 CI 轮询上限 1500，调度预算 900 独立 | 核正式 X 同候选，原生六格通过，实际 42 PASS，无 fail/invalid。CI id、先前 FAIL 回执及重试按真实结果记录。 |
| 15 Y1、公开、公开读回、Y2（exec-4/5/6/7） | Y1 到公开 11。公开到读回 17。读回到 Y2-done 11（Y2 自挂账到 done 10）。各子实际墙钟 UNMEASURED | 沿用 S9。阶段 900 | Y1 冻结证据和决定摘要，公开 Latest，九件资产全量再读回。Y2 先核字节再落库。历史 F 到公开 23948 秒，远超 7200。 |
| 16 公开后 S10、装根、解冻 | Y2-done 到 INDEX post-publish 212，涵盖记账到该行。1 至 8 实测分步秒各 UNMEASURED | S10 站 480。release-post 每子 55 | `CX(tools/release-post.cx run --version "$VER" --dry --repo "$ROOT")`。先生成七件备份并执行 `release-chain backup-evidence --verify`，再用正式 `release-post run --execute`。顺序是 INDEX 封存、序号标公开、备份、指标、已公开根升级与摘要/冒烟、清理命令预览、整理补丁命令预览、绑定 Y2 并 root-current 验证后解冻。以 `RELEASE_POST status=DONE` 收口。 |

## G26 收据执行参数

在可信 Git 根导出冻结 F 的跟踪路径到新文件 `$TRACKED`。从同一 F 的只读源归档根编译一次 `$AFFECTED`，将 `$TRACKED`、`$RECEIPTS`、`$APE`、`$AFFECTED` 设为绝对路径，`$RECEIPTS` 是新目录。取 `$AFFECTED_SHA` 为实际编译件摘要。

```sh
git ls-tree -r -z --name-only "$F" -- cxroot.tsv cx ext src tools tests include > "$TRACKED"
timeout -k 2 55 sh ./unisacc.com -o "$AFFECTED" tools/affected.cx
sha256sum "$AFFECTED"
UNISACC_REGISTRY_PLAN_TRACKED="$TRACKED" timeout -k 2 55 "$AFFECTED" --registry-plan-wave FIRST END 32 "$APE" "$RECEIPTS"
sh ./unisacc.com tools/chain-ready.cx -- --registry-plan-evidence 32 "$APE" "$RECEIPTS" --root "$ACCEPT_ROOT" --affected "$AFFECTED" "$AFFECTED_SHA"
```

按 `0 4`、`4 8`、`8 12`、`12 16`、`16 20`、`20 24`、`24 28`、`28 32` 逐波执行第四条命令。每波须 PASS，终门须 `REGISTRY_PLAN_MERGE PASS`、`READY yes`、rc 0。长预跑使用集成者已登记的后台监督入口，表中外层 10830 秒是监督硬限。前台读取一次结果仍限时。

## 本版四项变化

| 介入站 | 名册证据 | 本版执行证据 |
| --- | --- | --- |
| 01 起车前磁盘估算 | `V16-train-disk-estimate`，cdx-b，`2bbbb6d48`。磁盘列和看板 `c21a3493c`、`e449fb81a`。 | `CX(tools/train-disk-estimate.cx "$ROOT" 0.1.15 "$CACHE" "$OLD_CHAIN" "$OLD_PRERUN" "$WORK")`，保留 retained_bytes 和 cache/work 实测余量。历史 e3 增长、历史峰值仍 `UNMEASURED`。看板三卷以实测门槛判，计划回收只供参考。 |
| 06 首窗预热 | `V16-prerun-prewarm`，cc3，`0e67591cf` | `PRERUN_PREWARM`、每入口 rc 和 wall。预热证明 run-cache 已准备，批次结果由窗口出。 |
| 07 窗内峰值负载 | `V16-prerun-window-peak-load`，cc3，`b4271e95e` | 绑定每窗的 `peak_load1_x100`、`peak_running`、`peak_batch_procs`、`samples` 与窗口终态。v0.1.15 的五次 rc=124 有窗口壁钟证据，负载因果 `UNMEASURED`。 |
| 05/07 预跑装箱 | `V16-prerun-pack`，cc3，`ce10124d2` | 近限批独占窗口、通道上限、受限 runnerprep 和 STOP 告警。旧首轮 W0160/W0162/W0169/W0219/W0227 各 58.027/58.024/58.032/58.027/58.025 秒，全部 rc=124。37 项后来有独立串行恢复。 |

证据定位以 v0.1.15 F `3d2dba6a59a1a12c16b8127a96dac118d0e0d8a1` 为锚。链 OWNER 在候选 `owner.tsv`，正式 chain-run.tsv/exit.tsv 的摘要及备份路径在 `release/evidence/0.1.15/backup-evidence.tsv`。候选提升、预跑计划与日志、发布时刻和公开后步骤分别在同目录 `chain-promote.txt`、`prerun-windows.tsv`、`prerun-supervise.log`、`INDEX.tsv`、`release-post-state.tsv`。折叠口径与两补跑外墙钟见 `release/notes-0.1.15.md`。第 09 行文件时点取原始 `run.done`/`strict-final.tsv` mtime，证据复本的复制时间不能充当这些端点。
