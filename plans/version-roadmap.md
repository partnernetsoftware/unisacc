# unisacc 版本边界路线(fable 裁定,2026-11-27,cc 采纳)

关键判断:M1 与迁移批 1 是两类不同的大改,必须是两个版本;tape 速度门通过之前,任何 VM 字节码单元不得进入默认路径。

依据:m53 属“迁移 VM 字节码”(tape carrier);批 1 的 6 个单元属“迁移表”(验收=golden 全枚举、逐字段 cmp)。旧 tape 证据:对原生 94x 与 114x,15x 门未过,102 档未完成(`prd_mempalace.md:410`)。M1 的 G1..G7 全 `UNCOVERED`,尚无编译产物。

| 版本 | 主题 | 定义能力 | 退出判据(真实候选上) | 不在范围 | 规模(估计) |
| --- | --- | --- | --- | --- | --- |
| v0.1.6 | tape 载体公开分发 | 公开资产包含旁置 `tapemode.so`,用户可选择启用影子对拍 | 9 件公开资产;六目标 CI 成功;`facts-gen --check` 无 DIFF | 任何权威翻转 | 今天 |
| v0.1.7 | M1 权威嵌入(未发布,内容移入新 v0.1.8) | 同旧 v0.1.7 | 作废:尺寸判据漏算 loader 固定成本,按铁律“放宽即换版本号”不发布;测量入口 `check-v017-exit 9e2ac4df6` 对 `c9275e775` | 同旧 | 不发布 |
| v0.1.8 | M1 权威嵌入(仅 lnx/x86_64) | 不依赖旁置文件,stream 的 `cxsa_valid` 由嵌入 tape 权威执行 | 三条尺寸判据:原生单元移出 `>= 3,770`B;native `.text` 净增 `<= 26,000`B;PT_LOAD R E 净增 `<= 25,000`B(只可收紧,不要求净减);其余判据同旧 v0.1.7(`cxsa_valid` 0/`cxsa_valid_s1` 已定义、其余五切片 0B 差、stream `<=2x`、G1..G6 先红后绿、G7 `UNCOVERED`);发布说明须写二进制增大(`+25,267`B `.text`、`+24,527`B PT_LOAD R E)、回本未证、v0.1.7 因判据错误未发布、仅 lnx/x86_64 | 批 1;其他五目标;默认路径 | 3-5 天;注:尺寸变化不归因 tape,driveargs -13,641B 归因未证,tapegate loader 可能自带 stdio 副本 |
| v0.1.9 | 纯静态 libc 副本去除类 | 20 个上层产品单元去掉各自静态 libc 副本,printf 家族走 L0 `sy_*`/`mm_*`/`tx_*` | PT_LOAD R E 净减 `>=40,000`B;LOCAL 20 单元(按链回执的每单元 `-O` 级别,m0.o `-O2`)实测 PT_LOAD R E `0x187d1b`=`1,604,891`B,净减 `-444,835`B(`-21.70%`);entry.elf `78d933cc...`,APE `9,308,637`B/`67e52510...`;ccapi 独立重放 MATCH;recipe `tools/build-objs-from-tree.cx` main `3dfe1e7fd`,exit `check-v019-exit` main `7f399bbad`;旧 `-441,128`B/`0x188b96`/APE `1619e9a4` 已作废(m0 在 `-O1`);`check-stdio-copies` 锁 `_u_vfmt` 等为零;本版不含 tape 迁移与大小归因 | tape 迁移;VM 单元;六目标 | 5-7 天 |
| v0.1.10 | tape 运行时范围 + 速度门(收窄) | tape 运行时(bridge、call_out、touched-span clear、guest-slim、A2、pack;w/agyneon3 13 提交加 self-audit 修复)与全部 102 单元在 tape 下运行 | 102 档 cmp EQUAL;16 档 `<=15x` 按身份指定单一 fixture;判据运行 GREEN LOCAL:`w/agyneon3-v0110-main c6890eb23`,tier 16 `14.113x`(FixA),c2/c3 `106/106`,身份元组(已装 0.1.6 根、FixA、harness `307a43835`);64/102 档 VM 单元按预设 fallback 判 stay-native(`14.58%<25%`);原生基线按候选身份冻结 | 迁移任何新单元;64/102 档 15x | 7-10 天,最不确定 |
| v0.1.11 | 下一静态重复类 | 把重复静态实现收成一份: SHA-256 收为单个 L0 副本(`sy_sha256_bytes`,约 `55KB`),`cx_read`/`cx_write` 的 heap 与 `FILE*`(约 `45KB`),deps/driveplan,heap 批;RT_EXTERN 函数共享作为判后 side item(活代码仅 `63.7KB`) | 进入时按边界规则写判据并登记红检查;只可收紧;不承接 64/102 档 15x | 无独立类时不成版 | 未估计 |
| v0.1.12 | 薄宿主调用表 + 表批 A(lnx/x86_64,默认路径) | TapeUnitSpec 行(~32B)+16-24B stub + 按签名 shape 复用宿主桩,把每单元宿主开销从 5.8-9KB 压到 200-600B;批 A m53(已完成)、driveargs、modelnumber、m25 | 批 A 每单元 calls_per_run `<=200`;shape 扫描 `<=16` 且 top 8 覆盖 `>=80%`;第三单元边际宿主成本 `<=600B`;golden 全枚举/字节对拍;启动预算 `<=2,000us`(含 0.91ms boot),热单元各 `<=1%` fixture 墙钟、合计 `<=10%`;尺寸只记录 | 批 B;六目标 | 未估计 |
| v0.1.13 | pragma 改写第二期 + 发布链加固(批 B 与拆分 2 顺延,见文末版本槽) | 全仓 use/module 指令一遍改写工具与 54+ 个生成器、编译器旧拼写警告、--help 由单表生成并双向检查、G26 编译计划预检(分片)、冻结门 F1 四项派生检查、prerun-run、N2 解析词汇 69 | 进入时按 v0.1.12 测量重设;同一 admission 三元组;尺寸只记录 | 批 3、批 4 | 未估计 |
| v0.1.14 | 冷 VM 单元 + 剩余拆分 | 冷 VM 与剩余先拆后迁 | **新判据**(不追溯):tape wall-clock share 取代 tier 64/102 15x;stay-native 行必须有 re-entry 条件与复测日期,不得永久留 native | 有状态 guest | 未估计 |
| v0.1.15 | 有状态 guest | tapelink 两回调原型、m16、m9、cxmod | 进入时写判据;admission 三元组不变 | 六目标 | 未估计 |
| v0.1.16 | 六目标 + 出口门 | 全部默认路径迁移完成(最早) | 每目标 `cxsa_valid` 0、移出字节相等、fork 根回 1;`check-v01x-exit` 全绿 | v0.2.x | 7-14 天 |
| v0.2.0 | nn 体积与步率(暂定先做) | 权重与 tape 步率改进 | 权重 `-15%`;tape 倍率 `15x -> 10x`;逐项评估相等;保留阈值 `max(3%, 2x 噪声)` | asm 热类;六目标 | 7-14 天 |
| v0.2.1 | asm 热类 1(lnx/x86_64) | 前 5 个最热 stay-native 函数的 asm 重写 | 基准指令中位 `-10%`;`.text` 不增;其他目标保持参考实现;保留阈值按噪声带 | arm64;第二批热点 | 7-14 天 |
| v0.2.2 | arm64 asm + 第二批热点 | 第二架构与第二批 asm | 每架构 `-8%`,其他地方零回退 | 六目标统一 | 7-14 天 |

仪式:五个版本都会改公开二进制;每个版本一次完整预跑加六目标 CI,且只有在私有候选上退出判据已全绿后才冻结。72 小时的 M1 目标是私有 APE 证明,不是 v0.1.7、也不是新 v0.1.8 的切版。

cc 执行的边界规则:

(1) 准入:一版一类,按 `exec/facts/nn-migration-baseline/slice-units.tsv` 的目的地列(表 / VM / 先拆后迁 / 留原生)加目标集判定。跨类、跨目标或不服务本版退出判据的产品改动进下一版;工具与检查进 main,不占版本。

(2) 切点:只有当退出判据的每个数字都在同一候选身份上实测为绿才冻结;不做按日期降级的发布(0.1.5 以 `NOT_QUALIFIED` 发布,不重复)。到估计两倍仍不绿:缩范围并重写判据,绝不带缺口发布。

(3) 判据先行:开版时把退出判据写成可执行检查并登记为批次,先红。没有红检查就没有版本。判据中途只能收紧;放宽即换新版本号。

最不确定:先 v0.1.11 还是 v0.2.0(若 15x 门两周内破不了就对调;便宜的证伪:在 v0.1.8 候选日重测 16/64 档逐步倍率,高于 40x 即对调);批 1 是否真的绕开 tape(证伪:先只迁 m25 测热启动差);“6 单元 48,602B”与生成器把 route.o 放批 2 需在开 v0.1.9 前对齐。

## 未排槽:六单元表迁移批 1(cc 在 agyneon2 对账后,2026-11-27)

六单元表批当前**没有版本槽**:产品级尚未开始,只有 LOCAL 原型。单元集合仍为全部 6 个 `FINITE`、`dest==1` 表迁移单元,合计 `48,602`B:`route.o` 12,979、`m25.o` 9,405、`m20.o` 8,435、`modelnumber.o` 7,106、`driveargs.o` 6,701、`m54.o` 3,976;默认路径优先 route、m25、modelnumber、driveargs,合计 `36,191`B。依据:版本边界是改动类别(`exec/facts/nn-migration-baseline/slice-units.tsv` 的目的地列),不是 `tools/slice-migration-gen.cx:110` 的规模启发式。

LOCAL 原型证据(均不支持“按大小迁移”):
- m25 经 tape:宿主开销 `+3,315`B,总量 `+9,370`B,尺寸被证伪;
- driveroute 经 tape:`+8,456`B;
- driveargs 经 tape:`-13,641`B,但归因是 libc 去除,不是 tape;
- pure-core 估计 `6,830`B 乘 `15.68` 校准,未验证。

排槽规则:由 cc 在 v0.1.10 之后放置,并先写一个可证伪的第一步(先测活逻辑字节与宿主开销,再决定是否成版);未排槽前不得因“表批 1”引用旧版号。

## v0.1.x 收尾与 v0.2.x 循环(fable 采纳,2026-11-27,所有者方向:v0.2.x = 持续自优化,asm 切片做到极限加 nn 迭代)

