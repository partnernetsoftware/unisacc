---
name: unisacc-orch-review
description: 对执行者交付做对抗复核并裁决能否落库时调用;覆盖交付要求(先红后绿、变异自证、mutation-gate 口径)、检查真实性、高负载判读、两轮封顶与安全子集、复核者对抗清单与落库前补跑项。
---

# 对抗复核与落库裁决

复核者独立于作者,不信自报,自己核。关键路径补丁(提交门、运行器、dvqualify、release-*、register、install-ape)必须经复核者,可用代理定义 `unisacc-gatekeeper`。

## (1) 人工评审前先检验证据新鲜度

- 对以执行结果为验收证据的交付，先运行 `sh ./unisacc.com tools/mutation-gate.cx -- execution --produce '生产命令' --judge '判分命令' --assertion PASS_NAME --expect-missing MISSING_NAME --expect-stale STALE_NAME`。两个命令都收到本轮 ID (`$1`) 和证据路径 (`$2`)。生产命令走实际入口并写证据，判分命令走真实验收判据、只读证据，并核本轮 ID。基线以 rc 0 输出 `PASS<TAB>PASS_NAME`，拒绝以 rc 1 输出 `FAIL<TAB>MISSING_NAME` 或 `FAIL<TAB>STALE_NAME`，标记写到 stdout 且单独成行。两个拒绝名必须不同，且对应实际缺件与陈旧分支。
- `delete-run-step` 省略本轮生产并移除证据。`feed-previous-output` 省略本轮生产，把此前通过的证据字节放到同一路径。两项 `MUTATION_EXECUTION` 都须为 `KILLED` 再进入人工评审。`SURVIVED` 退回修判据，`UNMEASURED` 补跑。不能用退出失败、超时或错断言折算为击杀。
- 两种变异共用一个新 ID 和证据路径，随后同 ID 实跑必须通过。评审者核对判分不会在内部重新生产证据，且 ID 绑定到实际完整输入和执行。原始末行回放和 receipt 字段单测是不同验收入口，比较裁决前先对齐命令与材料。纯静态交付注明此步不适用。

## (2) 交付要求

- 先红后绿:贴改前失败原行与改后通过原行。原因:只有绿行无法证明检查能检出缺陷。
- 至少 3 个变异,各自转红并贴检出原行。复核者再做至少 1 个与自报不同的变异。
- 关键路径补丁跑 `sh ./unisacc.com tools/mutation-gate.cx`:
  - 口径 `min-score 0.6`;`uncovered>0` 默认失败。
  - (实验口径,MUTATION_DIFF verdict 暂不作落库门,供复核参考)若补丁触及产品路径(`src/`、`cx/`、`exec/`),可经 `devsvc x --bg --par 1 -- sh ./unisacc.com tools/mutation-gate.cx -- run --scope product --coverage-check --build 'CMD' --expect-fail NAME ...`(总超时 `--deadline-s` 默认 240s 含 `prep` 与 `worker`);贴 `MUTATION_DIFF`、`MD_SURVIVOR` 与 `MD_NOT_LIVE` 行,产品击杀须绑定命名断言且 `cov` 须独立探针实测触发,要求 `survived - adjudicated == 0`、`not_live == 0` 且 `cov_not_live == 0`。
  - 确有不可覆盖项时用 `--allow-uncovered` 并配 `--adjudicated` 写明裁定理由。原因:豁免要留痕,不能静默。
  - 贴 `MUTATION_GATE` 与 `MUTATION_COVERAGE` 行。
