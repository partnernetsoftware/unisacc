# U14-2 route 与 modelnumber 验收

(1) 入口。按 I4 冻结的实际 ABI、max_ret、budget、refuse_tag 与事实表构造两份切片。x86_64 对同一份切片及同一份请求分别调用便携执行器和汇编执行器，第三臂调用 cx/driver/route.cx 或 cx/runtime/model_number.cx 的真实原生函数。用值或字节比对原生，不跨臂比较指针。输出包括客体返回、执行状态、实际步数、输出窗和原生输出。两执行器步数相等且大于零。发布预算不因验收压力测试而抬高。

(2) 金值。route 的 warn-multi-object-negative-opt 用 lnx/x86_64、mode=5、nsources=2、warnings=1、level=-2，期待 lnx/x86_64/warn/multi/object/O-2 与 NUL。增补 link 目标不等、目标输出容量少一字节和保留调用方输出的拒绝。modelnumber 的 zigzag-minus-one 用 01，期待 rc=0、cursor=1、value=-1。增加非规范 80 00，期待 rc=3、cursor=2、value 仍为 777。补文本 INT64_MIN 和溢出、二进制截断及第十字节超限。

(3) true-null-length-4 用真实空指针、长度 4。runner 保留 null 身份，禁止复制为零填充或合法 guest 地址后再传入。route 原生 cxt_text 空目标返回 5，输出不动；modelnumber 原生 cxmn_number 返回 8，cursor=2、value=777 保持。若运行时拒绝在 guest 边界之前发生，记录对应状态及具名拒绝，并证明没有以有效对象执行。

(4) zcap-last-valid 与 zcap-first-invalid。对 I4 的有界字符串字段，构造 NUL 在相对字符串起点 ZCAP-1 与 ZCAP 的两个用例，明确区分整个请求长度和字段偏移。后者为 ZCAP+1 变异的红例，必须用同样长度与可读字节让变异跨界后确实改变可观察结果。modelnumber 的带长度解析保留原生语义；ZCAP 是 guest 封装的界，不借此缩减原生数值解析。每个故障变异单独执行，rc=1 且唯一具名 FAIL；构造失败、超时、错误 fixture 均不得算击杀。

(5) BSS 窗。从切片头和执行布局推导对齐的 BSS 起止和输入窗，校验范围后逐字节比较。仅屏蔽由 ABI 显式登记的可移植宿主指针槽，不能照搬 path 的绝对偏移。bss-byte-flip 只在真正 BSS 内翻一个未屏蔽字节，两臂其余证据相同，确保不比较 BSS 的变异立即红。并核数据窗、输入只读窗与输出窗。拒绝路径保留适用的原生出参。

(6) 双方接线。tools/check-route-modelnumber-s2.cx -- --acceptance UNIT 在本机真实跑完上述用例，输出逐用例唯一的 I4_PASS 行、原生空指针 I4_GOLD 行及三个具名变异 I4_MUTATION_RED 行。字段的准确格式由 tests/check-u14-route-modelnumber-acceptance.cx 校验。失败定位写 unit、fixture、arm、预期值、实测值。该入口禁止把 fixture 或已存日志直接作为结果打印。

(7) 消费者遍历。事实表与生成路由、guest ABI 编解码、两执行器和原生调用者、独立边界检查、fixture 与变异执行、批次登记。跟踪 src/driveroute.cx 与 cx/driver/route.cx，及 cx/runtime/model_number.cx 引用方的原生分支保留。检查用 sh ./unisacc.com tests/check-u14-route-modelnumber-acceptance.cx --。