- **v0.1.x 出口门**(一个检查 `check-v01x-exit`,开版即红):`exec/facts/nn-migration-baseline/slice-units.tsv` 每个单元要么“留原生”要么“已迁且权威”;六目标各自 `cxsa_valid 0`、移出字节相等、fork 根回到 1;tape 16 档 `<=15x`,64/102 档 15x 项由预先定义的 stay-native 判定取代——证据:`agyneon` 真实 tier 64 `416.2M` 步、load1 2.43,全部 `[r6-OFF]` frame-slot ld/st `14.58%`(r6_64 `6.95%` + r6_n `7.62%`),加 `[r7+OFF]` 后 `24.3% < 25%`,故判 stay-native;这是应用预设 fallback,不是放宽;热启动 `<=1.10x` 新 v0.1.8。
- **v0.1.x 尾段**:v0.1.6 载体;v0.1.7 作废(内容移入 v0.1.8);v0.1.8 M1 嵌入 lnx;v0.1.9 纯 libc 副本去除类(20 单元,LOCAL -444,835B / -21.70%,APE 9,308,637B sha 67e52510);六单元表批**未排槽**;v0.1.10 tape 运行时范围加收窄速度门(102 cmp EQUAL、16 档 15x,64/102 VM 判 stay-native);v0.1.11 下一静态重复类;v0.1.12 薄宿主调用表加表批 A;v0.1.13 批 B 加先拆后迁批 2;v0.1.14 冷 VM 与剩余拆分(新 wall-clock share 判据、stay-native 复测);v0.1.15 有状态 guest;v0.1.16 六目标加出口门(六目标一致从 v0.2.0 移到这里)。
- **v0.2.x 循环**:账本 `build/opt-ledger.tsv` 绑定候选身份(每切片每目标 `.text` 字节;每基准指令数与中位墙钟,load1>2 记 NOISY;nn 权重字节与节点;tape 步数/原生指令)。基准集 `tests/bench/` 加 `build/bench-set.tsv`,v0.1.x 末冻结 12 项,只追加。候选:A=对性能最热的“留原生”函数做 asm 重写;B=从 gold 构造的 nn 结构/权重改动(不训练)。验证:A 以旧实现为 oracle,全枚举或 golden 字节 cmp,变异先红;B 逐项评估相等;两者都过字节等价回归。仅当目标指标超过噪声带 `>=3%`、其他回退 `<=1%`、六目标验证全绿才保留,否则当天回退并记 REJECTED。每个 v0.2.N = 一个改进类加一个目标增量。
- **前三个**(阈值提议,v0.1.14 重新基线):v0.2.0 nn 体积与步率(暂定先做:权重 `-15%`,tape 倍率 `15x -> 10x`,评估相等);v0.2.1 lnx/x86_64 asm 热类 1(前 5 函数,基准指令中位 `-10%`,`.text` 不增,其他目标保持参考实现);v0.2.2 arm64 asm 加第二批热点(每架构 `-8%`,其他地方零回退)。
- **v0.1.x 期间并行建设**(工具进 main):agy-flow 基准 harness、opt-ledger 与 devsvc 保留/回退门;agyneon 每函数指令画像(扩展 perf-hot);agyneon2 asm 切片构建路径(参考实现与 asm 双轨加字节比较器);agyneon3 nn 重建路径(gold 到权重到逐项评估,一条命令);agy-h 六目标 asm 验证矩阵与 CI 成本;cdx 对保留/回退门做对抗复核;ccogweco 出口门检查加留原生冻结清单生成器;omp-grk 基准噪声带(9 次重复)。
- **风险**:优化即将迁移的切片(由留原生冻结清单阻断);六目标 asm 成本(每版只做一架构,参考实现留作 oracle);基准作弊(冻结、只追加的基准集)。
- **最不确定**:64/102 档 15x 全档门已在 v0.1.10 前按预设 fallback 判 stay-native(14.58%<25%);若后续测量推翻该判定再按新版本号处理;留原生清单是否有足够时间份额做 asm(证伪:立即从 slice-units + perf-hot 算留原生时间份额,低于 30% 则 v0.2.0 先做 nn/tape)。
- **门面仓方向**(所有者 2026-11-29 提示,v0.2.x 起):对外门面迁到独立新仓 `partnernetsoftware/cx`,`unisacc` 仓作孵化与开发仓,成熟后定期发布过去(快照式,不同步内部账本与归档)。v0.2.0 槽起一个设计单元,迁移前答四问:内容边界、发布工具(沿用 `release-exec` 七步与回滚,目标仓参数化)、版本号与标签单一来源、产品内嵌仓库字符串的切换时点与兼容期;先完成 `#pragma cx` 全量置换(v0.1.12 装根后首提交),使门面仓公开源码只带新拼写;迁移前现行发布链不变。
- **v0.2 进入条件与核心库包重整**(所有者 2026-11-29 提示):v0.2 不按时间进入,按证据进入:`check-v01x-exit` 通过,且六切片逻辑迁移 nn 化(v0.1.13 到 v0.1.16,v0.1.19 收口;v0.1.17、v0.1.18 不做迁移,见下文 2026-12-01 重排)有可测的进展与收益,否则继续 v0.1.x。趁 `partnernetsoftware/cx` 与 `cx-pkgs` 迁移,把进入 `unisacc.com` 的核心库包按 L0/L1 重整(清单、字节占比、依赖、使用者、应留 `cx-pkgs` 的包),作为 v0.2.0 设计单元的一部分而不是入口条件;先做一项只读盘点备料,排在执行窗口空档,不占 v0.1.12 的位置。
- **cc 排期**:72 小时 M1 目标优先;v0.2.x 基础设施现在只在 M1 关键路径之外的窗口起步(ccogweco、omp-grk 静态部分、agy-flow 在 v0.1.6 后);M1 所有者(agy-h、agyneon3、agyneon、agyneon2、cdx)在 M1 私有 APE 跑完后接自己的 v0.2.x 基础设施项。

## 追加裁定(2026-11-27:stay-native 暂定、K 复用、噪声带)

### stay-native 暂定(cc,10:4x)

- omp-grk `213ed07bd` 静态测得 stay-native **字节份额** `515,445 / 2,441,257 = 21.1%`,低于 30%;这是代理口径,**时间份额**待 agyneon 每函数画像,记 `UNMEASURED`。
- 暂定顺序:v0.2.0 先做 nn/tape 类(权重与步率),asm 热类移到 v0.2.1;最终顺序以时间份额实测为准。

### K 复用裁定 A(fable,10:5x)

- 公共资格计数**永不**复用证据;K 只是影子实验与重跑排序辅助;v0.1.6 全量实跑,发布说明写“full real run N batches, REUSED 0”。
- 若影子实验无反例,可向所有者提案修订铁律文本;所有者改写前,`REUSED` 永不计为 PASS。
- cc 更正:此前“跨版本等 K 份额 0% < 30%,丢弃”的结论撤回——K 含整个 APE sha,0% 是构造使然,什么都没量到。保留 K 记录;后续用两项测量决定:(a) 同 APE 重冻结(仅注释头变化、APE 字节相同)的等 K 份额;(b) 细 K 只哈希批次实际触达的切片/单元,使未触达变更单元的批次跨版本保留 K;后者可作为 v0.2.x 工具候选。公共资格仍不得计 REUSED。

### 噪声带与保留阈值(omp-grk b540813b7,原生 0.1.6 ed50199f,9x3,load1 2.60)

- 实测噪声带:`stream_e4_c1` 2.790%、`stream_e3_c1` 0.388%、`cli_compile_c1` 10.727%。
- v0.2 每基准保留阈值=`max(3%, 2 x 该基准实测噪声带)`;因此 `cli_compile_c1` 需 `>= 21.5%` 才可保留,在降噪前不能作为保留指标(可增加重复或加长负载)。

## 追加裁定(2026-11-27:速度门收窄、slot promotion、逐单元宿主开销)

### 速度门与超指令

- 超指令原型(agyneon3 安静机):top-3 融合使 16 档 `14.91x`(PASS),64 档 `18.33x`;top-10 上限约 `16.7x`。后置 regalloc 原型停止(`f5d1ab783` 只保留为静态统计工具)。
- v0.1.10 收窄:全部 102 单元在 tape 下、102 档 cmp EQUAL、16 档 `<=15x`;64/102 档 15x 移入新 v0.1.11。
- 新 v0.1.11(证伪后重定义):64/102 档 VM 单元判 **stay-native**,原 slot-promotion 速度目标失去依据——slot promotion 最多去掉约 `15%` 步数,不足以把 `18.3x` 拉进 `15x`。v0.1.11 只保留版本槽,装下一个独立迁移类;无可独立成类者按类规则并入相邻版本。`check-v01x-exit` 的 tier 64/102 15x 项由该 stay-native 判定取代,依据:agyneon 真实 tier 64 `416.2M` 步、load1 2.43,`[r6-OFF]` `14.58%`、加 `[r7+OFF]` `24.3% < 25%`;这是应用预设 fallback,不是放宽。原生基线仍按候选身份冻结。
- 下一步:agyneon 定位 slot 发射点(file:line)并测 tier 64 非取址标量局部 ld/st 动态份额;agyneon3 分片 tier 102 取 cmp EQUAL。

### 逐单元宿主开销(证伪结果)

- agyneon2 `96633e74`:m25 叠在 v0.1.7 链上使 PT_LOAD R E `+3,315`B;tl_dce 后活代码仅约 `2.5KB`,而每单元 string bridge+cache+拒绝约 `5.8KB`,宿主开销真实。
- 决定:(1) TapeRuntime 通用共享 bridge(字符串取值+值调用),把每单元宿主成本降到几百字节(agyneon3);(2) 迁移顺序按 tl_dce 后链接入口里的活代码字节排序,不按对象 `.text`(omp-grk);(3) 表批(新 v0.1.9)在宿主开销实测变小前不开。

### 编译器尺寸候选(记录)

- `__init_u` 把 brace 初始化静态聚合下沉为 `.bss`+逐元素 store:lnx/x86_64 占 `133,891`B `.text`(4.92%)与 `134,424`B `.rela.text`,lnx/arm64 `143,012`B;`m49.o` 单独 `78,148`B。含 const 与非 const;归 v0.2.x 编译器尺寸类,按 opt-ledger 逐切片度量,全量预跑验字节等价。

## 追加裁定(2026-11-27:v0.1.9 = 去静态 libc 副本)

