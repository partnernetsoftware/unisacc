# PRD 迁出的历史记录

以下为原文，结果与限制仅适用于原记录所列输入和环境。

## 账本:0.0.107 起链(2026-11-25)

- 链起 02:49:02 +0800(epoch 1795546142):REV=28b6a518fe9fac6b117f31adeb25e1c8ab51701f(车树 F,v0.0.107 已推 origin);guard=1984485 pid=1984486 pgid=1984486;deadline_s=5400 hard_s=6000;输出 ~/.cache/unisacc/chains/bg-b1/28b6a518fe9fac6b117f31adeb25e1c8ab51701f。
- 冻结:main 上 0.0.107-FREEZE 提交 6e4f8d9a9c(base=1fa88fbf46,deadline 07:30);车树 F 重写冻结行续期到 08:00(门 23 要求最后编号提交 e2f0539e2a 为冻结文件提交祖先)。
- 起链前红两处:门 20(导出已核 identity helper,sha 00aa0909a219)与门 23(上条);首次 bg-candidate start 被外层 58 秒限在严格 preflight 阶段中断(链未起),重起放后台限 300 秒;chain-ready 全量第二轮 READY yes failed=none。
- 首窗预期 rc=124 各一次,按 S1 在 2 分钟内续跑;第 30 分钟完成窗数小于 110 改保守档。

## 账本:0.1.0 起链(2026-11-25)

- 链起 08:59:43 +0800(epoch 1795568383):REV=a11d28fc0a61939ee71345d732a7dcf205b261f1(车树 F,v0.1.0 零改动封板车,SOURCES_SID=37ff46cd02171c8ad2d3ba04dd084c296f5290a992077f8935e8b853e67d3238);guard=570322 pid=570323 pgid=570323;deadline_s=9000 hard_s=9600;输出 ~/.cache/unisacc/chains/bg-b1/a11d28fc0a61939ee71345d732a7dcf205b261f1。
- 冻结与前置:main 上 0.1.0-FREEZE 提交 c26d9f47e8(base=eb57262f30,deadline 12:00 epoch 1795579200),车树 F=a11d28fc0a;ompgpt 三项封板硬断言(SOURCES_SID、CLOSURE、FREEZE_METADATA added=1 deleted=0)全 PASS;env -i 下 chain-ready --version 0.1.0 全 23 门 PASS(READY yes failed=none 133666)。
- 链止 09:26:30 +0800(epoch 1795569990,耗时 26.8m = 1607s):EXIT rc=0 why=exited;APE=b7cae17b1ae557a4907247e3168db56925504819f98d15f1b75a2da2de8fa97f(8991230 B,unisacc 0.1.0);fixedpoint 四同 objects=same(102) kernels=same(2) slices=same(6) product=same package=c4120564b66c2dbc540644c98fce10ee0665cc996197de5b4c72aebdb15f8a24,六目标 g2/g3 6/6 SAME(FIXEDPOINT_EVIDENCE PASS compare_attempt=245)。
- 预跑起 09:29:39 +0800(epoch 1795570179,旧 pid=817099 因 W0000=module-units-limits 冷 kit/材料连续两次 58041ms rc=124 于 09:32:30 PRERUN_STOP 退出);按 cc 放行将 W0000 改为 module-units-forward(module-units-limits 移入 W0244 normal 窗)并在同 frozen-root 与同布局 tree-6cve4rtr 手动预热 PASS(elapsed_ms=25332)后,于 09:37:31 +0800(epoch 1795570651,pid=872413)以 --resume 重起,W0000..W0021 全 PASS(rc=0);W0022(precommit-list-cap,设计性贴限批)两次 58037/58034ms rc=124 因未传 --keep-going 于 09:47:30 PRERUN_STOP,按 cc 放行保留原 443B strict-W0022.tsv、在 load1=1.43 同布局外层 timeout 75s 单跑产出 strict-W9922-precommit-list-cap.tsv(UNKNOWN ms=55587 transport=-1 assertions=UNMEASURED)与 done.W0022(fail-kept=1)后,于 09:52:02 +0800(epoch 1795571522,pid=964623)带 --keep-going --resume 从 W0023 续跑至 W0212;W0212(env-semantics)因 tests/env-semantics.tsv:22-29 八行 expires=0.0.110 被 0.1.0 版号跨过红停,写 done.W0212(fail-kept=1)于 10:44:04(epoch 1795574644,pid=1303501)从 W0213 续跑至 W0217;W0217(xunit-fnptr)因 tools/check-xunit-fnptr.cx:97 硬编码 tx_find("unisacc 0.0.",12) 红停(rc=2),经 cc 裁定写 done.W0217(fail-kept=1,保留 strict-W0217.tsv 原件)并并入四文件路径 B-t 补丁后,于 10:47:13 +0800(epoch 1795574833,pid=1335474)从 W0218 续跑余 27 窗并于 10:57:40 达 245/245 DONE(PRERUN_RUN status=DONE ran=27 skipped=218);S2 补跑 tsv-lint-root:旧件 strict-W9923-tsv-lint-root.tsv(UNKNOWN ms=55557 load1=1.68,因外层 75s 超时截断于次轮重试无 SUMMARY 行,误清后从 cat 日志还原 restored-from-report,sha256=58683c81163a8a7c18eddb314b23f34b7b8cf67e533adc05e87b6a5811c4e1ab)由同布局热态单跑 strict-W9923b-tsv-lint-root.tsv(PASS ms=11733 load1=1.83 assertions=2,sha256=d99db704c32f0dca8b5f2bf6c78763cc06f47a622b9885f58f4aae407467b0a9)折叠为 SUPERSEDED;输出 ~/.cache/unisacc/prerun/v0.1.0-a11d28fc0a。

