# 底线技术知识储备

用途:收录团队查阅用的底层技术知识条目(机制、数字、坑、参考),每条标注来源质量与对 unisacc 的关联。只记已读到的事实,未核项明写。

## 条目表

| 编号 | 主题 | 来源 | 学习日期 | 要点 | 与 unisacc/cx/L0/nn 的关联 |
|---|---|---|---|---|---|
| TBK-001 | eBPF LSM 内跑 INT8 递归小模型(llm.asm Phase 5) | https://x.com/superalesha/status/2126747754898579601 (作者 Alexey Fateev, 帖 2026-11-28);主源 https://github.com/alesha-pro/llm.asm | 2026-11-29 | 见下节 | 见下节 |

## TBK-001 详情

来源质量:帖子经 fxtwitter 镜像读到正文摘要(经 WebFetch 小模型转述,非逐字),视频未看;仓库 README 经 WebFetch 转述读到,源码与 SPEC_CONTRACT.md 未读。

事实(均为作者自述):

- 模型 INT8 定点递归 `64 -> 64 -> 4`,权重 21280 B,输入为 FNV-1a 3-gram 嵌入,零浮点、零尾调用、无用户态往返。
- 隐状态 h[32] 存于 BPF_MAP_TYPE_TASK_STORAGE,跨 fork/execve 继承;四个 LSM 钩子,Linux 6.12.118。
- 验证器通过:四钩子指令数 74、5775、6035、21457(上限 1M)。
- 钩子延迟中位 5.65 us,p99 12.25 us;3840 条未见工作流上严格门召回 75%(无状态基线 50%),1000 条正常流程 0 误拒。
- 在线热换权重(gen 1 -> gen 2),重训数据经 BPF_RINGBUF 回流。
- SPEC_CONTRACT.md 冻结二进制格式与逐位一致数学(自称 500/500 零 LSB 对拍)。
- 仓库同系列:x86-64 NASM、零 libc;Phase 1 推理 14712 B 静态 ELF;Phase 4 零 libc C 的 AMD SVM 超监视器。MIT 许可。

对 unisacc 的可用点:

| 点 | 说明 | 可能涉及 |
|---|---|---|
| 冻结规格加逐位对拍 | 与 nn 以网换逻辑、gold 构造权重同向;可借 SPEC_CONTRACT 式的格式冻结 | nn 相关生成器与 tests |
| 零浮点 INT8 加 FNV 嵌入 | 小模型可进验证器受限环境,验证 nn 网的整数化可行性 | nn 目录(未改) |
| 极小静态 ELF(14 KB 级) | 对照 ELF 发射器与 APE 体积 | ELF/Mach-O/PE 发射器、APE 打包 |
| 无 libc 直接系统调用 | 与 L0 sy_* 路线一致,不构成矛盾 | L0 运行库 |
| eBPF 目标 | 当前六目标不含 BPF;若要做,需新增编码器与验证器友好的降级(有界循环、无浮点) | 编码器层(未改) |

矛盾点:作者以汇编手写为主;unisacc 走 cx 到各目标编码器,不手写汇编,仅可借其格式与对拍方法。

未能核实:帖内性能与召回数字无第二来源;视频演示未看;仓库源码、验证器指令数的复现均未做。
