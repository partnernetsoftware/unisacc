# v0.1.15 预跑红停核对

依据为公开归档 release/evidence/0.1.15/prerun-supervise.log 的 PRERUN_STOP、对应 strict-W 及 strict-Z 叶、expected-fail.tsv 和 expected-unmeasured.tsv。重复停止合在同一窗口行，红项留在原始证据中。

| 窗口 | 红项及分类 | v0.1.16 变化 |
|---|---|---|
| W0000 | cx-l0-fmt 外层超时 rc124 两次；独立冷态另有输出顺序断言 FAIL，热态通过 | 预热减少冷启动；断言不稳定和超时耗尽子阶段仍未定因 |
| W0005 | netregen-small-lnx-x86_64，缺上一公开版本登记，UNKNOWN rc3 | 起链检查上一公开版本登记，当前已登记 0.1.15 |
| W0010 | netregen-small-win-arm64，旧基线 image FAIL rc2；重启后另有两次外层超时 | 正确基线补测 PASS，退出放行；预热只缓解冷态风险 |
| W0016 | netregen-nested-win-arm64，旧基线 image FAIL rc2 | 正确基线补测 PASS，退出放行 |
| W0022 | netregen-multi-win-arm64，旧基线 image FAIL rc2 | 正确基线补测 PASS，退出放行 |
| W0023 | netregen-module-lnx-x86_64，0.1.2 基线 FAIL rc2，0.1.13 对照及 0.1.14 补测 PASS | 上一公开版本登记前置 |
| W0114 | affected-oldproduct，缺 0.1.14 登记，FAIL rc3，4/0 | 登记前置；R2 补测 PASS |
| W0127 | random-expr，HOST_TOOL_MISSING，UNKNOWN rc3 | hosttcc 依赖已移除；0.1.15 Z161 显式输入补测 PASS |
| W0171 | old-product-material，缺 0.1.14 登记，FAIL rc1，22/1 | 登记前置；R2 Z163 PASS 23/0 |
| W0173 | cx0-e2、ri-capture 缺生产者；旧策略已到期，重签后仍需多红续跑 | 到期下限缓解；两个生产者和多红续跑仍待处理 |
| W0174 | ri-consumers、ri-standalone、ri-flow-e3-{empty,absent,missing,to-lower}、p3-library-members、p3-library-members-cxcodec 缺生产者 | 四项性能改动未补生产者 |
| W0175 | cx-process-group-osx 历史 FAIL；p3-library-api、p3-library-members-cxruntime、cx-model-decode、stream-e4-io-cc、stream-prune-io-cc、stream-e4-o1、stream-prune-library 缺生产者 | 历史 FAIL 与各延期项仍待处理 |
| W0176 | cx-l0-sys-net、cx-l0-sys-spawn、cx-l0-sys-sig、bad-package 历史 FAIL；unit-boundary 计数 7/2；illegal-action、run-comm 缺生产者；cx-core-run-diff 缺 kernels | Z162 显式输入补测最后一项 PASS，其余仍待处理 |
| W0177 | constexpr-sizeof、ext-net-httpd 历史 FAIL；realprog 计数 3/0；link-sourceless-tu、unipp2-reference 缺生产者 | 仍待处理 |

外层超时但未触发 PRERUN_STOP 的窗口单列：W0069、W0070、W0072、W0079、W0086、W0088、W0092、W0093、W0094、W0099、W0117、W0119、W0120、W0132、W0140、W0156 是单作业重试。W0160、W0162、W0169、W0219、W0227 的首次 8 作业窗口触发 58 秒外层上限，后由串行恢复叶补齐，耗尽子阶段未测。

装箱 74359ee49、27c873825 将近时限批次隔离并约束并发，预热 3af5508b4 缓解首窗冷启动，峰值负载 200c6d78b 提供诊断，拆分 0387ed95f 针对预跑工具自检。上述机制未在本轮同一负载下重放，五个并行超时均不标记为已解决。
