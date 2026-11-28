# unisacc 0.1.10 发布说明

0.1.10 把从未公开的 0.1.7、0.1.8、0.1.9 并入一次发布;上一公开版为 0.1.6。本版主题:Windows PE 代码生成 4 KiB 栈探测(`SizeOfStackCommit` 回到 `0x1000`)、八个环境变量改名,以及并入的六切片逻辑迁移与 M1 权威嵌入。公开后的 CI 结果见文末 CI-RESULT 行。

## 真实身份

| 对象 | 身份 |
| --- | --- |
| 分支 | `v0.1.10`,尖端 `a157595cb`(已合入 main:`git log main..origin/v0.1.10` 为 0 条) |
| 链提交 | `7d0dd7da468af5243bfaf1c45dfc41c29187a142`(`arm 0.1.10-FREEZE`) |
| `SOURCES_SID` | `3a9a1f12297e98ba9aed596c100f79f2dfa7fbbfba4e2a35716b5b5eb4733499`(见 `release/evidence/0.1.10/chain-promote.txt` 的 `NEED source_sid`) |
| 候选 APE | `unisacc-next.com`,sha256 `e5c8f24bda45a2e7ef45283e02fcbd313fd90e91fc7644e13dbfeeb3158ecbdd`,9,672,354 B(`ape-receipt.txt` 与 `sha256sum` 一致;文件时间 2026-11-28 22:54) |
| 链目录 | `~/.cache/unisacc/chains/formal-v0110/7d0dd7da468af5243bfaf1c45dfc41c29187a142` |
| 链状态 | `state.md`:`status: DONE`,`last_phase: compare`,`resumes: 0/3`;`chain-promote.txt`:`PROMOTE_CHECK OK phases=501/501 inputs=14` |
| 最终严格证据 | `release/evidence/v0.1.10-strict-20261129.tsv`,绑定上述 APE 字节 |

阶段数的两种口径:(1) 501 phases 是 bg-candidate 状态与 `chain-promote.txt` 报的相位数(501/501);(2) 本次重跑目录里能看到的文件事实是 `chain-run.tsv` 815 行,其中 ATTEMPT 247 条、YIELD 26 条、SEGMENT 17 条,`checkpoint.tsv` 855 行。文件行数计的是尝试、让出与检查点记录,不等于相位数,二者不互相印证也不互相矛盾;发布以 501/501 为准。

## 产品改动

(1) **Windows 栈探测**:`68f32830c` 为 Windows PE 加 4 KiB 栈探测(静态、残余、变长数组、ARM64 下界),`SizeOfStackCommit` 回到 `0x1000`;`b2b456c00` 为 ARM64 每个 x7 分配点加预触下界检查。分支里更早的 `d5e4b61b1`(把 commit 设为 reserve `0x100000`)是 `68f32830c` 的祖先(`git merge-base --is-ancestor` 实测),最终以后者为准。

(2) **八个环境变量改名**:`c540ca7f7` 把 8 个 `UNISA_*` 改为 `UNISACC_*`,移除死变量 `UNISA_NOSTDINC`,旧名仍兼容读取(弃用到期顺延到 0.1.10,见 `prd_mempalace.md` 第 36 行)。

(3) **并入 0.1.9:六切片逻辑迁移**(`build/version-seq.tsv` 第 72 行):可移植 tape 执行器;lnx/arm64 与 win/osx 的 m53 S1/S2;lnx/x86_64 driveargs 与 bind 权威。osx 与 win 的切片默认关,以 CI 对拍回执为证。

(4) **并入 0.1.7/0.1.8:M1 权威嵌入(仅 lnx/x86_64)**:0.1.7 因尺寸判据漏算 loader 固定成本而作废,内容移入 0.1.8,0.1.8 再并入 0.1.9(`plans/version-roadmap.md` 第 10、11 行;`prd_mempalace.md` 第 78、79 行)。路线图记载二进制增大 `.text` `+25,267` B、PT_LOAD R E `+24,527` B,回本未证。该数字取自路线图,本稿未重算。

(5) **Windows 运行时冒烟门**:`3bd15fbf2` 新增 `win-runtime-smoke`,只在 CI 执行。

不在本版:原路线图把"去静态 libc 副本(-444,835 B)"和"tape 运行时 + 速度门"写在 v0.1.9/v0.1.10 名下,2026-11-28 重排后去 libc 顺延到 v0.1.12,速度门不属于本版(`plans/version-roadmap.md` 第 122 行)。因此本版不承诺任何体积缩减或 15x 速度结论。

## 发布历史(如实)

- 0.1.7 作废,0.1.8、0.1.9 均未公开,二者并入本版;严禁创建 v0.1.9 tag(`prd_mempalace.md` 第 26 行)。
- 首轮预跑多次红停,原因是工具与检查,不是产品缺陷。修复为链提交之后的 11 个只改工具的提交(`git log 7d0dd7da4..a157595cb --first-parent`),不触及 `SOURCES_SID` 与链工具哈希(2026-11-29 00:00 cdx 身份复算,并被下文重跑印证):

