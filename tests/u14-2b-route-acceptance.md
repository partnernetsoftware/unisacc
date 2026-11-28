# U14-2b route 对象与决策验收

(1) 固定原生 oracle 为 cx/driver/route.cx 的 cxt_object、cxt_decide、cxt_text。执行 sh ./unisacc.com tests/check-u14-2b-route-acceptance.cx -- --native 可独立跑 14 个原生断言。测试检查 rc、准确诊断、所有出参与其默认写入时机。cxt_object 的非零开关须归一化，空输出名不同于无输出名，x.s 与 x.S 有不同结果，外目标汇编拒绝优先于对象拒绝，缺出参更早。cxt_decide 的运行目标不符优先于多源，保留 restart/deponly 的区别。借用目标比较本地字节，额外记录选中的输入来源而非比较跨执行器地址。

(2) cxt_object 和 cxt_decide 在拒绝时保持所有结果域及 route 窗。cxt_text 的 rc 1 和 rc 5 保持整个 route 窗逐字节不变，包括首字节和容量以外哨兵，why 仍可按原生容量截断并写 NUL。区分诊断窗和 route 窗，不能以 route[0]=0 代替不写。布局失败不触及任何输出，业务拒绝只写合同允许的 rc 和 why。

(3) 使用作者修正后的 ROUTEABI 布局，冻结字段表后接入 runner。964f6504f 中 target 从偏移 28 写入，而结果元数据从 32 开始，验收不采用该旧布局。用填入不同非零字节的请求头、字符串、结果、why、route 和前后哨兵断言互不重叠。终止 NUL 本身须在输入范围内；测试紧邻结尾、短请求与缺终止符。单独对比 BSS 窗，只有 ABI 明列的宿主指针槽可屏蔽。

(4) 按修正布局对同一切片跑 portable、asm 与真实原生函数，确认步骤为正且两臂相同。tools/check-route-modelnumber-s2.cx -- --acceptance route-object-decide 输出每个具名 fixture 一条 ROUTE_PASS、fixture、executors=portable,asm、oracle=native 的 TAB 行。未接线保持 UNMEASURED。布局拒绝比较两臂及独立范围判据，原生只对可解码的请求比较业务结果。

(5) 四个私有变异分别改变 object 错误优先级、decide 错误优先级、拒绝时写 route 首字节，以及恢复请求与结果重叠，须 rc=1 且各有唯一具名拒绝。上游归纳为 ROUTE_MUTATION_RED 与相应 fixture。构造无效或超时不算变异击杀。遍历 wire 编解码、三原生入口、两个执行器、拒绝窗与批次证据消费者。