- v0.1.9 定义能力:上层产品单元去掉各自的静态 libc 副本,printf 家族改走 L0 `sy_*`/`mm_*`/`tx_*`;退出判据 PT_LOAD R E 净减 `>= 40,000`B(对新 v0.1.8)。
- 首证 LOCAL:driveroute+tapegate+drivelink 合计 `-99,193`B,诊断字节相同(agyneon2 `6d6bc885b`)。字节棘轮 `check-stdio-copies` 锁产品上层 `.o` 的 `_u_vfmt`/`_u_ffmt`/`_u_dexp`/`fprintf`/`fputs`/`snprintf` 等为零,cxlibc 对 `src/` 与 `cx/` 保持硬门。
- falsifier 已过:`nm` 在 v0.1.7 链 g2 对象中发现 21 个单元带静态 stdio core,共 `322,888`B 对象 `.text`(DCE 前);第一周 driveroute、tapegate、drivelink 做 nm before/after 回执,三单元合计 PT_LOAD R E 净减 `<45KB` 即外推失败。
- tape 迁移不再按大小判定:改按 `tl_dce` 后活逻辑字节加 golden 全枚举;尺寸只报告,不参与判定。v0.1.8 的 6 单元表迁移验收同改此口径。
- v0.1.8 说明须保留:尺寸变化不归因 tape;driveargs `-13,641`B 归因未证;tapegate loader 可能自带 stdio 副本。
- 后续版本(v0.1.10 起)不因本裁定改号或改序。

## 追加裁定(2026-11-27 末段:v0.1.9 纯 libc、v0.1.10 运行时、v0.1.11 静态重复)

- v0.1.9 为**纯** libc 副本去除类:20 个上层单元,`a95f0fc86..bc2177979`;按链回执的每单元 `-O` 级别(m0.o `-O2`)重算后 LOCAL PT_LOAD R E=`0x187d1b`=`1,604,891`B,净减 `-444,835`B(`-21.70%`),entry.elf `78d933cc...`,APE `9,308,637`B/`67e52510...`,ccapi 独立重放 MATCH;recipe `tools/build-objs-from-tree.cx` main `3dfe1e7fd`,exit `check-v019-exit` main `7f399bbad`;旧 `-441,128`B/`0x188b96`/APE `1619e9a4` 作废(m0 在 `-O1`)。原 6 单元表迁移不并入本版,按类规则另行排槽,后续版本号不改。
- v0.1.10 = tape 运行时范围(bridge、call_out、touched-span clear、guest-slim、A2、pack;w/agyneon3 13 提交加 self-audit 修复)加收窄速度门。tier 16 `<=15x` 的判据必须写明**一个** fixture 身份,不能拿不同 fixture 的数字互比。判据运行已在 `w/agyneon3-v0110-main c6890eb23` 得 GREEN LOCAL:tier 16 `14.113x`(FixA),c2/c3 `106/106`;身份元组 = 已装 0.1.6 根、FixA、harness `307a43835`。speed-gate 集 `14.58x` 与内置 fixture `15.65x-17.18x` 只作背景。102 档 cmp EQUAL;64/102 档 VM 单元仍按预设 fallback 判 stay-native。
- v0.1.11 = 下一静态重复类:SHA-256 收为单个 L0 `sy_sha256_bytes`(约 `55KB`),`cx_read`/`cx_write` 的 heap 与 `FILE*`(约 `45KB`),deps/driveplan,heap 批;RT_EXTERN 函数共享只作判后 side item(活代码 `63.7KB`)。
- 退出判据只可收紧,不可放宽;v0.1.12 及以后保持原样。

## 追加裁定(2026-11-27:迁移加速)

- 所有者指令:stay-native 不是终态,迁移继续;准入按**正确性、速度、可维护性**,尺寸只记录,从不否决。正式撤回 prd_mempalace.md 的“单单元净降不足 2,000 B 回退原生”条款。
- 正确性:golden 全枚举或字节对拍。速度:calls_per_run 乘单次成本实测;启动预算 `<=2,000us`(含 0.91ms boot),热启动 `<=1.10x`;热单元各 `<=1%` fixture 墙钟、合计 `<=10%`。可维护性:源是表或生成器且带 `--check`。
- 迁移顺序按成本升序:A m53(已完成)、driveargs、modelnumber、m25;B route、m20、m54(route 若按 token 则先做批入口);C 9 个纯核;D 冷 VM;E 有状态(tapelink 两回调原型、m16、m9、cxmod)。
- 宿主开销三层:共享 TapeRuntime(M1 已付)、薄宿主调用表(TapeUnitSpec ~32B + 16-24B stub)、按签名 shape 复用宿主桩;每单元从 5.8-9KB 降到 200-600B(估计)。
- 版本:v0.1.8 M1、v0.1.9 libc、v0.1.10 tape 运行时、v0.1.11 静态重复、新 v0.1.12 薄宿主表+批 A、v0.1.13 批 B+拆分 2、v0.1.14 冷 VM+剩余拆分(wall-clock share 新判据在此进入,不追溯;stay-native 行须写 re-entry 条件与复测日期)、v0.1.15 有状态 guest、v0.1.16 六目标+出口门(最早)。
- falsifiers:批 A 任一单元 calls_per_run `>200`;shape 扫描 `>16` 或 top 8 `<80%`;第三单元边际宿主成本 `>600B`;v0.1.11 私有候选热启动 `>1.10x` 则不进入 v0.1.12。

## 追加裁定(2026-11-28:v0.1.10 起重排、v0.1 终点、agy-cage 复盘跟进)

- v0.1.14：从提交 `1b0c7e0a5` 及其 U14-2 后续修正重新合入 route 和 modelnumber guest。
- v0.1.15：从提交 `5c8a945d0` 及其 U15-1 后续修正重新合入 m20 和 m54 guest。

- 重排(fable 2026-11-28 09:50,cc 采纳):v0.1.10 = Windows codegen 栈探测(SizeOfStackCommit 回 0x1000)随车 8 个 UNISA_* 改名;v0.1.11 = 六切片推进一阶(osx/win S2,lnx/arm64 S3,driveutil/path S2),不加新单元,任一片红不冻结;v0.1.12 = 去静态 libc 副本 19 单元(原 v0.1.9 判据);砍 B 档降级线、对调条件、modelnumber 批量入口。本节之前各行的 v0.1.11 及以后版本号整体顺延两位。
- v0.1 终点:以 `check-v01x-exit` 全绿为完成,不以版本号;按顺延估计在 v0.1.18 前后(v0.1.13 静态重复合并、v0.1.14 薄宿主表加批 A、v0.1.15 批 B 加拆分 2、v0.1.16 冷 VM 加剩余拆分、v0.1.17 有状态 guest、v0.1.18 六目标收口加出口门);v0.1.14 重新基线时复核。(本行版本分配已被下一行 2026-12-01 重排取代:有状态 guest 与六目标收口加出口门顺延到 v0.1.19 及之后,终点估计相应后移。)
- v0.1.17 交付归属(cc 2026-12-02 02:05,依据 origin/v0.1.17 尖端 64a248960,相对 main 21 个非合并集成提交加 1 次合并):已落 = MIG-A/B/CD/E(库包钉表与分层)、集成者补丁与 release-chain 拆分、P2b-a2、accept-warm、multired、prior-evidence-gen、cold-accept、lanes 与 window-pack、release-post-dry、U1 与 release-post 夹具、U5b 与快照读锁、U2 与 U5、G7 预提交成本与账本、缓存清理工具、第 12 步(每日冒烟 16 片)、G8(推送回放与工作树采用)、发布就绪文档、名册。推迟到 v0.1.18 = crypto-adopt、net-httpd 拆分、prerun-allowlist-gen、merge-dup-rows(首位)、lane-manifest-shape-gate、W5/A-include、merge-kit-prepare-residue;预编入口(prepared-entry)与旧 admin 采用补丁视冻结前完成度定,未完成者带声明发布或顺延。冻结前红项:EXT_PIN_CHECK 夹具(cdx-b 修)、冻结看板旧范围账本(旧 admin 采用)。
- v0.1.17 已公开并设为 Latest；发布决定 Y2 `cc448b9c8`，证据见 `release/evidence/0.1.17/INDEX.tsv`。
- v0.1.18 已公开；发布决定 Y2 `f3bd24db7`，证据见 `release/evidence/0.1.18/INDEX.tsv`。
- v0.1.18 已落(cc 2026-12-02 15:15,至 33dba9688):时限四键与读表 fb4025013、93ba1a342、e68b7698f、2614da971(数值仍 60/58/55/53);A 收集全红 b8f32ff83;计划内未测单列 0d11bf29b;公开前草稿读回 e885182a4、30d6bce08;发布后置守卫 c12fd3122;冻结闸 9721f6536;租约重试 50e13398a;审计工具 cbdee59ed、f28f25b06、f5f095696;G 前两笔 ecaf7bdc4、4f07572e1;E 预热 a213c0938、33dba9688(产品首次解包竞争另修)。F 暂停:须每项有两晚逐批 PASS;夜跑自 11-17 未真跑,修复在途。
- v0.1.18 续(cc 2026-12-02 15:40):d23a7a686 收紧夹具 = ccfa67e9f;夜跑输出边界与拒绝原因 = a801e4a63;D 影子预跑 = eda76c5d6(有缺陷,修复前不得启用 --with-shadow-prerun);check-dvqualify 六红修复 = agy1 97b645d27。G 拆分停止(60.8 s 对 73.3 s)。
- v0.1.18 再落(cc 2026-12-02 16:45,至 5b0394c62):a6753fbe3 旧名兼容用例改双步;726435a73 PLAN 六案与 limits 并入 dvqualify、dvqualify-resume;d10eac373 gen-all 夹具改写未钉目录;7a5e7b463 影子跑有界等待、绑定版本、总结文件防改(上一行 D 的缺陷由此修复,真跑待 0.1.18 候选);4d5cd94df 90 秒表第二步(数值未翻)与缺核心时的通知;5b0394c62 dvqualify-route 修复。a403ef44f 夜跑落库已由 4d5d41d75 撤回,夜跑线不属本版。F、G 推迟到 v0.1.19(`plans/v0.1.19.md`);退出门本版只取第 1 次,连续两次记 UNMEASURED。
- v0.1.19 当日落库(cc 2026-12-03 晚,v0.1.19 分支 aa6e3c911 之后):b1d00ace0 流收据大块摘要改用内核 SHA;6a4611665 链接后复核开发编译的源文件;5d992d5bf 缩短 APE 启动器缓存命中路径;173cc07ab 加速 S1/M1 校验与数据行扫描;44219e11f 安装保留普通入口环境的快编译启动器并支持只编译发布;d2236f2cd 修复快编译执行检查泄漏禁用缓存环境;5b7e86878 devfast 容器内容进入全部身份键;b2ba4162d 合入 main。同期 main 自 fca2dee89 起:4cd8c0913 与 45aec471a 与 206429ecf 给 register.cx 加 --need(只读报全部登记,--fix 自动项,脏表先拒);146d8d4cf devsvc-core-b 与 -c 改用已准备核心;255d84772 push-replay-recovery 改用已准备材料。本条所在提交:devsvc 固定版本缓存发布先写 .sha 再改名、无封印条目不采信、构造目录改在 TMPDIR 且先清旧目录,自启动等待加 DEVSVC_START_WAIT_MS 与更清楚的拒绝文案。
- v0.1.19 重定主题与搬槽(cc 2026-12-04,依据 `helpers-try/v019scope/decision.md`):v0.1.19 = 速度与开发快车道(原生内核批 1/2、devfast/devbatch、流式、splitkey(`83a46f3e0` 已落 v0.1.19)、native-kernel-ci);v0.1.20 = run-like-bun(见下);v0.1.21 = 有状态 guest、六目标收口、`check-v01x-exit` 全绿(原 U19-1/2/3 改名 U21-1/2/3,判据原文不动,见 `plans/v0.1.21.md`);v0.2.0 进入条件仍为 `check-v01x-exit` 通过。不算静默降级:判据未删未改口径,零权威变化的含义为 `slice-units.tsv` 在 `refs/tags/v0.1.18` 与 v0.1.19 之间逐字节相同,有权威列变化的批次剔出到 v0.1.21。CI 现状:native-kernel-ci run 3:Linux 两格已过收集,Windows .cx 失败(原因调查中),mac 待定;未得绿跑前不写入"含六目标证据"。
- v0.1.20 条目(据 v020/roadmap.txt):
  - (1) 判断:整程序 e3..elf 任何单项提速到不了 1 秒;选 FNO = 函数对象库 + 驻留 worker 池 + 按需编译 + 内存直链,其余作乘子或砍掉。
  - (2) 基线(终端读数,无原始文件):devsvc-core 冷 28-31 s(原生核)/ 49 s(解释核);改一行 24-30 s;运行缓存命中 146 ms 经 sh;hello 315 ms;今天只用 1 核。
  - (3) 关键数(终端读数,无原始文件):1.655G 步,e3 占 54%;按模块并行关键路径 21.6 s(主文件 437 KB 单元);典型命令只执行 3.6% 字节。
  - (4) M1(第 1 周):WP1 粗粒度分组切分加前言快照,每组前言 1.25 CPU 秒(RAW-SUMMARY.txt in fnsplit, CPU seconds, measured by the writer; not wall clock)(逐函数切分已被证伪,不再作为方案);WP2 在 plain 路线做(保留给 v0.1.20),带 DT_HASH 偏移缺陷待修:链索引;WP3 ccpool 驻留 worker 底噪;写域互不相交。目标不变。
  - (5) M2(第 2-3 周):按粗粒度分组的对象库加内存重链,一行改动 <= 1.0 s,终态 <= 0.3 s。
  - (6) M3(第 3-4 周):驻留池 + 全核并行 + 包内预置库对象,轻命令冷跑 <= 6 s(4 核)。
  - (7) M4(第 4-7 周):按分组惰性编译 + 首调用序预取,轻命令冷 <= 1.5 s,同程序再跑任何命令 <= 1.0 s;hello <= 130 ms。
  - (8) 砍:逐函数切分、融合模型(f)、单做的按模块并行、单做的内存发射;延后:整程序阶段更多原生覆盖冲刺。
  - (9) 红线:输出与整程序 -run 逐位一致;不缓存结论;不支持特性整体回退。bun 对照 UNMEASURED,由所有者按 plan.md 第 6 节命令测。
  - (10) 证伪:粗粒度分组加快照路线的 WP1 CPU 合计 > 35 s 或关键路径 > 4 s 则放弃,改走 b + g 保 0.3 s 改动路径,冷跑目标下调到 10 s 内并如实记录。
  - 注:WP1 具体数字取自请求方陈述,未核。
