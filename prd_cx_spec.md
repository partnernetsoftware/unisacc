# prd_cx_spec.md -- cx 使用规范(给 agent 与开发者)

本文件是「用 unisacc + cx 写工具和脚本」的权威入口:读完即可动手,不必再翻散落文档。结构、规模与路线仍在 [prd_cx.md](prd_cx.md);条款原文在 [cx/spec.md](cx/spec.md);逐函数表在 `build/std-surface.tsv` 与 [docs/cx/api/](docs/cx/api/README.md)。

取证口径:2026-11-14,仓根 `unisacc.com`,lnx/x86_64 本机。凡写「实测」的命令都在 `$CLAUDE_JOB_DIR/tmp/cxspec` 下跑过,末行输出照录;没跑的标 UNVERIFIED。osx/win 行为本文一律未测,以表内单元格为准。

## 1 定位

- cx 是 C99 加模块指令的方言:源文件后缀 `.cx`,函数体就是 C99,多出的只有 `#pragma cx module / use / dock` 三种指令行(cx/spec.md CX-G-1;未知指令被拒绝,实测 `unknown unisa pragma frob`,rc=1)。
- 不需要构建系统:`unisacc.com` 读 `.cx`,沿 `use` 找到所有模块,编译并直接运行。写法像脚本,产物是原生代码。
- 所有权与边界目前是运行期检查(句柄、带界接口),不是编译期借用检查,不得宣称内存安全(prd_cx.md 0.1 非目标)。
- 什么时候用 cx:仓内一切工具、检查、一次性分析脚本、子代理取证脚本、构造与调度逻辑。入库与否都用 cx。
- 什么时候才用别的:`git`、`gh`、`mux`、`df` 等只读或版本控制命令直接用;shell 只作薄入口(一行调用),不承载算法;不新增 Python、bun、node 脚本。cx 缺能力时按第 5.2 节登记缺口,不退回 Python。

## 2 怎么运行

以下命令均实测(`T=$CLAUDE_JOB_DIR/tmp/cxspec`,从仓根执行):

| 用途 | 命令 | 输出末行 |
|---|---|---|
| 直接运行(默认即 -run) | `sh ./unisacc.com $T/ex1.cx -- $T/in.tsv n` | `rows=3 sum=12` |
| 落盘成可执行文件 | `sh ./unisacc.com $T/ex1.cx -o $T/ex1.bin` 然后 `$T/ex1.bin $T/in.tsv n` | `rows=3 sum=12` |
| 只编单元对象 | `sh ./unisacc.com -c -funit $T/ex1.cx -o $T/ex1.o` | rc=0,产物 266400 字节 |
| 看模块依赖计划 | `./unisacc.com -cx-plan $T/ex3.cx` | 逐行 `序号 路径 cx.h 接口头...` |
| 测试清单 | `sh ./unisacc.com tests/run.cx -- --list` | `PLAN metadata_valid=1 batches=1085 ...` |
| 改动影响哪些批次 | `sh ./unisacc.com tools/affected.cx -- --files ext/tsvx/read.cx --list-only` | `AFFECTED_SUMMARY changed=1 batches=1 scanned=1067` |
| 查调用点 | `sh ./unisacc.com tools/refactor.cx -- sites tv_col tools/check-tsvx-read.cx` | `tools/check-tsvx-read.cx:54 tv_col(0, "id", 2)` |
| 归档引用检查 | `sh ./unisacc.com tools/check-archive-refs.cx` | `ARCHIVE_REFS rows=157 live_references=3 failed=0` |