## cx 使用规范的核对记录

- 速查函数名共 119 个,逐个执行 `cat build/layer-api/*.tsv | grep -c "^NAME<TAB>"`:ok=119、bad=0。
- 同一批名字在 `build/std-surface.tsv` 第 2 列精确匹配:117 个有行;`sy_sock_poll` 无行(已在 4.8 注明);`tx_fmt` 无行,故未列入速查。
- 「页」列用 `grep -l "^| NAME |" docs/cx/api/*.md` 抽查 17 个名字,归属与表一致;`sy_sock_poll` 无页。
- UNVERIFIED 汇总:osx/win 行为;`dock` 带参数写法;`check-cx-layers` 当前结果;`affected --run`;网络收发与 accept 超时;改面三条命令;gcc_cx、clang_cx 宿主。

## 0.0.48 和 0.0.49 的时限与耗时

0.0.48 实测：

| 项 | 实测 | 上限 |
|---|---|---|
| Linux whole-o | 36–41 s | 60 s |
| Win whole-o | 70–83 s | 120 s（`/usr/bin/timeout --signal=KILL 120`；`tools/bound` 只接受 1..60） |
| Mac A+B | 97–100 s（A 51–57 s） | 贴 60 s 线 |
| 候选构造总计 | 约 2 小时 | 0.0.49 目标压缩 |

0.0.49 实测（`build/phase-times.tsv`，提交 `022caf53b1`；120 秒例外已撤销，单子进程 ≤60s、分相子相 ≤45s）：

| 项 | 实测 | 出处 |
|---|---|---|
| 131 作业波 | 276.89 s | 022caf53b1 |
| 42 网全键验证 | 7.18 s | 022caf53b1 |
| Linux gen1 whole-o | lnx/x86_64 61.338 s（内 slice 45.408 s）、lnx/arm64 61.079 s | phase-times 第 51、53 行 |
| Mac/Win 分相 | Mac Intel B 相构造 43.138 s（贴 45 s）；Win 三相（如 g3 win/x86_64 front2 6.510 s） | 发布说明「已知限制」；phase-times 第 147 行 |
| S9 提交档 | 255.13 s + 61.94 s（两 step），聚合 31.01 s | 022caf53b1 |
| 两代不动点并行端到端 | UNMEASURED | phase-times 第 11、12 行 |
| 冻结 -> 公开 | 十余小时（计算之和约 31 分钟） | 发布说明；计划 §0 |

## A8 速度实测(Linux x86_64,已装产品,单次墙钟,毫秒)

小程序(`out/cxarch/`):h0.c 空 main;h0.cx 同内容;h1.cx 一个 `use text.text`;h5.cx 五个 use(sys.io sys.fs sys.env text.text mem.heap);h5b.cx 与 h5 同 use、main 不同。