- 重排(所有者 2026-12-01 提议,fable 盘点后 cc 采纳):v0.1.17 = 核心与 ext 库包迁 cx-pkgs(std/ 与 pkgs/,镜像逐字节、钉 cx-pkgs origin/main)加 v0.1.16 发布期补丁集成;v0.1.18 = 发布列车尾段与预跑输入合同的单类重构(U18-1 公开前证 Y2 可行加假远端演练,须最先落;U18-2 输入合同与全量预检;U18-3 预跑生产者相位;U18-4 环境与路径单一合同;U18-5 计划期按实测时长定并发;U18-6 证据相位规则与 INDEX 仅工具写),每单元按 v0.1.17 发布实测(回滚行、手写 INDEX 行、人工续跑标记、rc=124 窗、WAIVED 行)决定保留或砍;原 v0.1.18 六目标收口加出口门顺延 v0.1.19。逻辑臂(unisacc-cx.com):所有者 2026-12-02 撤销 v0.2.0 约束,与 nn 臂并行实现,cdx-c 起 e1(列车外、不进预跑与冻结域),下一段按价值选 e3。之后 v0.2.x 按本文件 48-57 行循环(asm 打磨切片、nn 结构与权重)。
- 重构(所有者 2026-12-02 令 fable 反思,cc 采纳):v0.1.17 冻结后 7 小时 20 分里只有 29% 在跑测试,根因 R1 全集首跑在冻结后、R2 遇红即停加常驻红基线、R3 证据按冻结源整体作废、R4 测试结论依赖缓存温度且串行兜底、R5 发布列车每版自加固只增不减。v0.1.18 只做发布列车与验证架构:A 预跑收集全红不停机(cdx);B 清红基线,策略行降到 5 条以下(cdx-b);C 证据键改为 APE 摘要加批次输入闭包加 harness(cdx、agy-cage,涉铁律字面,待所有者认可);D 小时集成后影子全跑左移(agy-cage);E 窗口外并行预热与 8 道真并行,预跑不超过 45 分钟(agy-cage);F 工具检查移出产品资格域(cdx-b);G devsvc 按执行体切闭包,每个冷编不超过 20 秒(cdx-devsvc)。退出门:冻结到公开不超过 2 小时、预跑中途零确定性停机,连续两次达标;门过之前功能版本照常开发但不冻结不发布;门达标前预跑集合不净增批次。停做:发布日逐个拆近限批次救火、按冻结源重盖策略、U18-6 INDEX 哈希链、devsvc rebind 与 reply 动词。
- agy-cage 复盘(moltbaby docs/cx-migration-retro-20261127.md)跟进,归属与状态:
  - (1) prd_cx_spec.md 速查、报错对照、两个服务端范例:补丁 moltbaby docs/prd_cx_spec-additions.patch(sha256 8a942a61...),v0.1.9 公开后 cc 通读后落 main。
  - (2) 冷启动:不立项;实测带 `--` 热启动约 10 ms,慢在改后首次冷编译;spec 写明调用必须带 `--`。
  - (3) strcasecmp/strncasecmp 暴露:v0.1.12 去 libc,与 tx_ 同类函数一起出。
  - (4) 报错行号落 stdio.h:1:1,保留 `#line` 映射:编译器一类大改,v0.1.12 之后单独成版,排槽时先写可证伪第一步。
  - (5) `cx doc <模块>` 自省:main 工具线,公开后派窗口,带 check 与批次。
  - (6) 胶水包 sysx.capture、text.sb、net.httpmini 与库包准入契约(返回值惯例、公开与私有、版本声明):库包线,与 v0.1.12 的 L0 接口同批定。
  - (7) P-384、SHA-384/512:复盘称已排 v0.1.4,实未排(ext/crypto/tls13.cx:175 仍 -ENOSYS);进 ext 加密线,公开后派窗口。
- 增量化(fable 2026-11-28):证据按(候选二进制哈希,批次输入闭包哈希)记账加版本分支头持续资格化,冻结即晋升;其中"同一份字节的实跑证据不因提交号变化而作废"待所有者裁定,未批前一律整跑。工作单元:(a) agy-flow 证据行加闭包哈希列(待裁定);(b) agyneon3 闭包精度测量;(c) agyneon2 持续资格器(设计页 w-agyneon2/.work/version-branch-qualifier.md)。

## v0.1.10 至 v0.1.18 全并行工作单元(注:2026-12-01 重排后,下表中标 17、18 的单元槽位顺延到 v0.1.19 及之后;fable 2026-11-28 11:35,cc 采纳;所有者令:一次规划全并行,滚动叠栈集成)

接口先冻(截止 12:30):I1 tape-units.tsv 列与阶段词表(agyneon3);I2 在单元事实表追加去向/版本槽/状态/re-entry 列(ccogweco 起草);I3 宿主调用表格式,shape 上限 16(agyneon2);I4 纯 guest 合同:入口、max_ret、budget、refuse_tag、BSS 窗比较、ZCAP+1 变异、本地 oracle 断言(agyneon3,以 path/driveutil 为范本);I5 L0 新名:sy_sha256_bytes、tx_ 大小写比较、库包准入契约(agyneon);I6 共享表协议:w/ 分支不提交派生表,只带自己的 manifest 与登记行,派生表由集成者叠栈时 derive --write(cc);I7 出口门判据与输出格式,版本门按内容命名 check-exit-<类> 加版本映射表(ccogweco);I8 executor-selection.tsv status 词表与口径(agyneon3)。