- 断言只迁移不删;无新开关时行为逐字节对拍;冷环境耗时测三次。
- 送审信封固定五项,缺一项不起守门员,直接退回(2026-12-09,依据 fable 统计:34 份复核约 41% 需第二轮,至少 11 份缺作者自证):(a) 先红原行;(b) 夹具名清单;(c) /tmp 清单差;(d) mutation-gate `--select guard` 回执路径与 `MUTATION_GATE` 行(guard_survived 须为 0,新守卫为 0 时写明);(e) COMMIT_OWN_DRY 行。并发与锁语义的改动另附双进程夹具(持锁见证、inode 核对)。
- 失败输入清单逐条对应夹具名(简报第七段列的每个读失败与绕过面,各有一个夹具)。
- 新增行家目录绝对路径命中 0(`tools/no-home-path.cx --staged`)。
- 回报由 `tools/handoff-check.cx` 生成,编排者只收其输出,执行者自述的"完成""无回归""既有失败"不作证据:
  - 末行 `HANDOFF passed= failed= unmeasured= deferred= review=`;rc 0 才算干净,rc 1 有失败,rc 3 有未测、延后或待复核项,逐项处理不得略过。
  - 声称"既有失败"时用 `--vs REV --cmd '命令'`:同命令在工作树与 REV 的 git archive 各跑一次并贴两侧原行;当前失败而 REV 通过判 FAIL,两侧同一行失败判 REVIEW_REQUIRED 由复核者裁定。
  - 没做完的事用 `--defer 名称=原因` 声明,或让 tests/batches.tsv 新增行带非 IMPLEMENTED 状态,都计入 `deferred=`。原因:自述会漏报延后项,机械输出不会。

## (3) 检查必须真实

- 检查调真实入口(仓内工具本身),不测文件内重写的副本。原因:副本与真实入口会漂移,检查绿而产品坏。
- 不空壳、不桩化:检查体里必须有能失败的断言。
- 不缓存测试结论冒充执行。

## (4) 高负载判读

高负载下新旧结果一致只能说没变坏,不能记绿灯。超时与未跑写 UNMEASURED。原因:负载掩盖的超时与竞态在低负载时才现形,反之亦然。

## (5) 两轮封顶与安全子集

- 复核至多两轮;第二轮仍阻塞则退回作者拆小,不开第三轮。原因:第三轮通常是在同一错误设计上打补丁。
- 阻塞时给可立即落地的安全子集(例如只落检查不落行为改动),让流水线不断档。

## (6) 复核者对抗清单

| 维度 | 要问的问题 |
|---|---|
| 完备性 | 缓存键是否漏项(输入文件、工具版本、环境);读取方与依赖是否全列 |
| PID 复用 | 判活是否只看 PID;应同时核启动时间或 PGID |
| 符号链接 | Root、快照、锁文件是否可能是符号链接;是否拒绝或解析 |
| 并发 | 两个实例同时跑会否互写;共享表写是否持锁 |
| 崩溃中途 | 写到一半被杀,残留是否被下次误认为完成;是否原子改名 |
| 叠加 | 与已落或待落补丁是否冲突 |
| 读失败 | 每个 open/opendir/git 失败分支走向哪里 |
| 词法绕过 | include、符号链接改指、包装宏能否绕开规则 |
| 真实正路径 | 是否对仓内真实输入跑过 |

## (7) 落库前补跑项

- 在你自己的 w- 树里 `git checkout --detach` 到最新 origin/main(或交付提交的基点),`git cherry-pick` 交付提交,列重叠冲突;不再用 `git archive` 解整仓到 /tmp(在 w- 树里,devsvc 拦 checkout 时仅限该树用 `DEVSVC_ALLOW_DANGEROUS=1` 前缀)。
- 跑 `tools/affected.cx --files ... --run` 选出的批次。
- 改过的每个 .cx 用已装产品实编一遍。
- 涉及 register 的跑冷环境 33 秒门。
- 变异证据须 CONF_HEX_MATCH=yes 且门在 7bcacc54 或之后;检查回显子进程 failed=N 行会使门拒绝;手选命名变异不是门的选择。
- "symbol not declared" 不算行为先红。
- 检查迁移到新 helper 可能打破 headers=tree 编译(签名池 8192):接受前跑该检查全部登记批次。

## (8) 裁决格式

回复先一句结论;每项标 通过 / 须改 / 阻塞;每段不超过 400 字;证据路径写 `~/` 不写真实家目录。