| 用例 | unisacc 冷(`UNISACC_RUN_CACHE=0`,三次) | unisacc 热(运行缓存命中) | gcc_cx `-o` 冷 / 热 | clang_cx `-o` 冷 / 热 |
|---|---|---|---|---|
| h0.c | 110 / 109 / 114 | 8 | 不适用 | 不适用 |
| h0.cx | 364 / 371 / 359 | 7 至 9 | 70 / 31 至 32 | 148 / 65 至 68 |
| h1.cx(2 单元) | 886 / 868 / 881 | 13 至 15 | 136 / 41 至 46 | 209 / 67 至 71 |
| h5.cx(6 单元) | 3681 / 3617 / 3731 | 29 至 32 | 编译失败 rc=1(sys.fs) | 编译失败 rc=1 |
| h5b.cx(新根,同模块) | 3570(首次,缓存开) | 30 | 未测 | 未测 |

其它:`sh unisacc.com --version` 8 至 9 ms(启动下限);`-cx-plan h5.cx` 17 至 23 ms;`-cx-plan tools/check-cx-layers.cx`(11 个 use)93 至 97 ms;宿主 `-run` h0 gcc 34 ms、clang 67 ms,h1 gcc 38 ms、clang 75 ms;编出的宿主二进制运行 2 ms。工具级:`cx/check_memory.cx` 产品冷 2953 ms、热 131 ms,gcc_cx -run 132 ms,clang_cx -run 208 ms;`cx/check_owned.cx` 产品 1335 ms(首次),gcc 140 ms,clang 218 ms;`tools/cx0-extract.cx -- --check` 冷 1824 ms、热 38 ms。

h5.cx 冷跑分相位(`UNISACC_RR_TIME=1`,单次,纳秒折毫秒):

| 相位 | 次数 | 合计 ms | 占相位和 3354 ms |
|---|---|---|---|
| e2 inference | 6 | 1120.4 | 33.4% |
| e3 inference(合并后整程序一次) | 1 | 1002.9 | 29.9% |
| lower inference | 1 | 276.8 | 8.3% |
| prune inference | 1 | 271.6 | 8.1% |
| e1 inference | 6 | 173.3 | 5.2% |
| units inference | 1 | 163.2 | 4.9% |
| elf inference | 1 | 148.1 | 4.4% |
| 模型 inflate(e2 6 次 77.4、e1 6 次 68.4、其余 48.6) | 17 | 194.4 | 5.8% |
| construction | 1 | 3.7 | 0.1% |

h0.cx 冷跑同法:e2 112.8、e3 99.3、e1 26.6、lower 12.9、prune 10.8、elf 7.7,inflate 合计约 71;对照 h0.c 全程 110 ms,可知空 `.cx` 的约 250 ms 增量基本是前导 `cx-flat.h` 过 e2/e3 的成本。h5 产出 110,974 B,h0.cx 产出 8,192 B。

读数结论:

- (1) CX0 规划本身不是瓶颈(17 ms 对 3600 ms);按 CX0BND1 身份缓存「规划结果」收益上限约 0.5%,不值得单做。值得做的是用同一身份缓存规划之后的每单元产物。
- (2) 最大两项是每单元 e2(33%)与整程序 e3(30%)。前者可按「单元源字节加强制头字节加 e2 模型 sha 加目标」做内容寻址缓存(正是 CX0BND1 单元记录的身份),对 L0 模块这类稳定单元命中率高;后者要等链接单元(CX-W-1)才能分单元缓存。
- (3) 同进程重复 inflate 同一模型 145.8 ms(e2 加 e1)是纯浪费,属机制修复。
- (4) 现有运行缓存只对「同一根源重复跑」有效(热 30 ms);工具开发的常态是改根文件,模块不变,正好落在无复用区。
- (5) 宿主冷编译(含链接)比产品冷跑快约 2.5 至 6.5 倍(h0:364 对 70 / 148;h1:880 对 136 / 209),但 L0 一用到 sys 层就不能编;三宿主体验差距的主因是这条,而不是 PCH。
- 未测:CX0 fork 工作进程的单独开销(`tools/cx0.cx plan` 对 `-cx-plan` 的差);`cx-flat.h` 裁剪后的 e2/e3 时间;多单元并行;Windows、macOS、arm64 全部数字;P4 包内 cx-flat.h 现值。