| id | 版 | 目标 | 窗口 | 现在可开 |
|---|---|---|---|---|
| U10-1 | 10 | win 栈探测复核落 v0.1.10 | agyneon2 | 是 |
| U10-2 | 10 | win 运行时常驻门,Windows CI 实跑 | agy-h | 是 |
| U10-3 | 10 | seq_next_version 修复 | agyneon | 是 |
| U10-4 | 10 | 合栈、冻结、整链 | agy-flow | v0.1.9 公开后 |
| U11-1 | 11 | 单元表管线、lnx S3、osx/win S2,变基到 v0.1.10 头 | agyneon3 | 是 |
| U11-2 | 11 | lnx/arm64 S3 接线(b0dcda7ea 已做) | agyneon3 | 是 |
| U11-3/4 | 11 | path、driveutil S2 落库 | ccogweco | 是 |
| U12-1 | 12 | 去 libc 三提交(w/agyneon2-v019 a95f0fc86、42d5ae407、bc2177979)预变基到 v0.1.10 头 | agyneon2 | 是 |
| U12-2 | 12 | tx_ 大小写比较(strcasecmp 类) | agyneon | I5 后 |
| U13-1 | 13 | L0 单一 sy_sha256_bytes 加先红检查 check-exit-dedup | agyneon | 是 |
| U13-2 | 13 | 消费方切换(SHA 11、heap 17-18、cx_read/cx_write) | agyneon | U12-1 落栈后 |
| U14-1 | 14 | 薄宿主调用表事实表、生成器、shape 扫描 | agyneon2 | I3 后 |
| U14-2 | 14 | 批 A 纯 guest:route、modelnumber | ccogweco | I4 后 |
| U14-3 | 14 | calls_per_run 与边际宿主成本测量 | agyneon3 | U11-1 后 |
| U15-1 | 15 | 批 B 纯 guest:m20、m54 | ccogweco | I4 后 |
| U15-2 | 15 | 先拆后迁批 2 的拆分计划 | agy-h | 是 |
| U15-3 | 15 | 按表拆分改源 | 待定 | U13-2 后 |
| U16-1 | 16 | 每函数画像与 wall-clock share | agyneon | 是(重跑排队) |
| U16-2 | 16 | sha 迁 VM 字节码、冷单元 | 待定 | U13-1、U16-1 后 |
| U17-1 | 17 | 有状态 guest ABI 探针 | agyneon2 | U14-1 后 |
| U18-1 | 18 | check-v01x-exit 开红加留原生清单生成器 | ccogweco | I2 后 |
| U18-2 | 18 | 六目标执行器实测 | agy-h | U11-2 后 |
| T1 | 线 | 预跑清单派生、写死计数改派生 | agy-flow | v0.1.9 公开后 |
| T2 | 线 | 持续资格器 | agyneon2 | U12-1 后 |
| T3 | 线 | 提交门成本 | agy-h、ccogweco | 是 |
| T4 | 线 | cx doc | agyneon | 排后 |
| T5 | 线 | P-384、SHA-384/512 | agy-h | 是 |
| T6 | 线 | 胶水包 | ccogweco | I5 后 |

集成:版本分支逐级叠(v0.1.11 基于 v0.1.10,依此类推),单元复核通过即并入,集成者重算派生表;栈顶前进跑受影响批加集成冒烟;发布仍一版一候选从最低未发版逐个冻结;晚发现缺陷修在含它的最低版本分支再逐级上合;同类缺陷第二次出现停该类后续单元先补检查。风险封顶:v0.1.10 冻结到公开仍超 2 小时则暂停 v0.1.14 以后新开发转产线;v0.1.14 以后现在只开纯 guest、测量与计划表;复核每窗口在途不超 1 件。

## 2026-11-28 19:30 编排重置(所有者令,取代上文的窗口与分支编排)

所有者令:停掉全部 agy 窗口与 w/lane/int 分支;只留 cc 与 cdx 协作,遇难题开 fable。一单元一分支的模式作废(当日堆出 219 条 w/ 分支)。分支只剩 main、v0.1.4 至 v0.1.11、ujs;被删分支的指针备份在 refs/archive/,各工作树未提交差异备份在会话临时目录。

v0.1.10 任务树(冻结 rev 7d0dd7da4,整链 501/501、负例 19/0、osx/lnx-arm64/win-m53 三项 CI 绿):
- (1) 只改工具的修复提交 f9992ff86(check-split-parents 夹具,d436ab5a6 之后失配),分支 v0.1.10 已指向它;
- (2) 核对:祖先含 7d0dd7da4、改动仅 tools/、源码身份与候选 APE 不变(cdx 独立重算);
- (3) 旧预跑目录(侦察,100/291)移走备份,新目录全量预跑,win arm64 netregen 10 项按已证明的 x7 下界检查登记预期失败(附反汇编证据);real-commit 等贴限批进最后的单作业暖态窗;
- (4) 3 个一致性 CI 在新 rev 上读回确认(osx 回执须含 ape_sha=);win-runtime-smoke 为旧工作流,发布说明如实写缺口;
- (5) release-exec 带 --post-chain-merge,说明写明 v0.1.10 含 v0.1.7 至 v0.1.9 内容、v0.1.9 未公开、14:37 的缓存文件人工补齐、15:03 重启、旧产品基线 0.1.2。
(1)(2) 先做;(3) 起跑后 (4)(5) 的材料并行准备;cc 与 cdx 各自一件,cdx 一次只审一件。

公开后:已落库工具单元(refs/archive/ 下)逐个合进 main,每合一个重算派生表、跑棘轮与受影响批,cdx 复核;再叠产品单元。
## 2026-11-28 21:30 迭代模式改为侦察收齐(所有者提问,fable 设计)

- U-scout-1(devsvc 迭代,main,窗口 cdx-devsvc,以 DEVSVC_OWNER=cc 在共享检出提交,提交说明以 "U-scout-1 (cdx-devsvc):" 开头):(1) prerun-drive run --scout 加 run 读 expected-fail.tsv;(2) tools/prerun-reds.cx 红账本与根因聚类;(3) rebase-rev 读真实目录并支持 --execute(改动与 SOURCES_SID、链工具哈希零交集才放行)。验收用 v0.1.10 真实预跑目录离线完成:预期失败不少于 1,容器环境变量簇不少于 4 个成员,近限类不少于 2,聚类不超过 8,rebase-rev --plan 复用加重跑等于 666。
- 防呆:同一失败连续两次不改即停手,不原目录重跑第三次(2026-11-28 W0254 三连违规)。
- 红灯统一先暖态 -j 1 单跑再定性(近限类 packing-authority-chain、chain-tool-identity、entry-build-root-dedup、chain-ready-launch-b/c)。
- v0.1.14/v0.1.15 重新落地来源:U14-2 来自 1b0c7e0a5,U15-1 来自 5c8a945d0(从 v0.1.11 移出,见 K4 提交 19f6d04e5)。
## 2026-11-29 01:00 v0.1.10 发布路径暴露的流程缺口(v0.1.11 起步清单,devsvc 自主迭代认领)

- 已落库:PIN-1 钉住证据目录(04402ee61);MR-1 合并规则有效期(383c6149b);U-scout-1 侦察收齐与 rebase-rev 可执行(d71f22e25、26779a122、13de9dcd5);冻结锁两条路径接受声明的集成者(0dba0a8f7、15014be96)。
- 待做(devsvc 自主,按节省小时排序):(1) 冻结锁/共享检出写保护/钩子三个守卫对集成者的一致性:三个入口的断言加变异,freeze transfer 命令(改持有者必须留原因与豁免);(2) 近限批的窗口外备料阶段,材料身份去掉绝对路径,表驱动的两阶段批运行器,不改批次行(冻结期 tests/ 不可改);(3) 139 处未检查 cx_fmt 返回值邻接执行器,前 20 项先做;(4) 发布命令序列固化为一个工具(pack、折叠、warm、干跑、实跑),不再靠人拼命令;(5) 合并后派生闸门(product-map 重生成、棘轮)进 merge-version gate。
- v0.1.14/v0.1.15 重新落地来源与 U-scout-1 后续另见前文。

## v0.1.11 交付与 v0.1.12 接续

v0.1.11 按 `plans/version-roadmap.md:125` 的重排交付六切片推进，不增加产品单元。候选源为 `6ce2e3a52`，APE 为 `c1b21ca6`。交付状态依据单元表、派工记录、冻结树和 `build/executor-measure.tsv`。

| 单元 | 状态 | 交付或剩余验收 |
| --- | --- | --- |
| U11-1 | 已交付 | 六单元表管线及目标分级，登记提交 `4bd5d2ccc`。冻结事实见 `exec/facts/tape-units.tsv`。 |
| U11-2 | 已交付 | Linux arm64 S3 接线 `b0dcda7ea`；资格入口偏差见 `prd_mempalace.md:27`，原生证据为运行 `46195094480`。 |
| U11-3 | 已交付 | path S2，登记提交 `bf2e6ae1e`。 |
| U11-4 | 已交付 | driveutil S2，登记提交 `0eccafe14`。 |
| U11-5 | 已交付 | cdx。Q1 出口门改判六切片，`c2f6e01c9`；测量状态由 A2 `16bf4b561` 移出产品字节，R4a `119baaa30` 补齐证据读取。 |
| U11-6 | 已交付 | cdx。Q2 证明越界 guest 的产品输入闭包，检查 `5041ff7d8` 查出范围污染，K4 `19f6d04e5` 移出相关栈。 |
| U11-7 | 已交付 | 派工 cdx，cc 执行首次合入和冻结。合入 v0.1.10 终态和 devsvc 守卫 `c552086a7`，补合 main `5d43b0afe`，集成到 main `cc047af60`，C0a/C0b 为 `4bcfe8236`、`6ce2e3a52`。冻结后重算产品图 `0f10dbb5f`。 |
| U11-8 | 部分交付 | 同一候选已记录 macOS 两项、Windows 两项和 Linux arm64 一项 PASS。Linux x86_64 等待打包候选的 candidate-native 收据，当前为 UNMEASURED。采集器工程化在解冻后落地。 |

编号依据为会话 `b167683f-627c-48e0-bdb8-462c1a92092c.jsonl:31740` 的派工表。三个分支的单元表均省略 U11-5 至 U11-7。osx/win S2 归 U11-1，Linux arm64 S3 接线归 U11-2，path 和 driveutil 分归 U11-3、U11-4。执行器选择表属 U11-5 的门输入，测量归 U11-8，证据分离另记 A2。devsvc 发布路径守卫随 U11-7 集成，冻结锁四入口见 `318b8c303`。

### v0.1.12 接续

- Linux arm64 资格入口迁回 `tests/lnx-arm64-native-ci.cx`，删除临时 tools 专用入口。保留当前密封路由和独立 S2 源探针的资格覆盖。交接依据见 `prd_mempalace.md:27`。
- 分别拆分 `clock-targets` 和 `source-bom`。用同候选的常规 55 秒资格窗验证新分片。窗口外的 67.820 秒、66.266 秒只作为拆分依据。
- 解冻后登记 `prepared-admission`，复用预编译 affected 材料；核对并补登仍未登记的 devsvc 批次。main 的 `devsvc-git-commit-local` 和 `devsvc-freeze-entries` 已由 `ecae87037` 登记，核对目标树继承状态后补缺。其余待登 ID 为 UNMEASURED。
- 落地 `measure-collect` 与其检查、相关 genall 批次和编译清单，按登记入口重跑，同步候选源提交、workflow head 和 tools_commit 的严格绑定证据。
- 五条 ratchet-raise 审批均到 `expires=0.1.12`。对照 `build/approvals.tsv:2` 至第 6 行逐项偿还，复核 `tests/aluiwidth.tsv` 的 armbase、armint 与 `tests/literal.tsv` 的 armbase、armint、x86-emit；未偿余额按审批门具名处置。
- 十条 `netregen-*-win-arm64` 预期失败均续到 `expires=0.1.12`。逐条复核原镜像指纹并重建缺失的反汇编证据，验证后再决定是否移除声明。证据入口为 `prd_mempalace.md:28` 与 v0.1.10 的 `release/evidence/0.1.10/expected-fail.tsv`。