- `--` 之后是传给脚本 `main` 的参数。**程序自己的参数必须放在 `--` 之后**,否则像 `cx file.cx -o OUT` 会把 `-o` 解析为编译器输出目标,程序本身收不到该参数且退出码 0 静默产出 ELF(甚至覆盖已有 `OUT`)。日常不要先落盘再运行;落盘只用于格式、链接、平台、自举验证。
- `run-cache` 键在 `argv` 的 `--` 处截断(`cx/runtime/rcident.cx:187-191`):执行 `cx unit.cx -- A B` 时 `--` 之后的业务参数不进缓存键,热启动约 7 ms;若漏写 `--`,每个新 `argv` 都会改变缓存键并触发完整重编译(约 4.5 秒)。传参运行 `.cx` 脚本时务必带 `--`。
- 受影响批次实跑:`tools/affected.cx -- --files F... --run [-j N]`(头注;本文只实测了 `--list-only`)。
- 每条命令及其子进程上限 60 秒;超时用 `timeout 60` 包住。

## 3 模块系统与语言要点

<!-- GENERATED from build/claims/modsys.tsv by tools/gen-modsys-spec.cx --write; do not edit by hand -->

| ID | 类别 | 规格声明 | 状态 | 用例 | 属主 |
|---|---|---|---|---|---|
| MS01 | pragma | #pragma cx module PATH [prefix NAME] (default prefix = last segment of PATH) | PLANNED | M01,M37 | agy1 |
| MS02 | pragma | #pragma cx use PATH [as ALIAS] [(ITEM as LOCAL, ...)] | PLANNED | M01,M33,M34,M40 | agy1 |
| MS03 | pragma | #pragma cx pub NAME, ... (public items must start with <prefix>_) | PLANNED | M01,M27,M41 | agy1 |
| MS04 | pragma | #pragma cx pub use PATH (re-export target module pub surface) | PLANNED | M35,M12,M13 | agy1 |
| MS05 | pragma | #pragma cx pub_pkg NAME, ... (package-internal visibility only) | PLANNED | M04,M05,M43 | agy1 |
| MS06 | pragma | #pragma cx extern_c NAME, ... (C ABI symbol exempt from prefix rule) | PLANNED | M38,M28 | agy1 |
| MS07 | pragma | All #pragma cx directives must appear before the first C declaration and outside #if/#ifdef | PLANNED | M20,M21,M22 | agy1 |
| MS08 | linkage | Non-pub file-scope items receive static pre-declarations in UNIT.cxi.h (C99 6.2.2 internal linkage) | PLANNED | M02,M03,M39,M44,M45 | agy1 |
| MS09 | alias | Item alias (ITEM as LOCAL) emits caller-only __asm__("ITEM") prototype in UNIT.cxi.h | PLANNED | M33,M40 | agy1 |
| MS10 | prelude | Declared prelude = text.fmt ONLY (1 module, carries cx_fmt); cx_read/cx_write -> use sys.fs; cx_sha256_hex -> use sys.sha; cx_runv_timeout -> use sys.proc | PLANNED | M17 | agy1 |
| MS11 | transitivity | Module dependencies are non-transitive; only pub use re-exports pub items | PLANNED | M35,M36 | agy1 |
| MS12 | prefix | Effective module prefix must be unique across the entire link set | PLANNED | M29,M42 | agy1 |
| MS13 | legacy | Abolished legacy forms: use M::sym, #pragma cx export, #pragma unisa, unbound legacy globals -> CXM-E107 | PLANNED | M14,M15,M16,M17 | agy1 |
| MS14 | diag | CXM-E101: reference to non-pub item (including cross-package pub_pkg or opaque struct field) | PLANNED | M03,M05,M06,M36,M39,M43,M44 | agy1 |
| MS15 | diag | CXM-E102: module or explicitly imported item does not exist | PLANNED | M07,M08 | agy1 |
| MS16 | diag | CXM-E103: two use directives bind the same local name | PLANNED | M09 | agy1 |
| MS17 | diag | CXM-E104: use directive binds names none of which are referenced | PLANNED | M10 | agy1 |
| MS18 | diag | CXM-E105: unit top-level identifier clashes with imported binding name | PLANNED | M11 | agy1 |
| MS19 | diag | CXM-E106: pub use cycle or self re-export | PLANNED | M12,M13 | agy1 |
| MS20 | diag | CXM-E107: abolished legacy syntax or unbound legacy global | PLANNED | M14,M15,M16,M17 | agy1 |
| MS21 | diag | CXM-E108: bound name referenced inside macro body | PLANNED | M18,M30 | agy1 |
| MS22 | diag | CXM-E109: pragma syntax error or invalid position (after decl or inside #ifdef) | PLANNED | M20,M21,M22 | agy1 |
| MS23 | diag | CXM-E110: invalid pub list (undefined, static, duplicate, global object, or missing prefix) | PLANNED | M23,M24,M25,M26,M27,M41 | agy1 |
| MS24 | diag | CXM-E111: duplicate extern_c symbol or duplicate effective module prefix across link set | PLANNED | M28,M29,M42 | agy1 |
| MS25 | diag | CXM-E112: direct or transitive module use cycle | PLANNED | M31,M32 | agy1 |
| MS26 | artifact | Per-unit outputs: UNIT.cxi.h (private static pre-decls + caller prototypes) and UNIT.cxi.tsv (kind local module item vis symbol line) | PLANNED | M01,M02,M33 | agy1 |

## 4 标准库速查

函数名全部取自 `build/layer-api/*.tsv`,第 9 节列出核对结果。「use」列是要写的模块名;签名与错误合同看「页」列对应的 `docs/cx/api/<页>.md`(生成物,勿手改)。

### 4.1 文件与路径

| 函数 | use | 一行用法 | 页 |
|---|---|---|---|
| `sy_read_file` | sys.fs | `sy_read_file(path, &buf, &n, max)` 整读,成功返回 0,用完 `mm_free(buf)` | cx.os |
| `sy_write_file`、`sy_write_atomic` | sys.fs | `sy_write_atomic(path, buf, n, 0644)` 临时文件加改名发布 | cx.os |
| `sy_exists`、`sy_stat`、`sy_file_size` | sys.fs、os.osx | 存在性只把 ENOENT 当不存在,其余错误要报告 | cx.os |
| `sy_mkdir_all`、`sy_rename`、`sy_unlink` | sys.fs | 返回 0 或 `-errno` | cx.os |
| `sy_dir_open`、`sy_dir_next`、`sy_dir_close` | sys.posix | `sy_dir_t d; sy_dir_open(&d, path); while (sy_dir_next(&d) == 1) 用 d.name` | cx.os |
| `sy_open_read`、`sy_read`、`sy_write_all`、`sy_close` | sys.fs | 需要 fd 级读写时用 | cx.os |
| `sy_mkstemp`、`sy_abspath`、`sy_realpath`、`sy_cwd` | os.osx、sys.fs、sys.env | `sy_mkstemp(dir, prefix, path, cap)` 返回 fd | cx.os |
| `pt_join`、`pt_dirname`、`pt_basename`、`pt_ext`、`pt_normalize` | path.path | `pt_join(dst, cap, a, b)`;取段的函数给出 `off`、`len`,不分配 | cx.path |
| `xs_reader_fd`、`xs_read_line` | stream.rw | 大文件逐行读,不整读入内存 | cx.stream |

### 4.2 进程与管道

| 函数 | use | 一行用法 | 页 |
|---|---|---|---|
| `sy_spawn_init`、`sy_proc_run` | sys.proc | 填 `sy_spawn_t`(argv、cwd、`deadline_ms`、`pgroup`),同步跑完得 `sy_exit_t` | cx.os |
| `sy_proc_spawn`、`sy_proc_wait`、`sy_proc_try_wait`、`sy_proc_kill` | sys.proc | 异步起子进程,轮询或等待 | cx.os |
| `sy_exit_code` | sys.proc | 归一退出码:超时 124,被信号杀 128 加信号号 | cx.os |
| `sy_run`、`sy_spawn_pipe`、`sy_pipe` | sys.proc | `sy_run(argv, out, cap, &cut)` 取子进程输出到缓冲 | cx.os |
| `np_run`、`np_free` | sysx.process | 带秒级上限并分别收 stdout、stderr 到 `np_result` | ext.procx |
| `sy_kill_tree`、`sy_ncpu` | sysx.process | 按真实 PID 清理进程树;取核数定并行度 | ext.procx |

进程只收 argv 向量,不经 shell 拼命令行(表头 `out popen-with-shell`);要 shell 语义就显式写 `{"sh", "-c", ...}`。

### 4.3 文本与 TSV 扫描

| 函数 | use | 一行用法 | 页 |
|---|---|---|---|
| `tx_len`、`tx_eq`、`tx_eqz`、`tx_same` | text.text | 带界长度与比较;`tx_len(s, cap)` | cx.text |
| `tx_find`、`tx_trim` | text.text | `tx_find(s, n, p, pn)` 返回偏移,未中 -1 | cx.text |
| `tx_iter_init`、`tx_line_next`、`tx_split_next` | text.iter | 逐行、按分隔符迭代,字段以 `it.off`、`it.len` 指回原串 | cx.text |
| `tx_replace`、`tx_lower`、`tx_ieq` | text.edit | `tx_replace(dst, cap, s, n, from, fn, to, tn)` 返回新长度,装不下 `-ERANGE` | cx.text |
| `tx_to_i64`、`tx_from_i64` | text.conv | `tx_to_i64(s, n, 10, &v)` 成功返回 0 | cx.text |
| `tx_snprintf` | text.fmt | 产品代码里代替 snprintf | cx.text |
| `tv_row_next`、`tv_field`、`tv_col`、`tv_expect_cols` | tsvx.read | 逐行读 TSV(跳空行与 `#` 行),按列名取列号,整表列数 lint | ext.tsvx |
| `sb_new`、`sb_puts`、`sb_putn`、`sb_cstr`、`sb_free` | text.build | 可增长字符串拼装 | ext.textx |

### 4.4 哈希与编码

| 函数 | use | 一行用法 | 页 |
|---|---|---|---|
| `sy_sha256_hex` | sys.sha | `char hex[65]; sy_sha256_hex(data, n, hex)`(表内是 `cs_sha256_hex` 的别名) | ext.crypto |
| `cs_sha256_init`、`cs_sha256_update`、`cs_sha256_final`、`cs_sha256_hex`、`cs_hmac_sha256_hex` | crypto.sha256 | 流式摘要与 HMAC | ext.crypto |
| `tx_hex_encode`、`tx_b64_encode` | text.codec | 十六进制与 base64 | cx.text |
| `dz_crc32` | text.deflate | crc32;另有 deflate、gzip 压缩 | ext.textx |
| `js_parse`、`js_free`、`js_get`、`js_at`、`js_len`、`js_kind`、`js_str`、`js_num`、`js_bool`、`js_path`、`js_esc` | text.json | 严格 RFC 8259 JSON 解析为树(代理对转 UTF-8、深度 128、错误带偏移),点路径取值,转义输出带截断返回 | ext.textx |

### 4.5 内存与 arena

| 函数 | use | 一行用法 | 页 |
|---|---|---|---|
| `mm_alloc`、`mm_zalloc`、`mm_grow`、`mm_free`、`mm_strdup` | mem.heap | 代替 malloc 族 | cx.mem |
| `mm_copy` | mem.bytes | `mm_copy(dst, dcap, src, n)` 带目标容量 | cx.mem |
| `mg_init`、`mg_append`、`mg_free` | mem.grow | 可增长字节缓冲 `mg_buf` | cx.mem |
| `mm_map_new`、`mm_map_set`、`mm_map_get` | mem.map | 字符串键 map,句柄是 int | cx.mem |
| `ar_new`、`ar_alloc`、`ar_dup`、`ar_drop` | mem.arena | `int a = ar_new(limit)`,一次 `ar_drop(a)` 全部释放 | ext.memx |

### 4.6 时间

| 函数 | use | 一行用法 | 页 |
|---|---|---|---|
| `sy_now_ms`、`sy_mono_ns`、`sy_sleep_ms` | sys.time | `sy_now_ms()` 是单调时钟、任意原点(0 起量),只能做差值计时,严禁持久化或跨进程比较;持久化/跨进程时间戳用 `sy_wall_s()`(毫秒取 `sy_wall_s()*1000`);不要忙等 | cx.os |
| `sy_deadline_in`、`sy_deadline_left`、`sy_deadline_passed` | sys.time | `sy_deadline_t d = sy_deadline_in(ms)`,循环同时带次数上限 | cx.os |
| `sy_utc_fmt`、`sy_utc_parse` | os.utc | UTC 文本与秒互转;不做时区 | cx.os |

### 4.7 网络套接字

| 函数 | use | 一行用法 | 页 |
|---|---|---|---|
| `sy_tcp_listen`、`sy_tcp_port`、`sy_tcp_connect` | net.tcp | `sy_tcp_listen(0, backlog)` 取临时端口;`sy_tcp_connect(port)` 连回环 | ext.net |
| `sy_send_all`、`sy_recv` | net.tcp | 收发 | ext.net |
| `sy_tcp_accept`、`sy_wait_port`、`sy_shutdown` | net.sock | `sy_tcp_accept(fd, ms)` 带超时 | ext.net |
| `sy_addr_parse` | net.addr | 文本地址到 `sy_addr_t` | ext.net |

实测:`use net.tcp` 的回环 listen、port、connect 输出 `listen_ok=1 port_ok=1 connect_ok=1`。收发、accept 超时本文未实测(UNVERIFIED),以 `tools/check-ext-net-tcp.cx`、`tools/check-ext-net-sock.cx` 为准。

### 4.8 并发、超时与环境

| 函数 | use | 一行用法 | 页 |
|---|---|---|---|
| `sy_poll` | sysx.poll | 多 fd 等待,带毫秒超时 | cx.sys |
| `sy_readable` | sys.time | 单 fd 可读等待 | cx.os |
| `sy_sock_poll` | sys.netpoll | 单套接字等待;在 layer-api 里,`std-surface.tsv` 尚无行,无 API 页 | 无 |
| `sy_env`、`sy_env_or`、`sy_setenv` | sys.env | 环境变量 | cx.os |
| `sy_printf`、`sy_eprintf`、`sy_strerror`、`sy_exit`、`sy_err_kind` | sys.io、sys.sig、sys.errkind | 产品代码的输出与错误分类 | cx.sys |

没有线程、互斥、事件循环:并发靠多进程加 `sy_poll`,定时只有 deadline(表头 `out threads`、`out async-loop`)。

## 5 替代 python / bun / node / shell

### 5.1 对照表

| 脚本任务 | cx 做法 | 现成工具 |
|---|---|---|
| 读写文件 | `sy_read_file` 整读;`sy_write_atomic` 发布 | `tools/edit-span.cx`(按行段或按唯一文本替换,先断言再写) |
| TSV 处理 | `tx_iter_init` 加 `tv_row_next`、`tv_col`、`tv_field` | `tools/tables-gen.cx`、`tools/register.cx`、`tools/commit-own.cx --keyed` |
| grep 式扫描 | `tx_line_next` 逐行加 `tx_find` | `tools/refactor.cx sites`(调用点)、`tools/symindex.cx -- def NAME`(定义) |
| 批量机械改写 | 例二的模式:找全、算容量、`tx_replace`、原子发布 | `tools/refactor.cx find/apply/sweep`(每文件改前改后验证,不过就还原)、`rename` |
| 起子进程并带超时 | `sy_spawn_t.deadline_ms` 加 `sy_proc_run`;收输出用 `np_run` | `tools/affected.cx --run`(并行重跑受影响批次) |
| sha256 | `sy_sha256_hex`;大输入用 `cs_sha256_update` 流式 | 无需外部 `sha256sum` |
| JSON 或文本拼装 | `sb_puts`、`sb_putn` 拼装;工具脚本可直接 `printf` | 无 |
| HTTP 或套接字 | TCP 用 `net.tcp`、`net.sock` | 无 |
| 一次跑完棘轮 | 不用 shell 循环 | `tools/ratchets.cx` |

### 5.2 已知限制(如实)

- 有 JSON 解析(`use text.json`,包 `ext.textx`,接口见 `build/layer-api/ext.textx.tsv`),没有 JSON 序列化(见 `build/pkg-gaps.tsv`,写出暂用 `text.build` 加 `js_esc` 手拼;与 `build/std-surface.tsv` 一致)。
- 没有 HTTP 客户端与服务端、没有 TLS 高层接口、没有 URL 解析(表头 `out TLS/HTTP/URL`);`ext.crypto` 只有 TLS 1.3 记录层等底层件。
- 没有正则:只有子串查找、分隔迭代与修剪。
- 没有线程与事件循环;没有泛型容器,只有 `mm_vec_*` 与字符串键 `mm_map_*`。
- 没有时区、locale、浮点格式化选项;inflate 解压不在面内(只有 deflate、gzip 压缩与 crc32)。
- `use ... as alias` 与 `export` 在当前产品上不可用(3.2)。
- 仓外脚本需自备包根(3.3)。
- 遇到缺口:保留最小默认运行复现,写进 [prd_mempalace.md](prd_mempalace.md) 的「阻塞与未验证」一节。库能力缺口记 `build/pkg-gaps.tsv`,协同决定与阻塞只写记忆宫殿。不因缺口退回 Python 或 shell 算法。

### 5.3 常见陷阱

- **程序参数漏写 `--`**: `cx file.cx -o OUT` 会让编译器吃掉 `-o OUT` 并静默退出 0 产出 ELF,程序收不到参数;凡给脚本传参一律写作 `sh ./unisacc.com file.cx -- -o OUT`。
- **`snprintf` / `tx_snprintf` 返回值游标钳制**: `snprintf` 返回的是"需要写入多少字节"(不含 NUL),而不是"实际写了多少";若发生截断后直接 `off += n`,游标会越过缓冲区末尾导致后续 `cap - off` 下溢。累加游标必须钳制:
  ```c
  int n = tx_snprintf(buf + off, cap - off, "%s", s);
  if (n < 0) n = 0;
  if ((long)n >= cap - off) off = cap - 1; else off += n;
  ```
- **测试工具输出通道**: `tk_out()` 只包含子进程的 `stdout`,`stderr` 在 `tk_err()`,排查工具拒绝文案或诊断输出时须同时查 `tk_err()`。

## 6 三个从零写的例子(均实测)

源码在本机 `$CLAUDE_JOB_DIR/tmp/cxspec/ex1.cx`、`ex2.cx`、`ex3.cx`(临时目录,不入库);下面是可照抄的全文或骨架。

### 6.1 统计 TSV 列

```c
#pragma cx use sys.fs
#pragma cx use text.iter
#pragma cx use text.conv
#pragma cx use tsvx.read
int main(int argc, char **argv) {
    unsigned char *b = 0; int64_t n = 0, v, sum = 0; tx_iter_t it; int cols, cn, rows = 0; long o, l;
    if (argc != 3) { fprintf(stderr, "usage: ex1 FILE COLNAME\n"); return 2; }
    if (sy_read_file(argv[1], &b, &n, 1 << 20)) { fprintf(stderr, "cannot read %s\n", argv[1]); return 2; }
    tx_iter_init(&it, (const char *)b, (long)n);
    if (tv_row_next(&it, &cols) != 1) return 2;                 /* 表头行 */
    cn = tv_col(&it, argv[2], (long)strlen(argv[2]));
    if (cn < 0) { fprintf(stderr, "no column %s\n", argv[2]); return 2; }
    while (tv_row_next(&it, &cols) == 1) {                      /* 自动跳过空行与 # 行 */
        if (tv_field(&it, cn, &o, &l)) return 2;
        if (tx_to_i64((const char *)b + o, l, 10, &v)) return 2;
        sum += v; rows++;
    }
    printf("rows=%d sum=%lld\n", rows, (long long)sum);
    return 0;
}
```

命令:`sh ./unisacc.com $T/ex1.cx -- $T/in.tsv n`(输入 3 数据行加 1 注释行,列 n 为 3、4、5)。输出末行:`rows=3 sum=12`。

### 6.2 批量替换断言文本

```c
#pragma cx use sys.fs
#pragma cx use text.text
#pragma cx use text.edit
#pragma cx use mem.heap
int main(int argc, char **argv) {
    int i, changed = 0; long fn, tn;
    if (argc < 4) { fprintf(stderr, "usage: ex2 FROM TO FILE...\n"); return 2; }
    fn = tx_len(argv[1], 4096); tn = tx_len(argv[2], 4096);
    if (fn <= 0 || tn < 0) return 2;
    for (i = 3; i < argc; i++) {
        unsigned char *b = 0; int64_t n = 0; char *out; long cap, m, at = 0, hits = 0, p;
        if (sy_read_file(argv[i], &b, &n, 1 << 24)) { fprintf(stderr, "cannot read %s\n", argv[i]); return 2; }
        while ((p = tx_find((const char *)b + at, (long)n - at, argv[1], fn)) >= 0) { hits++; at += p + fn; }
        if (!hits) { printf("SAME\t%s\n", argv[i]); mm_free(b); continue; }
        cap = (long)n + hits * (tn > fn ? tn - fn : 0) + 1;    /* 先算容量再改写 */
        out = mm_alloc(cap); if (!out) return 2;
        m = tx_replace(out, cap, (const char *)b, (long)n, argv[1], fn, argv[2], tn);
        if (m < 0 || sy_write_atomic(argv[i], out, m, 0644)) { fprintf(stderr, "cannot rewrite %s\n", argv[i]); return 1; }
        printf("REPLACED\t%s\t%ld\n", argv[i], hits); changed++;
        mm_free(out); mm_free(b);
    }
    printf("files=%d changed=%d\n", argc - 3, changed);
    return 0;
}
```

命令:`sh ./unisacc.com $T/ex2.cx -- old-name new-name $T/w/a.txt $T/w/b.txt $T/w/c.txt`。输出末行:`files=3 changed=2`(a 命中 1 处、b 命中 2 处、c 报 SAME;改后 b 内容已核为 `new-name`)。仓内真实改写优先用 `tools/refactor.cx` 与 `tools/edit-span.cx`,它们带改前断言与验证还原,本例只演示写法。

### 6.3 带超时的子进程与 sha256

```c
#pragma cx use sys.proc
#pragma cx use sys.time
#pragma cx use sys.sha
int main(int argc, char **argv) {
    sy_spawn_t o; sy_exit_t st; char hex[65]; long t0, ms; int r;
    if (argc < 3) { fprintf(stderr, "usage: ex3 MS CMD [ARG...]\n"); return 2; }
    ms = atol(argv[1]);
    sy_spawn_init(&o); o.argv = argv + 2; o.pgroup = -1; o.deadline_ms = ms;   /* 到点杀整个进程组 */
    t0 = sy_now_ms();
    r = sy_proc_run(&o, &st);
    if (r) { fprintf(stderr, "spawn failed rc=%d\n", r); return 2; }
    if (sy_sha256_hex("abc", 3, hex)) return 2;
    printf("timed_out=%d code=%d elapsed_lt_5s=%d sha256(abc)=%.16s\n", st.timed_out, sy_exit_code(&st), sy_now_ms() - t0 < 5000, hex);
    return 0;
}
```

- 命令:`sh ./unisacc.com $T/ex3.cx -- 300 sh -c 'sleep 30'`。输出末行:`timed_out=1 code=124 elapsed_lt_5s=1 sha256(abc)=ba7816bf8f01cfea`。
- 命令:`sh ./unisacc.com $T/ex3.cx -- 3000 sh -c 'exit 7'`。输出末行:`timed_out=0 code=7 elapsed_lt_5s=1 sha256(abc)=ba7816bf8f01cfea`。

## 7 规则与禁区

- (1) 产品代码不直接调 libc/POSIX,不写平台 `#if`,不写 `__syscallN`;工具与测试脚本只放宽到 printf/fprintf 输出。
- (2) 改仓内任何文件(源码、表、文档、账本)只用 Edit/Write 或 `.cx` 工具(`tools/edit-span.cx`、`tools/refactor.cx`);不用 sed、awk、perl、临时 Python 或 TypeScript。
- (3) 分析脚本也用 `.cx`,入库与否都一样;不新增 Python 算法或 shell 算法,shell 只作薄入口。
- (4) 模块私有状态:模块内部状态写成 `static`,对外只给函数;跨模块传的是 int 句柄(如 `ar_new`、`mm_map_new`、`xs_open` 的返回)或调用方提供的缓冲。
- (5) 句柄生命周期:谁创建谁释放,配对调用(`ar_new`/`ar_drop`、`sb_new`/`sb_free`、`sy_dir_open`/`sy_dir_close`、`sy_proc_spawn`/`sy_proc_wait`);失败路径不得留下半开 fd(CX-Y-4)。释放责任看表内 `own` 列。运行期句柄检查不等于编译期所有权。
- (6) 带界接口:写入类函数都带目标容量,装不下返回负码而不是截断;调用方必须查返回值。
- (7) 新工具入库:放 `tools/`,带 `check-*.cx`,用 `tools/register.cx` 登记批次,并在 prd.md 能力速查补一行;建名前先 `git log --all --oneline -- tools/NAME` 查历史。
- (8) 改过的每个 `.cx` 提交前用已装产品实编一遍,或跑 `tools/affected.cx --files ... --run`。
- (9) 别的车道的文件(见 AGENTS.md 车道归属)不直接改。
- (10) 不通过删断言、缩覆盖、放宽时限制造绿;未实跑不记 PASS。

## 8 稳定性与进化指针

- 策略全文:[docs/cx/stability.md](docs/cx/stability.md)。何时稳定由 `tools/stable-eval.cx` 求值,不由人裁量;现全局策略为 `stable no`,即所有包都无兼容承诺。
- `build/std-surface.tsv` 的 `status` 列:`exists` 已导出且签名与 layer-api 逐字相同;`new` 表里定了但尚无导出,不能调用;`alias-of:NAME` 是同一合同的别名。现分布(2026-11-14 统计):exists 509、new 16、alias-of 3。
- `stab` 列:`incubating`(`ext.*`,无承诺)190、`pre`(`cx.*` 预稳定,无承诺)301、`legacy` 25、`internal` 12;另有 `stable`、`deprecated:CXDEPnnnn` 两种取值,现无行。
- `lnx/osx/win` 列:`impl` 已实现;`refuse:原因` 调用返回该错误,不模拟;`unverified` 未实测。跨目标前先看这三列。
- 改面流程:加或改 `build/std-surface.tsv` 的行 -> `tools/layer-api.cx --bump` 判类升版 -> `tools/surface-doc-gen.cx` 重生 `docs/cx/api`;检查 `tools/check-std-surface.cx`(本文未跑这三条,UNVERIFIED)。
- 设计依据与参照调研:[docs/cx/design-core.md](docs/cx/design-core.md)、`docs/cx/ref-rust.md`、`ref-node.md`、`ref-quickjs.md`、`ref-cpython.md`;模块与层的展开讨论:[plans/cx-modules.md](plans/cx-modules.md)、[plans/cx-layers.md](plans/cx-layers.md)。
- 速查表的早期人工核对与当时未验证项见[历史记录](archive/prd-records-2026-11-28.md)。
