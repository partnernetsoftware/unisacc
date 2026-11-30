# prerun 窗口 rc=124 根因(v0.1.15)

## 结论

W0160、W0162、W0169、W0219、W0227 的 rc=124 是外层 58 秒窗口截止。成因是并发进程数超过核数,加上装箱只按单批串行时间估算、没有争用模型,而且 long 窗口之间共享车道。

## 证据

- 截止来源:`tools/prerun-drive.cx:39` 定义 `PD_CHILD_SECONDS 58`,`tools/prerun-drive.cx:1770` 以 `PD_CHILD_SECONDS * 1000 + 500` 作 deadline。
- 超时行:`release/evidence/0.1.15/prerun-supervise.log` 第 407、418、427 行,wall_ms 为 58027、58024、58032。
- 并发度:`PD_DEFAULT_LANES 4` 与 `PD_DEFAULT_NORMAL_JOBS 8`,共 32 个批进程;`nproc` 为 16。日志有 37 条 PRERUN_LANES。
- 装箱模型:每波按首批串行时间累加,预算 `PD_TIMED_BUDGET_MS 22000`;`pd_can_share_window` 让 phase=long 的单批窗口跨车道并发。
- 余量:正常窗口已跑到 57008 ms(W0158,rc=0),另有 53533、51580 ms。
- 串行恢复:37 项全过;W0162.z01 的 pragma-spelling 串行 37.5 s,属近界批,W0162 的 sum_batch_ms=230033 显示争用。

## 修复

- 近界阈值表 `tests/prerun-pack-policy.tsv`:`near_bound_pct=60`,串行时间不低于 58 秒的 60% 的批进入独占的 near-bound-warm 窗口(该 phase 不跨车道共享)。
- 车道数上限:`pd_lane_cap` 在运行时读 `/proc/stat` 的核数,车道数乘 jobs 不超过核数;计划阶段(带策略表)与运行阶段(总是)都封顶,运行阶段打印 PRERUN_LANE_CAP。
- 检查:`tools/check-prerun-pack.cx`,变异 nopolicy、lowpct、nocap 各令一条断言变红。

## 对 0.1.15 计划的估算(904 批,jobs=8,lanes=4,当前 batch-times.tsv,非冻结时的时间表)

| 项 | 旧装箱 | 新装箱 |
|---|---|---|
| 车道数 | 4 | 2 |
| 近界独占窗口 | 0 | 39 |
| 车道估算墙钟 | 2616936 ms | 4682668 ms |

两者都远低于 10830 秒(10830000 ms)的工具截止。估算范围是仅批时间、无争用,争用实际墙钟 UNMEASURED。

## 未验证

- 当时的真实负载均值。
- W0160、W0169、W0219、W0227 的 outer_overhead=UNMEASURED,没有逐批时间。
- 估算用的是现行 batch-times.tsv,不是 0.1.15 冻结时的时间表。