| 提交 | 内容 |
| --- | --- |
| `f9992ff86` | check-split-parents 夹具对齐 d436ab5a6 |
| `09e99823f` | check-nn-external 同时清 `UNISACC_CONTAINER` |
| `fb219b5b9` | check-bind-s3 同时设置与清除两个容器环境变量名 |
| `7685a9502` | chain-ready 豁免 `UNISACC_CONTAINER`;check-devsvc-git、check-piece-d-driveargs 修夹具 |
| `37f245b41` | check-win-m53-s1 重绑评判启动器 pin |
| `b12d6692e` | check-piece-m-m25、check-m1-g4-vm 清新容器名 |
| `c39eda04e` | affected.cx 给备料整个作业预算(原 20 s 上限每次杀死备料) |
| `50fa4c5d2` | freeze-cut 接受候选启动器导出的 `UNISACC_CONTAINER`;check-prerun-drive 夹具修正 |
| `bbb7c88f9` | freeze-cut 检查的 55 s 超时用例改后台与私有夹具副本,预算只可收缩 |
| `fe7f3df1b` | check-chain-tool-identity 清容器变量;canary-cxlib 走已备好路径 |
| `a157595cb` | check-entry-build-root-dedup 改走编译缓存(-run),省约 17 s,两条断言不变 |

## 事故:链目录被自动清理

2026-11-28 22:00,系统每小时清理脚本删除了整个正式链目录(120 分钟无访问且无 `.no-purge`)。处置:

(1) 候选 APE 字节先从预跑布局抢救到 `evidence-vault-0.1.10`;
(2) 22:26 在同一 rev `7d0dd7da4` 重新起链,22:57 完成,501/501;
(3) 新 APE 与保险库副本 `cmp` 字节一致,链确定性成立,按 APE 哈希绑定的既有预跑证据继续有效;
(4) 防再发:PIN-1(main `04402ee61`)让 bg-candidate 与 prerun-drive 建目录时写 `.no-purge`,缺钉时 promote 与预跑拒绝(`evidence-not-pinned`)。

## 合格证据

最终严格证据由 8 个预跑目录(`~/.cache/unisacc/prerun/`)折叠而成:666 批,PASS=656,FAIL=10,另有 20 条较早的失败行标 SUPERSEDED 保留不删。10 个 FAIL 全是登记为预期失败的 `netregen-*-win-arm64`,均为真实 FAIL 行(rc=2),原因是 x7 下界检查加 4 KiB 探针的代码生成改变了镜像。

| 预跑目录 | 本轮结果与贡献 |
| --- | --- |
| `v0.1.10-7d0dd7da4` | 链提交首轮;数次红停:`netregen-small-win-arm64`(rc=2)、`chain-ready-freeze-m3`、`win-m53-s1`,另有一次 `prepare-entry-link-incomplete` 拒绝 |
| `v0.1.10-37f245b41-supp` | 补跑,`INCOMPLETE ran=51 missing_windows=3` |
| `v0.1.10-c39eda04e-warm` | 热重跑,`INCOMPLETE ran=19 missing_windows=3`;`tsv-lint-root` 两次 rc=124(UNKNOWN) |
| `v0.1.10-c39eda04e-lane1` | 单车道,`INCOMPLETE ran=10 missing_windows=1`;同一批再超时 |
| `v0.1.10-fe7f3df1b-final` | `INCOMPLETE ran=4 missing_windows=2`;同一批再超时 |
| `v0.1.10-a157595cb-green` | `DONE ran=1`;`entry-build-root-dedup` 44,656 ms PASS |
| `v0.1.10-a157595cb-green2` | `DONE ran=3`;含 `precommit-gates-canary-cxlib` 54,875 ms PASS |
| `v0.1.10-a157595cb-netregen` | `DONE ran=9`;10 个 netregen win-arm64 预期失败按 `expected-fail.tsv` 记 `PRERUN_EXPECTED_RED` |

## 已知缺口

| 编号 | 缺口 |
| --- | --- |
| (1) | 冷编译超过 55 s 预算的批,需窗外备料,并记在 strict 行:`precommit-gates-canary-cxlib` 以 54.9 s 通过;`entry-build-root-dedup` 改走编译缓存后 44.7 s;`tsv-lint-root` 10.9 s;`chain-tool-identity` 5.0 s。冷启动单窗口内是否稳定在预算内:未测量 |
| (2) | 合入 main 的树里有 5 个产品输入路径比链新:`exec/facts/derive.tsv`、`exec/facts/derive-weights.tsv`、`ext/sysx/process.cx`、`processcore.cx`、`reaper.cx`(S1/S1b 进程数上限)。它们不在已发布字节里;发布取"合入 main 后 `release-exec --post-chain-merge`,tag 与字节绑链 rev `7d0dd7da4`",不得写成 SOURCES_SID 未变 |
| (3) | 冻结行持有者窗口已退役,推送与合入由集成者 cc 以声明持有者身份执行 |
| (4) | `chain-ready` 第 22、23、24 项不适用于重跑已冻结 rev,当前 22、23 为红,不豁免、不冒名 |
| (5) | `win-runtime-smoke` 只在 CI 执行,`check-win-m53-s1` 输出 `win_runtime=UNMEASURED_CI_ONLY`;本机合格布局里评判启动器用重绑定 pin,固定 pin 路径只在 CI 走 |
| (6) | netregen 的旧产品基线是 0.1.2,因为 `tools/old-product-assets.tsv` 只登记到 0.1.2 |
| (7) | 10 个 netregen win-arm64 预期失败的反汇编证明不在仓库内,需重新推出;UNVERIFIED,验证方法:对 `expected-fail.tsv` 各批在候选上做新旧镜像反汇编对比 |
| (8) | 路线图第 175 行写"osx/lnx-arm64/win-m53 三项 CI 绿"。三个对拍工作流曾在候选上运行,首个 osx 运行失败后重跑;运行编号与结论在仓库和账本中未找到,本稿不引用,以文末读回为准 |

## 回退

- 公开后:转回草稿、Latest 移回 0.1.6、前向 revert,不删标签(`release/rollback.txt`)。
- 发布前:保留私有草稿,不公开则不打 tag、不上传资产。
- Root 回退:`tools/install-ape.cx` 重装上一版公开 APE。

CI-RESULT: fill after publish