### 既有红灯整改，每批独立成单元

下表为本次发布说明跟踪的 13 个批次。先定位并修复各批的实际合同，再复测并撤销已偿还的 prior 声明。旧断言、诊断或宿主环境差异分别取证。

| 批次 | 整改范围 |
| --- | --- |
| `unit-boundary` | 复核 255 和 256 单元帧的构建边界及拒绝。 |
| `bad-package` | 复核 footer 和 kernel 变异的具名拒绝。 |
| `cx-l0-sys-spawn` | 复核第二次 wait 的 errno 合同。 |
| `cx-l0-sys-net` | 复核 localhost 解析先决条件与宿主证据。 |
| `cx-model-lifetime` | 独立推导空槽数量并复核保留合同。 |
| `stream-e1-lex-tokens` | 复核 token 层的 ntokdom 基线。 |
| `stream-e1-lex-bytes` | 复核字节层的 ntokdom 基线。 |
| `stream-e1-lex-refusals` | 复核拒绝探针的 ntokdom 基线。 |
| `examples-smoke` | 用示例表达式推导 stdout 预期。 |
| `lower-fnreuse` | 复核差异分段计数预言。 |
| `unitobj` | 定位探针签名冲突和用例计数。 |
| `cx-deflate` | 更新陈旧源路径的独立检查。 |
| `nets` | 复核 net.parse 第 5 行的字段域大小。 |

证据入口为 `plans/v0.1.11-notes-known-issues.md`、正式预跑 `ledger.tsv`、`/tmp/devsvc-plan-refusal-JroPRE/prior-*.tsv` 和 `/tmp/unisacc-nets-admit.9xaKgU/final/`。缺少可归属原始对照的细项保持 UNMEASURED。

### v0.1.12 进展记录(cc,2026-11-29 12:20)

| 状态 | 单元 |
| --- | --- |
| 已在 main | A1(预跑池闭合拆分组)、A3(clock-targets 拆片)、A4(source-bom 拆片)、A5(prepared-admission 与 prepared-consumers 批)、C07(release-exec-p)、C14、C15、C16(stream-e1-lex 两批真 PASS)、C18(examples-smoke 预言)、C19(lower-fnreuse)、C20(unitobj)、C21(cx-deflate)、C25(注释)、C26(model-lifetime 两批)、C28 含后续(请求作用域后代清扫与驻留豁免)、H1(cxcc 工具) |
| 守门人通过,在版本分支待落(产品输入) | P2(前端双认,b0602b0b4 与 3353d55d8)、H2(bn.cx:199 未定义移位)、H2b(x25519.cx:33 负数左移,补丁待出) |
| 返工或进行中 | P1(工具双认:lint R4 源码锚返工,改行为入口)、C12、C13(proc 与回环检查)、C17(stream-e1-lex-refusals 收口)、P3(tools/pragma-respell.cx 与三仓私有预演) |
| 候选池 | 产品输入半边的宿主兼容补丁(fs.cx、cx-nested.h、cx-flat.h;六目标字节中性已实测 20 行 SAME)、U12-H3 宿主编译缺口 |

置换顺序不变:P1 加 P2 加 P3 就绪后,v0.1.12 公开并装根为入口,装根后首个 main 提交一次置换。教训入账:窗口交补丁前必须在私有 git 副本跑提交门的 lint 阶段(P1 被 R4 源码锚拦下一次);已有 manifest 的批次改覆盖文字要改 manifest 再 tables-gen,不手改覆盖表。



## v0.1.13 现状与 v0.1.14 类别裁定(2026-11-29 21:35,依据 cc 决定,agy-cage 起草)

### v0.1.13 已落 main

| 单元 | 提交 |
| --- | --- |
| U12-P3 第 1 部分(tools/pragma-respell.cx) | c11cc91ba |
| U12-P3 第 2 部分切片 1a、1b、2a、2b、4(生成器源一次过置换) | d3041487e、a433d4f9e、9a54a9279、b417a7aa0、83116edb4 |
| U12-P3 第 3、4 部分(第三个生成器切片与再生) | a478e7f23 |
| U13-N2(parse 词表 68 -> 69) | da6f32d44 |
| U13 评审集 1 安全子集(chain-ready-freeze-m3 拆两片等) | 2b322e005 |
| state-gen(emit_versions 按表定长,70 行实表) | 376c5a517 |
| U13-H1(cx --help 由单一选项表生成,双向检查) | e750df92b |
| nn 工具侧预备(tools/nn-oracle.cx,40 个 routespan 键,两项负控) | fe8b21749 |
| U13-G26 第 2 轮 A 与 B(注册表编译计划预查) | b3a670855 |

### v0.1.13 进行中

- P3 第 3 部分的旧拼写告警(cdx-b);之后才是 unisacc 全树置换,cx-pkgs 与 moltbaby 按各自窗口执行。
- G26 的 C 与 D 部分(cdx)。
- M1 记忆宫殿交换补丁 v2(守门人第 2 轮审查中;含 state-gen 的 Mermaid 模式)。
- U13-R1 旁路车道(不进候选键)。

### v0.1.14 只带一类:nn 切片迁移第一期

- 类别裁定(cc):v0.1.14 = nn 切片迁移第一期 = routespan + cxmn_tag(仅三态分类判定核)。证明工具为已落的 tools/nn-oracle.cx,按 abi 分派表扩展(routespan、modelnumber 两行)。
- 单元估算(agy-cage,plans 之外的 .work 文档为依据):routespan 1.5 单元(含 routespan.o 成为 chain root 与 stages.cx 四处调用点替换),cxmn_tag 1 单元(guest 加宿主包装,调用点 package_decode.cx:18),合计 2.5 单元。
- 与规则核对:一个候选只含一类大改。2.5 单元全部属同一类(nn 切片迁移,同一生成链与同一证明工具),低于 0.1.0 边界决定里的拆分阈值 6 单元;不并入其他 A 类改动。
- 前置:m26.o 与 modelnumber.o 的准入行仍为 UNMEASURED,S2 切换前必须各测一轮;cxmn_hex 当前源树内无调用方,不迁(迁了无收益);cxmn_budget 与 cxmn_number 留原生。
- 不进 v0.1.14:memlayout(估 2 单元,需先把判定核从算术拆出,改 layer-api 与 iface-hash),待第一期证据后作为同类第二期。

### v0.1.15 候选类:静态重复合并(U13-1/2)

- 首项为 SHA-256 四份副本合并(保留 cx/sys/sha.cx 的 sy_sha256_bytes;C 头副本属 C 基础实现不动)。自成一类产品输入变更,不与 nn 切片迁移同候选(cc 决定,2026-11-29)。
- 证据与补丁草稿:agy-cage 的 u14-sha256-merge-plan.md 与 u14-sha256-merge.patch(只覆盖两份低风险副本,未应用)。

### v0.1.14 工具侧待办(不占产品单元,不进候选键;cc 2026-11-29 决定,agy-cage 记)

- tools/posix-survey.cx 与 tools/asm-survey.cx:README 中 POSIX 调查(46 个探针、17/29)与内联 asm(4/17)的数字在树内没有可运行的测试工具,只有文字数字;两个工具(共享探针运行器,每探针用 gcc 与 unisacc 各编一次并逐字节比较 stdout 与返回码,带 check 与负控,55 秒分片)。估 2 单元(工具侧)。计划:.work/readme-remeasure-plan.md(agy-cage 工作文档)。
- nn-oracle 按 abi 分派表扩展(routespan、modelnumber 两行)也属工具侧,与产品单元分开记。

### v0.1.14 到 v0.1.16 版本槽(cc 决定 2026-11-29,agy-cage 记)

- v0.1.14 = nn 切片迁移第一期(routespan + cxmn_tag),不变。
- v0.1.15 = 一类:运行库链接与头文件缺陷。含 environ 守卫修复(只含 stdio.h 的程序读 extern char **environ 为 NULL;补丁与证据见 .work/u15-environ-guard.md)和未定义 extern 数据符号读 0 且无链接错误(UNDEF-LINK-RC0 只覆盖函数;设计见同文档)。
- v0.1.16 = 静态重复合并(U13-1/2),首项 SHA-256 四份副本合并。

## v0.1.14 Publication and v0.1.15/v0.1.16 Version Attribution (2026-11-30)

### v0.1.14 Publication Record

| Version | Status | APE | Strict Summary (total/PASS/XFAIL/UNKNOWN/FAIL) |
| --- | --- | --- | --- |
| v0.1.14 | published (Latest) | `6929841e` | `913/873/19/21/0` |

### Version Attribution Rows

| Item | Target Version | Notes |
| --- | --- | --- |
| Order 13 tier docs (`docs/cx/ext-package-tiers.md`, `docs/cx/ext-package-consumer-guide.md`) | v0.1.15 | Doc-only unit queued after U1-U4 |
| 清理旧外部编译器依赖及引用，分片 A 和 B | v0.1.16 | 从 v0.1.15 递延 |
| random-expr `gcc_cx`/`clang_cx` switch | v0.1.16 | Full cx-oracle switch deferred from v0.1.15 |

### 2026-11-30 v0.1.15 冻结范围与 v0.1.16 推迟项(cc 裁定)

依据:分段提交门栈经多轮复核仍有开口项,其 devsvc 负责窗口中途失去上下文,无法在 v0.1.15 冻结前落地;新批次提交受 60 秒限制,Order 10 提交 1 到 3 依赖该门。

