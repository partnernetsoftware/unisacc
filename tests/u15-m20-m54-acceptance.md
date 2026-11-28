# U15-1 m20 与 m54 验收

(1) 两客体按 I4 实际 ABI、max_ret、budget、refuse_tag 和事实表构造。x86_64 上同一切片与请求，分别运行 portable 和 asm，调用真实原生 m20 tapeshape、m54 cellname 取第三臂。比较返回状态、非零且相等的步数、输入只读窗、输出值与字节、BSS 窗。字符串指针转换为字符串字节比较。未运行目标逐一写明。

(2) m20 的 opcode-0-imm-ri 对照 imm 与 ri，opcode-71-fsqrt32-rr 对照 fsqrt32 与 rr。opcode-72-refused 和 opcode-negative 的原生返回均为空。全 72 个 opcode 附带遍历 name 和 shape，与 exec/facts/tape-shape.tsv 核对。m54 的 cell-0-linux-x64 与 cell-5-win-arm64 分别核 lnx/x86_64、win/arm64，cell-6-output-unchanged 要求 rc=2，原出参保持，cell-null-output-rc4 要求 rc=4。遍历全部六个 cell 和 count=6，与 exec/facts/pp-targets.tsv 对应。

(3) true-null-length-4 是来宾入口的真实空输入和正长度，不用可读零缓冲冒充。保持输出未写，拒绝行须带实际拒绝原因。两原生接口都没有调用方输入的 z-string，因此不为原生函数制造 ZCAP 语义。wire-length-plus-one 用实际 I4 接线的最大合法载荷，先通过边界，再给同一请求多一个可读字节并声明该更大长度，要求拒绝且无部分输出。若封装确有 z-string 字段，则同批另外验 NUL 在 ZCAP-1 和 ZCAP，后者击杀 ZCAP+1。

(4) 从真实切片计算 BSS 边界，仅排除 ABI 明列的宿主指针槽。bss-byte-flip 在其内翻一个未屏蔽字节，击杀 skip-bss。upper-bound-plus-one 分别由 opcode-72-refused 与 cell-6-output-unchanged 击杀，测试夹具须能观察扩界，不能靠越界崩溃。true-null-length-4 击杀 null-as-empty，wire-length-plus-one 击杀 wire-cap-plus-one。每个变异单跑，必须返回 1 并带唯一具名失败，超时或构造失败不计。组装切片前不改共享源。

(5) 接合 tools/check-m20-m54-s2.cx -- --acceptance UNIT，实际执行后由 tests/check-u15-m20-m54-acceptance.cx 校验逐用例唯一 I4_PASS 和具名 I4_MUTATION_RED。测试调用 sh ./unisacc.com tests/check-u15-m20-m54-acceptance.cx --。遍历生成表与消费路径，包括 tapegate/tapebin、stream 子命令、原生入口、guest 封装、两执行器、批次登记和证据读回。
