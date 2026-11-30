# prerun 窗口 rc=124 根因(v0.1.15)

## 结论

W0160、W0162、W0169、W0219、W0227 的 rc=124 是外层 58 秒窗口截止。确证部分:装箱只按单批串行时间估算,没有争用模型;近界批(串行 37.5 秒)所在的 long 窗口跨车道共享。未证实部分:超时当时的机器争用来源(见未验证)。

## 更正(2026-12-01)

初稿把成因写成 4 车道乘 8 个 jobs 共 32 个进程压在 16 核上。该说法错误:`pd_can_share_window` 只让 jobs=1 的窗口(long、heavy)共享车道,jobs=8 的 normal 窗口一次只跑一个。故 W0160、W0162、W0169、W0219、W0227 这些 normal 窗口运行时最多 8 个批进程,不是 32 个。核数封顶因此对 normal 窗口无作用,现封顶只作用于 jobs=1 的共享窗口(车道数不超过核数)。

## 证据

- 截止来源:`tools/prerun-drive.cx` 的 `PD_CHILD_SECONDS 58` 与以 `PD_CHILD_SECONDS * 1000 + 500` 作 deadline 的等待循环。
- 超时行:`release/evidence/0.1.15/prerun-supervise.log` 第 407、418、427 行,wall_ms 为 58027、58024、58032。
- 装箱模型:每波按首批串行时间累加,预算 `PD_TIMED_BUDGET_MS 22000`。
- 余量:正常窗口已跑到 57008 ms(W0158,rc=0),另有 53533、51580 ms;W0158 sum_batch_ms=287439 对 wall 57008 ms,约 5 倍并行度。
- 串行恢复:37 项全过;W0162.z01 的 pragma-spelling 串行 37.5 s,属近界批。
- 车道共享:`pd_can_share_window` 让 phase=long 的单批窗口跨车道并发(日志 PRERUN_LANES windows=4)。

## 修复

- 近界阈值表 `tests/prerun-pack-policy.tsv`:`near_bound_pct=60`,串行时间不低于 58 秒的 60% 的批进入独占的 near-bound-warm 窗口(该 phase 不跨车道共享)。
- 车道数上限:`pd_lane_cap` 读核数(测试可用环境变量 UNISACC_PRERUN_NCPU 覆盖),车道数乘 1 不超过核数;计划阶段(带策略表)与运行阶段(总是)封顶,运行阶段封顶时打印 PRERUN_LANE_CAP。
- 检查:`tools/check-prerun-pack.cx`,变异 nopolicy、lowpct、nocap 各令一条断言变红。

## 对 0.1.15 计划的估算(904 批,jobs=8,lanes=4,当前 batch-times.tsv,非冻结时的时间表)

| 项 | 旧装箱 | 新装箱 |
|---|---|---|
| 近界独占窗口 | 0 | 39 |
| 车道估算墙钟 | 2616936 ms | 3756157 ms |

新装箱数字取自车道数仍为 4 的最终版本(较初稿的 4682668 ms 下降,因初稿误把车道封到 2)。两者都远低于 10830000 ms 的工具截止。估算范围是仅批时间、无争用。

## 未验证

- 超时当时的真实负载均值与外部争用(同机其它窗口的构建)。
- W0160、W0169、W0219、W0227 的 outer_overhead=UNMEASURED,没有逐批时间。
- 估算用现行 batch-times.tsv,不是 0.1.15 冻结时的时间表。