| 项 | 版本 | 说明 |
| --- | --- | --- |
| v0.1.15 携带:SQLite/argx/wrapper/tsvx 离线钉住、扩展包分层文档、上一公开版 netregen、证据归档与 homepaths、发布说明预检、Order 10 仅选择器、pragma 迁移对账与 setup 计数、Order 5 子进程 rc 与 stderr | v0.1.15 | 已落库,tip `17784cde5`;M01-M37 钉在该提交重算,排除 13 个待定的 Order 10 路径 |
| Order 10 提交 1 到 3(release-post-b、release-exec-q、默认组切换与精简) | v0.1.16 | 等分段提交门栈;13 个路径停放在私有引用 refs/work/v0.1.15-order10-parked |
| Order 6 prerun 冲突域规划器 | v0.1.16 | 新增检查、模块与生成器须新登记;按小批次提交,在分段提交门之后 |
| 分段提交门栈(gaterec 模块、消费端、单元 3 与 4、清扫器、检查) | v0.1.16 | devsvc 工作归 cdx-devsvc;cdx 只做 unisacc.com 产品线 |
| 混合车道夹具、by-name 拒绝激活、根安装加固 | v0.1.16 | 自 v0.1.15 推迟 |
| 已过复核待落(v0.1.15 冻结后依序):U16-environ、切片 A v2、切片 B v2、Landlock v2、safe-v4、U5a v4、P2b-a1 v2 | v0.1.16 | 落地顺序见 v016-landing-order |
| 修改中:R1 v4、B1 与 B2 合并栈、P2b-a2、U5b 重叠、A v3、R2、R3 | v0.1.16 | 两轮封顶后按安全子集拆分交付 |
| U6(net.httpd 迁移,仅 httpd,四个传输叶与 chunked 由绑定的只读 r 提供)、U8(textx 映射切换) | v0.1.16 | 计划 v3 范围;U6 改 cxroot.tsv 必须重算基础 SID,原生内核上下文预期不漂移 |

### 2026-12-01 v0.1.15 公开后新增 v0.1.16 交付物(cc 裁定)

| 交付物 | 归属 | 状态与依赖 |
|---|---|---|
| devsvc push-owner-v2(42be692d)与 exact-parent-v3(df888af3)加夹具预算一行(74f44ced) | v0.1.16 | 两轮静态 PASS;落库前须真实编译、夹具运行与变异;按 V16-queue-index.md(a28a7a45)顺序与波次 |
| 端点固定与续期设计 v2(3bfc4711) | v0.1.16 | 设计已评审并修订;依赖 rearm-consume 通道与 freeze 表和锁 TTL 对齐的实现 |
| 门卫波次 W1 到 W5 手册(V16-gatekeeper-waves-runbook)与依赖图(5063b36a) | v0.1.16 | W5 等已发布 U6 OID 与可达 U8 textx 输入 |
| release-post 第 3 步前置备份清单写入模式 | v0.1.16 | 本版因缺清单在第 3 步被拒;须把 backup-evidence 写入模式列为 release-post 前置或在 execute 第 3 步创建 |
| 预跑 parallel-8 外层 58 秒窗口装箱、runnerprep 上限、预跑 STOP 告警 | v0.1.16 | W0160/W0162/W0169/W0219/W0227 超时 rc=124,根因未定位 |
| allowlist 到期取 max(冻结截止, 现在加 3 小时);chain-ready 的上一公开版登记检查;冻结感知 preflight;所有者 RE-ARM 动词;退役三条 win-arm64 allowlist 行;旧参考编译器材料退役 W3a | v0.1.16 | 见 v0.1.15 账本 |
| PRODUCT_MAP_QUERY independent-bytes-mismatch(根换 0.1.15 后 derive 唯一拒绝) | v0.1.16 优先 1 | cdx 隔离诊断中,会卡下一版 chain-ready |

### 2026-12-01 v0.1.16 已落库交付物归属(cc 记录,提交为 origin/v0.1.16 第一父链)

| 交付物 | 归属 | 提交 | 证据 |
|---|---|---|---|
| lane 守卫、裁定 C(lane 提交只带源码与事实清单,生成表延期到合并)、延期台账 | v0.1.16 | 8301a9a1e、4f65544dd | 合并输出 VERIFY_DEFERRED genall/derive PASS |
| archive-refs 豁免表、header idents、Slice B、no-tcc 门(findings=0 exempt=15)、W3a/W3b 收口 | v0.1.16 | 30d271ef5、812792b4a、4278d6f20 | check-no-tcc-cosmo、compiler-reference-audit PASS |
| P2b-a1 v2、environ v2、U1a/U1e/U5a v4 | v0.1.16 | ad66b8ac6、46c3d708e | U1a 8 断言、U1e CLI/环境两路 rc=0 |
| release-post 备份前置、预跑策略(allowlist 到期取 max、chain-ready 上一公开版登记) | v0.1.16 | 46d33ee32、285903cd9 | check-release-post、check-chain-ready |
| Landlock L0 v2(cx.sys 0.1.31) | v0.1.16 | ae2b1eff6 | l0-landlock 26/26 运行时断言 |
| 合并流程:lane-inputs 派生、批次资格分阶段与续跑、kit 准备重试、同步合并豁免、分阶段 derive 写入、磁盘前置 DISK_LOW(tools.cxlib 0.4.58) | v0.1.16 | f965e68bd、4b77f6638、54d6e7302、6d1f44bc7 | 各夹具红绿,真实合并读回 |
| 预跑装箱(近限批次独占窗口、通道上限、STOP 告警显性化) | v0.1.16 | ce10124d2、8c72970b6 | check-prerun-pack、check-prerun-alert、check-prerun-alert-surface |
| 冻结感知预检、重新授权动词、allowlist 版本守卫 | v0.1.16 | 4e4306403 | 5/0、9/0、5/0,各自变异红 |
| doc-links 派生覆盖、chain-ready negfix 与核心预算拆分 | v0.1.16 | 118e6ddd7、1334fccbd、28ed8d673 | 核心 87/87、58/58、16/16 各自在 55 秒内 |
| v0.1.17 有状态 guest 准备材料(计划、I3 向量、原生预言、I3 原生子集) | v0.1.17 准备,随 v0.1.16 线合入 | c3d2fb262 | CHECK_TAPELINK_I3_NATIVE 2/0,预言四变异红 |
| 发布缓存保留工具(dry-run 默认,不做实删) | v0.1.16 | 7a17fccd6 | 夹具 10/0,三条真实 dry-run rc=0 |
| 在途:cc3 产品全景换根刷新、cdx-b 快照映射、cdx-c 冻结就绪报告、cdx sy_rename errno、cdx-devsvc lane-cxlib-api 与 U2/U3 | v0.1.16 | - | 见 plans/v01x-units.md |

### 2026-12-01 第二批 v0.1.16 落库归属(cc 记录)

| 交付物 | 归属 | 提交 | 证据 |
|---|---|---|---|
| 预跑预热阶段、预跑窗口负载证据 | v0.1.16 | 0e67591cf、7591ed564 | 冷 21.9 秒热 1.0 秒;负载起止记录夹具 2/0 |
| 产品全景换根刷新:动词、安装接线、split 回滚刷新 | v0.1.16 | 6e6245107、1e6acae3a、317b7ea4b | 夹具红绿,无新调用的变异红 |
| chain-ready 混合车道夹具、sy_rename errno 保留 | v0.1.16 | 60bc8da79、53516d138 | 夹具 5/5;Linux 181/181 |
| lane 车道:cxlib 接口随合并升版、tools-compile 冷见证、延期持久台账、名册门 | v0.1.16 | 676f82349、64a07fc72、283f3704c、79f63fc9c | 各自夹具与变异;延期 unverified_landed=0 |
| 缓存保留第二至四片、换根快照对账、派生查询根键测量 | v0.1.16 | 10a3932ad、06d06038f、03e4214b7、2994a735d | 夹具 17/0、24/0、27/0;旧缓存键字节一致的实测 |
| check-prerun-run 拆批、整列车磁盘估算、冻结磁盘列与看板接线 | v0.1.16 | c0773e0b6、2bbbb6d48、c21a3493c、e449fb81a | 冷 38.7 秒;7 断言、11 断言;看板 35.9 秒 |
| 工作树治理:每个代理至多一棵非版本工作树 | v0.1.16 | 在途 | 清理合并且干净的 lane 工作树 17 棵 |

### 2026-12-01 v0.1.16 产品项范围裁定(cc 采纳 fable 调研)

| 项 | 裁定 | 依据 |
|---|---|---|
| R1 v4、R2、R3 | 已落库(f6f1a3bb2、4278d6f20),上文"修改中"一行已过时 | git log 第一父链 |
| A v3 | A3-2、A3-3 已落(52a7df1e5、009e49ba2);A3-1 必进 v0.1.16(单元 V16-A3-1-purge-landing) | 红绿证据 /tmp/cdx-work/v016-purge-landing.YLQtgy/a3-1-*.out,不依赖其它项 |
| U5b、P2b-a2、U6、U8、W5、A-include、B1/B2 | 顺延 v0.1.17,名册行为 V17-*(U6 等已发布 OID,U8 等 cx-pkgs 的 textx 输入,W5 等二者与 U5b) | 补丁原件已丢,须重做或重生 layer-api;W5 前置三项均不存在,放进本版只会拖长冻结 |

### 2026-12-01 v0.1.16 第三批落库归属

版本第一父链从 `867325d45` 到 `1a1619872`，两端均计入。车道开发属主按源码提交的 `X-Unisacc-Window` 记录。合入回执中的验证结论只适用于该行标明的树和门。

