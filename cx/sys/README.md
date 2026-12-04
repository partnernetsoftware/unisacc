# cx/sys — 系统对接库（L0，libc/POSIX 边界）

一组带显式错误码（-errno）的系统原语，是「底层 libc/POSIX 对接」的边界层。
上层通过 `#pragma cx use sys.NAME` 消费，不直接 open/read/fork/getenv。

## 模块与用途

| 模块 | 文件 | 语义 |
|---|---|---|
| `sys.env` | `env.cx` | 环境变量（sy_env/sy_env_vec/sy_env_or/sy_setenv/sy_unsetenv/sy_uid/sy_cwd） |
| `sys.fs` | `fs.cx` | 文件/目录（sy_open/sy_read/sy_read_full/sy_read_once/sy_write_all/sy_copy/sy_access/sy_fstat/sy_stat/sy_lstat/sy_realpath/sy_mkdir/sy_mkfifo/sy_rename/sy_unlink/sy_rmdir/sy_symlink/sy_readlink/sy_truncate/sy_fsync/sy_fdatasync/sy_exists 等） |
| `sys.proc` | `proc.cx` | 进程（sy_run/sy_spawn/sy_spawn_pipe/sy_pipe/sy_wait/sy_kill/sy_fork_session） |
| `sys.time` | `time.cx` | 时钟（sy_now_ms/sy_wall_s/sy_sleep_ms/sy_set_mtime） |
| `sys.posix` | `posix.cx` | 补充 POSIX（sy_flock/sy_lockf/sy_socketpair 等） |
| `sys.mem` | `mem.cx` | 映射内存（sy_map_none/sy_protect_rw/sy_protect_rx/sy_unmap） |
| `sys.dl` | `dl.cx` | 映射地址（sy_dl_addr/sy_rtld_now），无宿主符号 |
| `sys.dlcall` | `dlcall.cx` | 宿主装载调用（sy_dlopen/sy_dlsym/sy_dlclose）；静态 33 对象产品不得拉入 |
| `sys.sha` | `sha.cx` | 摘要（sy_sha） |
| `sys.guard` | `guard.cx` | setjmp/longjmp（sy_guard/sy_guard_fail） |
| `sys.ffi` | `ffi.cx` | 外来调用（sy_ffi_call） |
| `sys.poll` | `poll.cx` | 轮询（sy_poll） |
| `sys.tty` | `tty.cx` | 终端（sy_tty_raw/sy_tty_size 等） |
| `sys.fd` | `fd.cx` | 描述符复制（sy_dup/sy_dup2；Windows 上 sy_dup2 为 -ENOSYS） |

`net`、`reaper`、`trace` 的实现在可选扩展层，分别由 `sysx.net`、`sysx.reaper`、`sysx.trace` 提供；旧 `sys.trace`、`sys.reaper` 路径不再存在，`sys.net` 保留原符号链接供 csih 兼容，实现在 `ext/sysx/net.cx`。公开 `sy_*`/`rp_*` API 与错误行为不变。`sysx.trace` 仅用于构造工具，产品目录由 `tests/trace-tools-only.cx` 禁入；net/reaper 的真实 API 检查分别为 `tools/check-cx-sys-net.cx`、`tools/check-reaper.cx`、`tools/check-netpack.cx`、`tools/check-e2stream.cx`。

## 非 `sys.*` 的 L0 文件

同目录下还有四个不带 `sys.` 名字的模块和一个 C 文件，它们直接对接宿主、因此属于 L0：

| 文件 | 用途 |
|---|---|
| `kernel.cx` | 执行核事实表（模块 `kernel`，`.cx` 入口经 `use sys.kernel` 消费） |
| `process.cx` | 进程捕获（`np_run`/`np_free`，源驱动器用） |
| `process_group.cx` | Linux 进程组（`setpgid` 等的对接实现） |
| `process_group_osx.cx` | Darwin 进程组提供者（x86-64 与 arm64 的 syscall 号 82） |
| `lnx-x86_64.c` | Linux `setpgid` 的 `__syscall6` 提供者；`cx/` 下唯一的分层内 C 文件 |

## 契约

- 错误码显式：所有接口返回 0 或 -errno（或 -EINVAL/-ENOMEM 等），不依赖 errno 跨模块（坑三）。
- 空指针/空路径/负长度 → -EINVAL，失败不留半开 fd。
- 平台差异收在本层：`sy_*_os` 这类 static 助手里写 `#ifdef`（如 fs.cx 的 `sy_symlink_os`/`sy_exists_os`），公开接口无平台分支，上层不看 `_WIN32`/`__linux__`（主人范式「优雅简约」：平台差异进 L0 或表）。
- 这是 L0（`cx/sys/` 在 cxraw 白名单），可直接用 libc；上层经 use 消费。

`sys.ffi` 的 Linux GCC/Clang 路径需要目标平台的 libffi 开发包，包括编译时 `<ffi.h>` 与运行时同一套安装提供的 `libffi.so`。缺少动态库或所需符号时返回 `-2`，不猜测其他主版本的 ABI。`unisacc.com` 仍走自身原生桥；macOS 和 Windows 的 GCC/Clang 路径暂不提供 FFI。直接合同见 `std/sys/tests/check-ffi.cx`。

## 检查

`tools/check-cx-sys.cx`（CHECK_CX_SYS PASS ok=108）、`tools/check-cx-sys-spawn.cx`、`tools/check-cx-sys-net.cx`、`tools/check-cx-sys-guard.cx`、`tools/check-cx-sys-ffi.cx`、`tools/check-cx-sys-fd.cx`。

## 已知缺口:宿主构建与原生字节一致

- 原生 unisacc 构建要求 std/sys 编出与 unisacc `cx/sys` 镜像相同的字节。当前编译器有三条限制:导出函数体内不能有 `#if`、导出函数体不能用本模块宏、隐式 prelude 扫描会读入被跳过的 `#if` 块里的 libc 名字。因此宿主专用代码只放在 static 助手层,跳过块里避免直接写 prelude 认识的 libc 名字(fs.cx 的 rename 用 token 拼接,env.cx 的 Windows 快照手写 NUL 跳过)。
- time.cx:导出的 `sy_now_ms`、`sy_wall_s`、`sy_ts_ms`、`sy_sleep_ms` 保持镜像原样,用 `long` 运算。Windows 宿主(gcc_cx/clang_cx,32 位 long)上有两处溢出:`sy_ts_ms` 在两次读数相差约 2.1 秒以上时溢出;`sy_now_ms` 的宿主单调时钟从本进程首次读取起算,约 24.8 天进程运行后溢出。等 unisacc 编译器放宽上述限制后,恢复 int64 导出实现。