## 10.x examples/ 梳理(2026-11-14,只读梳理,未改 examples/;已装 0.0.62)

范围:`git ls-files examples` 共 64 个文件(apps 18、cx-lab 11、win 19、run-speed 6、https 1、根下 9)。引用计数口径:`git grep -l -F 路径 -- tests tools build docs 'prd*.md' ARCHITECTURE.md`(按完整路径计;括号内 base 为仅按文件名的粗计,含同名误中,不作证据)。`examples/apps/csih` 在本仓不存在,csih 车道无关。取证命令:`for f in examples/*.c examples/cx-lab/*.cx; do timeout 20 sh ./unisacc.com $f </dev/null; done`。

### (1)(2) 清单与实跑

| 范围(文件数) | 是什么 | 引用计数(路径) | 引用点 | 实跑 0.0.62 |
|---|---|---|---|---|
| 根 do/fact/fib/hello/host/indirect6/ptr/struct/switch .c(9) | C99 最小例:do-while、递归、指针、结构体、switch、间接调用、host 判别 | 各 1;hello 2 | `tools/check-cx-entry.cx`(全部 9 个);hello 另被 `docs/toolchain.md` | 全部 rc=0:do 输出 3、fact 120、fib 55、hello "from hello.c"、host "host: linux"、indirect6 15/16、ptr 7、struct 9、switch 6 |
| cx-lab/cxlab.cx(1) | cx 模块 `#pragma unisa module cxlab`,TSV 装载与命令中位数的共享帮手 | 3 | `tests/cxraw.tsv`、`tests/cxlibc.tsv` 及一处 | 单独跑 rc=1 "not covered: no main"(模块无 main,预期;只能经 `use cxlab` 被引) |
| cx-lab/lex_table.cx(1) | 表驱动词法器(charclass.tsv + transition.tsv -> tokens.tsv) | 3 | 同上两棘轮表等 | rc=0 "lex_table: ok tokens=88 classes=9 rules=29" |
| cx-lab/time_run.cx(1) | 对 `./unisacc.com -run` 若干命令计中位耗时,写 times.tsv 到 $CXLAB_OUT(默认 $TMPDIR/cx-lab-out) | 2 | cxraw/cxlibc 表 | rc=0 "time_run: wrote <dir>/times.tsv"(已整改:不再改写仓内文件) |
| cx-lab/runtimeiocheck.cx(1) | 运行库 IO 字节对照检查 | 4 | cxraw/cxlibc/批次相关 | rc=1 "runtimeiocheck: FAIL":`tests/runtimeiobytes.c` 不存在(cc1 fatal),native 构建失败。确定性缺陷:依赖的测试文件已缺 |
| cx-lab 其余数据(8):charclass.tsv、transition.tsv、sample.c、out/{.gitignore,runtimeio.tsv,times.tsv,tokens.tsv} | 词法表、样本、产物 | 多数 0 | sample.c 与 times.tsv 仅文件名误中 | 不适用(数据与产物;out/*.tsv 是已跟踪的生成物,与 out/ 只放产物的规则相容但不应入库) |
| apps(18):README + 17 个 .c(args bf calc colorpack ctour dijkstra exeinfo life mandel memmap procview queens sieve winlayout winlist wordfreq xgui) | 较大的 C99/POSIX 程序;procview/memmap/exeinfo 用 /proc 或 libproc;winlayout/winlist/xgui 用 macOS CoreGraphics FFI 或 X11 | 全 .c 为 0(xgui 另有 1 处文件名误中);README 2 | README 被 `docs/readme-detail.md`、`docs/sweep/md-*/lanes-and-rest.tsv` 引 | 未跑(任务限根下;apps 需平台或较大) |
| run-speed(6):empty headers headers_once include_only printf_hi .c + times.tsv | 启动耗时基准的空程序与头文件程序 | 路径 0 | 仅被 `cx-lab/time_run.cx` 内部硬编码路径(empty、printf_hi)使用;headers/headers_once/include_only 无任何使用 | 未跑 |
| https/post.c(1) | 经系统 libcurl 的 HTTPS POST(`-lcurl`,0.0.28 N1) | 1 | 一处文档/表 | 需网络,只列不跑 |
| win(19):README、顶层 10 个 .c(clockfmt envdir fileio mailbox outparam posix procsnap structs tick vmem)、gui 4(capture dll input window)、refused 4(argceil createfile7 shm wideargs) | Windows 11 上的实测与修复记录(README 自述"不是示例");refused/ 是被拒绝合同的最小复现 | 全 .c 为 0;README 2 | README 与 apps/README 被同批文档引 | 需 Windows,只列不跑 |

实跑汇总:根下 9 个 C 与 3 个可独立运行的 .cx 中,12 个里 11 个能编能跑(cxlab.cx 为模块,runtimeiocheck.cx 失败)。注意 shell 管道 `| head` 会给出 rc=141(SIGPIPE),上表 rc 已用重定向重测。

被引用计数为 0 的文件(路径口径):apps 全部 17 个 .c;run-speed 的 headers、headers_once、include_only、printf_hi(empty 与 printf_hi 被 time_run 的字符串内路径用,git grep -F 路径可能因相对写法漏计,按"弱引用"处理);win 全部 .c(18 个,含 gui 与 refused)与 README 之外的;cx-lab 的 charclass.tsv、transition.tsv、sample.c、out/*.tsv(数据,被 cx 程序按路径字符串使用,不是死文件)。

### (3) 规则核对(cx 系列 4 个 .cx 对照 prd_cx_spec.md 与 CLAUDE.md)

- 无手写 `#include`、无平台 `#if`;cxlab/lex_table/time_run 用 `#pragma unisa module/use cxlab`,合规。
- 直接 libc:cxlab.cx 用 `strchr`、`free`、`snprintf`;lex_table.cx 用 `printf/exit/strcmp/isalpha/fprintf` 等(约 50 处,`tests/cxlibc.tsv` 已把计数登记为棘轮,cxlib 53、cxraw 37);time_run.cx 用 `fopen/fprintf/printf`(18 处,同表)。依现行规则,examples 属 `tools/tests` 外的教学材料,既不是产品代码也不是工具,按产品入口教学的标准应改为 `sy_*/mm_*/tx_*`;现状由棘轮冻结计数而非清零。
- C99 示例本就是 C,不算违规。

### (4) 与 spec/docs 的重复与过期

- spec `prd_cx_spec.md` 与 `docs/cx/` 已有用 `use` 的小例子和替代 python/bun/node 对照;cx-lab 的"表驱动词法器"与"中位数计时"在 spec 里无同价物,有教学价值,保留。
- `docs/cx/api/ext.net.md` 列了 `sy_tcp_listen_at` 等 ext.net 接口,但 examples 里没有任何 cx 的 ext.net 示例;现有唯一联网示例是 https/post.c(C 加 libcurl),与 cx 方向不一致。
- win/README 自称"实测记录不是示例",且 18 个 .c 零引用:是记录而非教学,应归档候选。
- cx-lab/runtimeiocheck.cx 已因依赖文件缺失而失效,且 4 处引用(棘轮表)会让简单搬走触发棘轮;需先改表。

### (5) 建议动作表

| 对象 | 动作 | 理由 | 风险 |
|---|---|---|---|
| 根 9 个 C99 示例 | 保留;新增 1 个冒烟批次:对每个文件 `sh ./unisacc.com FILE` 比对期望输出(do 3、fact 120、fib 55、hello、host 为 host: linux 仅本机、indirect6 15/16、ptr 7、struct 9、switch 6),用 `tools/register.cx` 登记 | 全部实跑通过,现仅被 check-cx-entry 间接引用,没有断言输出 | host.c 输出随平台变,断言只在 linux 期望 linux |
| cx-lab/runtimeiocheck.cx | 修复(恢复 tests/runtimeiobytes.c 的来源,或改为内联字节)优先于归档;若确认该合同已迁到别处,再归档并同步棘轮表 | rc=1 是确定性缺陷,不得以"负载"定性;先读 runtimeiocheck.cx 报 FAIL 的源码行与上游文件的 git log | 删/移会破 cxraw/cxlibc 行数登记,须同步 |
| cx-lab 其余 3 个 .cx | 保留;新增 `examples/cx-lab/README.md`(入口文档:3 个脚本、如何 `use cxlab`、运行命令与期望输出);lex_table/time_run 的 libc 调用逐步改 `sy_*/tx_*` | 无入口文档,是教学缺口;time_run 会弄脏已跟踪的 out/times.tsv | 改 libc 调用要同步 cxlibc.tsv 计数(只降不升) |
| cx-lab 三个已跟踪产物 tsv | 已 git mv 到 archive/examples-cx-lab-out/ 并登记 ARCHIVE.tsv;示例写出位置改为 $CXLAB_OUT | 产物不应入库;跑一次就变更 | 已无活引用 |
| run-speed headers/headers_once/include_only | 先确认有无外部使用,无则列归档候选(`git mv` 到 `archive/examples-run-speed/` 并在 `archive/ARCHIVE.tsv` 加原路径行,原路径不得再被 tools tests src cx prd.md 引用) | 零引用 | 时间基准是历史量,归档后 time_run 仍用 empty 与 printf_hi,保留这两个 |
| apps 17 个 .c | 保留不归档;挑 3 至 4 个无平台依赖者(calc、queens、sieve、bf、wordfreq、dijkstra、life)登记冒烟批次 | 纯 C99/POSIX,零引用但有教学价值;procview/memmap/exeinfo 依赖 /proc 或 libproc,winlayout/winlist/xgui 依赖 macOS 或 X11 FFI,留作平台批次不入冒烟 | 未逐个实跑,先跑再登记,输出须稳定(mandel、life 视输出而定) |
| win 19 个文件 | 先不动;若归档,README 的两处文档引用(readme-detail、sweep 表)要先改,gui 与 refused 的拒绝合同要先确认已有等价批次 | 零引用的 18 个 .c 是实测记录,价值在历史证据 | 误归档会丢 Windows 回归线索;refused/ 可能是未被其它批次覆盖的拒绝合同 |
| https/post.c | 保留,标需网络;不进冒烟 | 唯一 libcurl 示例 | 无 |

### examples 作为产品入口教学材料缺什么

- 缺 cx 模块 `use` 示例的最小入口(cx-lab 有 cxlab,但无 README、也无 `sy_*` 写法);
- 缺 ext.net 示例:可用 0.0.62 新封网接口 udp/unix/tcp 的截止时间版写一个回环示例,须自带期限且只绑回环;
- 缺 `sy_*/mm_*/tx_*` 写法的 hello 级示例(现有 cx 示例均仍用 printf);
- 缺"从 C99 到 cx 的对照"小例(同一个 fib 或 wordfreq 的 .c 与 .cx 并列);
- 缺把示例和 spec 例子交叉引用的索引(examples/README 不存在)。

### 梳理发现与整改状态:cx-lab 示例写仓内 out/(已整改)

原状:cx-lab 的 out/ 目录里有三个已跟踪产物 tsv,示例运行会改写它们。整改:(1) 三个 tsv 已 git mv 到 `archive/examples-cx-lab-out/` 并追加 `archive/ARCHIVE.tsv`,无活引用;(2) time_run、lex_table、runtimeiocheck 的写出位置改为 `$CXLAB_OUT`(默认 `${TMPDIR:-/tmp}/cx-lab-out`,由 cxlab 模块的 cxlab_outdir 创建);(3) 根下 9 个 C99 示例登记冒烟批次 examples-smoke(19 条断言);(4) 新增 examples/cx-lab/README.md。runtimeiocheck 的依赖 tests/runtimeiobytes.c 已随 tests/ 归档到 `archive/testing-c43-legacy/tests/`,且它包含的 run.c 现依赖 .cx 实现的 cxcodec 符号,plain cc 链不过;现改为具名拒绝(rc 2,不是 PASS 也不是 FAIL),二进制 IO 性质在此示例中未被检查(UNVERIFIED)。

### 未验证与限制

apps、win、run-speed、https 未实跑;引用计数仅按上述口径,tests/ 里以 glob 形式引用 `examples/*.c` 的不会被 -F 计入;建议动作均未执行。