| 交付物 | 属主 | 版本提交与车道提交 | 证据 |
| --- | --- | --- | --- |
| 清理执行回执区分隔离未完成与事后复查失败 | cdx-b | 合入 `867325d45`，源码 `0abd5b1da` | `seq-v_cdx-b.txt:27,31` 为 derive `PASS`（树 `7a28d681`，`cleared=1`）及 `GIT_MERGE rc=0`。隔离回执 `isolated-layout.log:55` 为 `BATCH_RUN id=release-cache-retain status=PASS rc=0 assertions=41`。 |
| 摘除迁移准入表的旧派生策略行 | cdx-devsvc 补丁，cc 整合 | `15a689c16` | 提交说明点名 `migration-admission-table` 的权重、输入映射和策略行，`pol2.out:1-2` 记录 `COMMITTED` 与 `GIT_PUSH rc=0`。 |
| 冻结门与开发服务切换 Markdown 名册 | cdx-devsvc | 合入 `f42817e8b`，源码 `bc3f02b28` | 提交说明记录冻结门与开发服务读者切换，`seq51.out:5-6` 记录该版本合入和推送均为 `rc=0`。 |
| 版本门兼容 w 属主车道与两代工作树锚点 | cdx-devsvc | 合入 `6f79294fc`，源码 `10c5cfce3` | `seq-v_cdx-devsvc.txt:23,30,34` 记录 genall `CLEAN`、derive `PASS`（树 `64e04713`，`cleared=1`）及 `GIT_MERGE rc=0`。 |
| 预跑磁盘采样进程生命周期及独立检查 | cc3 | 合入 `1f2afa3a6`，源码 `8b0f24f59`、`449a6d90c` | 源码提交说明记录磁盘样本共用预算、有界回收和父进程退出后的看门狗。 `seq-v_cc3.txt:86,100,110` 记录生命周期检查 `PASS`（10023 ms）、父进程检查 `PASS`（9486 ms）及 `GIT_MERGE rc=0`。 |
| 两份历史豁免表和退役看板夹具切换 Markdown | cdx | 合入 `c231787cd`，源码 `eb15ce15f`、`fd87907ad` | 两条源码提交说明分别记录历史表和看板夹具迁移，`seq54.out:5-6` 记录该版本合入和推送均为 `rc=0`。 |
| 版本树文档与退役表检查切换读者路径 | cdx-c | 合入 `f1bccb077`，源码 `adfebf012` | 提交回执 `250104304-911091` 记录 29 路径。 `seq-v_cdx-c.txt:31,33,37` 记录 genall、derive 在同一树 `bb2f4ff4` 上各 `PASS cleared=1`，以及 `GIT_MERGE rc=0`。 |
| 名册将车道工具登记标记为完成 | cc | `262f25282` | 提交说明将 `lane-toolsreg` 标记为 `DONE`，并指明源码证据 `8b0f24f59` 和版本合入 `1f2afa3a6`。 |
| 版本树删除 21 份旧计划 TSV | cc | `bf8d560ee` | 提交说明记录删除 21 份旧表，读者切换到 Markdown 与 `exec/facts/nn-migration-baseline/`。 `del21.out:40` 确认提交，`push.out:2` 记录 `GIT_PUSH rc=0`。 |
| 按冻结树历史核销派生延期并固定真实祖先图 | cdx | 合入 `93ac1a60f`，源码 `e9d35ebd0`、`10967ea11` | 两条源码提交说明给出冻结树历史与真实 Git 祖先图。 `seq-v_cdx.txt:27,29,33` 记录 genall `CLEAN`、derive `PASS`（树 `b1bc5d18`，`cleared=2`）及 `GIT_MERGE rc=0`。 |
| 登记 V17 车道清单字段校验补落项 | cc 登记，cdx-devsvc 执行 | `1a1619872` | 提交说明点名 `V17-lane-manifest-shape-gate`。 `r27.out:10-11` 记录名册提交及推送成功。 |

#### V17 补落单元

`V17-lane-manifest-shape-gate` 归 cdx-devsvc，车道 `w/cdx-devsvc`，状态 `QUEUED`。名册的 `waits_on` 为 `v0.1.16 published`，沿用 `1a1619872` 已登记的单元。旧 derive 键 `9e1405e1309c` 和 genall 键 `56ecaf7261dd` 共用这一个单元。

接口为 `tools/tables-gen.cx --shape --index` 使用 `tools/cxlib/testplan.cx` 的正式登记字段约束。验收在 `tools/check-precommit-derive.cx` 增加暂存清单回归，要求字段数与枚举都正确但预算为 `0` 的行在生成投影前被具名拒绝，并核对材料、入口和预期标记约束及合法行在两条入口的判定一致。

## v0.1.19 工作单元(cc 2026-12-03)

| id | 版 | 目标 | 窗口 | 现在可开 |
|---|---|---|---|---|
| U19-P1 | 19 | 纯单元开发模式加标记(依赖:接口,单元边界与标记字节约定;证据 ~/.cache/unisacc/helpers-try/plainproof/verdict_multi_nocache.txt,mixlink-out/) | 待派 | 是 |
| U19-P2 | 19 | devsvc 快构建,8 命令关缓存各 20 次逐字节一致(依赖:接口,devsvc 命令面;证据 plainproof/verdict_devsvc_nocache.txt) | 待派 | 是 |
| U19-P3 | 19 | affected 提速,叶体 0.33-0.37 s、接口 8.6 s(依赖:数据,单元依赖与身份表;证据 plainproof/timing_nocache.log) | 待派 | 是 |
| U19-P4 | 19 | 普通 -c 目标文件的 7 参数以上与可变参数修复(依赖:接口,调用约定;证据 ~/.cache/unisacc/helpers-try/arg6/) | 待派 | 是 |
| U19-P5 | 19 | kit 阶段目录清理(依赖:数据,阶段产物清单;证据 待补,UNMEASURED) | 待派 | 否,证据未测,先测后开 |
| U19-P6 | 19 | 根编译耗时,实测 4.5-4.75 s(依赖:数据,根单元身份;证据 plainproof/timing_nocache.log) | 待派 | 是 |

## v0.1.20 执行臂 tier0 实测(2026-12-04,lnx/x86_64)

三方对照(已装 0.1.19,中位 ms):

| 场景 | 态 | cx | bun | python |
|---|---|---|---|---|
| hello | 冷 | 259 | 11.4 | 49 |
| hello | 改源 | 233 | 11.3 | 15 |
| hello | 热 | 11.7 | 11.3 | 16 |
| 计算 | 冷 | 376 | 46 | 834 |
| 计算 | 热 | 123 | 46 | 793 |
| 中等 300 函数 | 冷 | 783 | 21 | 64 |
| 中等 300 函数 | 改源 | 764 | 21 | 37 |
| 中等 300 函数 | 热 | 13.4 | 15 | 38 |

hello 首跑分相(ms):

| 相位 | 约值 | 细分 |
|---|---|---|
| 推理 | 153 | e2 56、e3 41、lower 27 |
| 装载 | 47 | 解码加建表 37、校验 8 |
| 覆盖外 | 31 | 读容器 10、APE 外壳 5、尾部 exec 5.4、缓存写 5.3 |
| 每多一个函数 | 约 0.4 | - |

当前实测(执行臂 tier0,2026-12-04 更新;上方三方表为已装 0.1.19 基线,不随执行臂改):

| 项 | 实测 |
|---|---|
| hello 热 | 37 ms(含约 27 ms 宿主两级启动) |
| hello 冷 | 2512 ms(执行臂自身被冷编译,计划编入产品驱动 P4 消除) |
| 同场 bun、python | 36、37 ms(负载污染,需 runbench 复测后才可对比) |
| 300 函数发码 | 最小值约 10 ms(三次取最小,阈值 12) |
| 启动热路径 | 约 9.3 ms(可省 stat 外部进程等约 5 ms,随慢车道) |
| 基础库对象映射绑定 | 2.1 ms(96 个导出) |
| 计算子集净计算比 gcc -O0 | 慢约 3 倍(热态 169 对原路径 149) |

进展:

| 项 | 状态 |
|---|---|
| 预处理对拍 | 604 根 diff 0(597 same,7 白名单拒绝) |
| 结构布局对拍 | 829/829 |
| 已入库 | 闭包编译、结构体/联合/枚举/typedef、真实 C 大小、类型表、ctx/x64/lex/type 拆模块(提交 942b8cdf3、d0e19fd06 等) |

tools 根合格率普查(取代旧 1638 根 0 合格数字):1648 个根合格 0,只差一类的 390(include 189、语法 70、被调未定义 47、未声明 33、声明 32);全量排行前列:syntax expected '(' 924、数组常量长度 675、超 6 参数 620、do 503。

devsvc:tool-index 热态 680 降到 142 ms(ebc57a4c2,在 main 7691da09 之前);受影响批次一条命令可并行跑多批;提交档选批 81 降到 45。

已知原编译器缺陷:赋值表达式值未截断、二维数组成员指针差(补丁待慢车道整链)。

下一步:errno 共享、do-while、多参数、常量数组、include 处理、P4 编入驱动。

裁定:

| 项 | 内容 |
|---|---|
| 编译范围 | 执行臂编基础库之上全闭包,基础库唯一预编 |
| 预处理 | 自写 |
| 本版目标 | 合格率不低于 40%,devsvc-core 首跑不超过 200 ms |
| 未达标处置 | 带开关 CX_TIER0=1 默认关发布,说明如实写 |

v0.2 backlog:tape 容器流式化四项(依据 ~/repos/moltbaby/docs/tape-streaming-review.md):

| 序号 | 项 |
|---|---|
| 1 | SHA 移到 trailer |
| 2 | chunk 化带前序链摘要 |
| 3 | 写端目录槽 pwrite 回填 |
| 4 | decode 直接喂 tape_exec 游标 |

未测项:UNMEASURED(执行臂跨平台、非计算子集的净计算比、合格率提升后的 devsvc-core 首跑)。

## 六切片 NN 化收口路线

本段记版本目标和验收门，不替代 `build/version-seq.tsv` 的发布状态。当前旧候选不能充当后续候选的资格证据。

| 版本 | 工作范围 | 验收与停止点 |
|---|---|---|
| v0.2.17 | 收完剩余前置，验证 Windows 缓存和单飞，固定六切片 S3 基线。 | 完整 `chain-ready` 返回 `READY yes` 后才起一条整链。同一冻结候选须通过三代不动点、108/108 S3、六个原生宿主和原生 CI 六格 42/42；Windows arm64 取最终已填版本槽实件，校验下载路由与摘要。达标后按发布流程公开；任何红项停在本阶段。 |
| v0.2.18 | 跨宿主原生解阻：固定包与启动、Windows 缓存和 ARM64 数据栈、默认目标与六目标预定义宏、Darwin 分对象链接与自容器定位。`tapelink`、`modeldecode` 后续提速及 POSIX TZ、ENOTDIR、`readlinkat` 维护转入 v0.2.19，分别验收。 | 同一候选通过三代不动点、六宿主原生矩阵及本版计划的专项探针。守每目标字节等价和原 40/45 秒、100M 步门；不降 S3、不删断言、不缩覆盖。 |
| v0.2.19 起 | 按六宿主逐项量化静态翻译加速表和 S3 guest 胶水的占用，再按需外置或继续 NN 化。确认不能迁出的宿主机制再用内联汇编缩体积、降执行成本。 | 先以数百 KB、再以数十 KB 的宿主壳为目标。逐片记录本体与外置物料字节，另报发行总字节及冷暖性能；每一批保留原生验收和语义对拍。不得以文件外移冒充发行净减。 |

每版本只用一条 `v<版本>` 开发分支。以当前输入实跑的完整 `chain-ready` 决定能否起链，不沿用旧绿证。六个原生宿主与六个发射目标分开记；cx 收件复核、合并与公开分别过门，不随 unisacc 发布自动发生。
