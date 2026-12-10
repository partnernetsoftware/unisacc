[English](README.md) | 中文

> **已停止维护(2026-12-10)。** unisacc 不再开发。其编译器与神经网络(nn)臂正在并入 **cx** 仓库:https://github.com/partnernetsoftware/cx 。新工作请使用 cx。unisacc 最后一个公开版本是 v0.2.16,仍可在发布页获取,但不再提供任何修复。未完成的工作保留在各自的版本分支(v0.2.18 到 v0.2.21)上,未合并,未经资格验证。迁移完成后,本仓全部内容移到 `deprecated` 分支,`main` 只保留本通告。

<!--
maintenance: keep README.md and README_zh.md in lockstep: same section ids in the same order, same link targets, same table rows; edit both in the same commit.
section correspondence (id -> English heading -> Chinese heading):
  what     -> unisacc            -> unisacc
  builtin  -> Built-in capabilities -> 内置能力
  download -> Download and verify -> 下载与校验
  commands -> Common commands    -> 常用命令
  index    -> Index              -> 索引
  targets  -> Targets            -> 目标
-->

<a id="what"></a>
# unisacc

C99 编译器,六个目标 {Linux, macOS, Windows} x {x86-64, arm64}:自己的编码器直接写出 ELF、Mach-O(ad-hoc 签名)、PE,能自举,整个产品是一个文件 `unisacc.com`。默认产品是模型驱动的:事实表 -> 生成器 -> 通用 VM 上执行的转移/动作程序,不是训练所得。当前版本、资格与已知缺口不在本页,见下表的 prd 系列文档与发布页。

我们认为，许多现有的 C99 和 POSIX 软件可以借鉴 Rust 的设计理念，无需迁移到 Rust。我们用神经网络（NN）实现编译器逻辑，同时留在 C99 和 POSIX 生态中。cx 借鉴 Rust 的模块化和内存安全设计，明确模块边界、所有权和生命周期，并在运行时检查句柄和访问边界。

<a id="builtin"></a>
## 内置能力

2026-11-29 以已装 `unisacc 0.1.12` 实测(即公开的 v0.1.12,APE 9719592 字节,sha256 记在 `release/evidence/0.1.12/`;Linux x86-64 宿主)。标 UNMEASURED 的项未在 0.1.12 上重跑。v0.1.13 进行中,本页不描述。0.0.83 修复项见 [release/notes-0.0.83.md](release/notes-0.0.83.md)。详见 [prd.md 1](prd.md)、[docs/readme-detail.md 二](docs/readme-detail.md#二使用手册命令选项头文件限制)。

| 能力 | 是什么 | 实测现状与限制 |
|---|---|---|
| (1) 内置 libc | C99 头文件与运行库随 `unisacc.com` 自带,不依赖宿主 libc 头;`-ftrim-libc`(默认开)只保留程序用到的库体。 | 缺 `strings.h`(具名拒绝 `no such file for #include`)。`regex.h` 已有:0.1.12 上 include 加一次 `regcomp` 调用可用(单点探针,非 regex 全面实测)。Linux 上库直接走内核调用。 |
| (2) 内置 POSIX 子集 | Linux 与 macOS 上:`unistd.h`、`sys/stat.h`、`fcntl.h`、`poll.h`、`termios.h`、`dirent.h`、进程与 `sys/wait.h`、IPv4 套接字、无 DNS 的 `netdb.h`、时间函数。Windows 对这些头具名拒绝。 | POSIX 实测(46 探针对 gcc 逐字节对拍):完全通过 17/29,2 项行为缺陷(`sigprocmask(SIG_BLOCK)` 曾未屏蔽;`extern char **environ` 为 NULL),10 项拒绝或缺失。线程、同步、原子与 TLS 未实现。asm 面 4/17。0.1.12 上 UNMEASURED:以上数字(含两项缺陷名)为 0.0.82 实测,树内尚无调查工具。2026-11-29 单点探针(0.1.12):`sigprocmask(SIG_BLOCK)` 已能屏蔽(与 gcc 结果相同)。`extern char **environ` 在程序自行声明、且既不包含 `<stdlib.h>` 也不包含 `<unistd.h>`、也不调用任何环境函数时仍为 NULL(未解决缺陷;包含任一头文件或调用 `getenv` 即非 NULL,gcc 下始终非 NULL)。基本 `__asm__` 与白名单外属性自 0.0.83 起为具名拒绝。 |
| (3) cx | C 语言扩展:用 `#pragma cx module NAME` 与 `#pragma cx use MOD[::sym [as alias]]` 代替 `#include`;分层库 `sy_*`、`mm_*`、`tx_*`;所有权与边界为运行期检查,不是编译期。 | 规范见 [prd_cx_spec.md](prd_cx_spec.md)、[prd_cx.md](prd_cx.md)。模块名必须等于文件名主干。 |
| (4) 脚本式运行 | 默认即 `-run`:`.c` 或 `.cx` 在内存中编译并运行,不落盘;程序参数放在 `--` 之后。 | 只有显式 `-o` 才写文件。 |

另:一个 APE 文件在 Linux 与 macOS(x86-64、arm64)上直接运行;为六目标写出 ELF、Mach-O、PE;`-c` 与 `-S` 输出目标文件与汇编。

实跑(0.1.12,2026-11-29;cx 示例要求文件的某个上层目录里有 `cxroot.tsv`,例如 unisacc 检出根):

```text
$ sh ./unisacc.com --version
unisacc 0.1.12
$ sh ./unisacc.com h.c a b          # h.c 打印 argc
hello c argc=3
$ sh ./unisacc.com hello.cx -- a b  # #pragma cx use text.text::tx_len
hello cx argc=3 len=5
$ sh ./unisacc.com h.c -o h && ./h x
hello c argc=2
$ sh ./unisacc.com h.c -b win/x86_64 -o h.exe   # file: PE32+ executable (console) x86-64
```

<a id="download"></a>
## 下载与校验

发布页:<https://github.com/partnernetsoftware/unisacc/releases>。下载 `unisacc.com` 与同页的 `SHA256SUMS`,校验后使用:

```sh
shasum -a 256 -c SHA256SUMS --ignore-missing   # 只核对已下载的文件
```

卸载即删除下载的文件;回退即恢复上一版 Release 的文件。macOS 与 Windows 的启动方式和已测范围写在各版发布说明里。

<a id="commands"></a>
## 常用命令

```sh
sh ./unisacc.com hello.c [args]               # 默认 -run:内存中编译并运行
sh ./unisacc.com hello.c -o hello             # 写本机可执行文件
sh ./unisacc.com hello.c -b osx/arm64 -o hello # 指定目标
sh ./unisacc.com -E file.c                    # 只预处理;-c/-S 的目标文件与 tape 行为见使用手册
sh ./unisacc.com tools/FILE.cx -- ARGS        # 工具与脚本都是 .cx,同样默认 -run
sh ./unisacc.com tests/run.cx -- --smoke      # 测试入口;另有 --all、--list
```

<a id="index"></a>
## 索引

新来者阅读顺序(按角色;其余文件按需查,不是首页):

- 使用者:本页 -> 条款与限制查 [prd_spec.md](prd_spec.md)、[prd_release.md](prd_release.md)。
- 贡献者:本页 -> [prd_arch.md](prd_arch.md) -> [prd.md 2 能力速查](prd.md) -> 写 `.cx` 读 [prd_cx_spec.md](prd_cx_spec.md),结构疑难查 [prd_cx.md](prd_cx.md) -> 术语查 [docs/glossary.md](docs/glossary.md) -> 当前版本查 [plans/INDEX.md](plans/INDEX.md)。
- 协作 agent:[AGENTS.md](AGENTS.md) -> [prd_mempalace.md](prd_mempalace.md) -> [prd_cx_spec.md](prd_cx_spec.md) -> [plans/devsvc.md](plans/devsvc.md);[prd_hist.md](prd_hist.md) 与 [docs/readme-detail.md](docs/readme-detail.md) 的数字已冻结,不当现行状态。
- 发布者:[prd_mempalace.md](prd_mempalace.md) -> [prd_release.md](prd_release.md) -> prd.md 2 发布工具行 -> [plans/INDEX.md](plans/INDEX.md) 现行版本计划。

每行一跳到达。

| 主题 | 去哪里 |
|---|---|
| 当前状态、思维树(每轮先读) | [prd_mempalace.md](prd_mempalace.md)(原 prd.md 9.1) |
| 记忆宫殿(全部入口的唯一索引) | [prd.md 9.2 入口索引](prd.md) |
| 构造与链工具、能力速查 | [prd.md 2 能力速查](prd.md) |
| 测试、棘轮(13 项)、批次 | [prd.md 2.2 测试](prd.md)、[prd.md 7 测试套件设计](prd.md)、[tests/README.md](tests/README.md) |
| 结构五层、六片、七流、十八网、执行器 | [prd.md 3 结构组成](prd.md) |
| 架构与文件关系 | [prd_arch.md](prd_arch.md) |
| 仓库目录与"我想做 X 去哪里" | [prd.md 8.1 节](prd.md#repo-map) |
| cx 语言与 cx 侧结构 | [prd_cx.md 0 cx 核心 PRD](prd_cx.md)、[cx/spec.md](cx/spec.md)、[docs/cx/prd.md](docs/cx/prd.md) |
| cx 设计文档 | [design-core](docs/cx/design-core.md)、[stability](docs/cx/stability.md)、[ref-cpython](docs/cx/ref-cpython.md)、[ref-node](docs/cx/ref-node.md)、[ref-quickjs](docs/cx/ref-quickjs.md)、[ref-rust](docs/cx/ref-rust.md) |
| 发布流程与 CI 手册 | [prd_release.md 1 发布链](prd_release.md)、[release/README.md](release/README.md) |
| 往期发布与历史记录 | [prd.md 9.2 入口索引](prd.md)、[prd_hist.md](prd_hist.md) |
| 工具链内部(目标文件、汇编、链接) | [docs/toolchain.md](docs/toolchain.md)、[tools/kernels.md](tools/kernels.md)、[tools/packages.md](tools/packages.md) |
| 格式与互操作 | [docs/tapebin-v1.md](docs/tapebin-v1.md)、[docs/host-interop.md](docs/host-interop.md)、[docs/glossary.md](docs/glossary.md) |
| 任务看板、账本、工作流 | [prd_mempalace.md](prd_mempalace.md)(唯一协同入口;`archive/agentwork-retire-2026-11/` 已退役,仅作历史) |
| agent 工作规则 | [AGENTS.md](AGENTS.md)(`CLAUDE.md` 是其软链) |
| 当前版本计划与发布说明 | [plans/INDEX.md](plans/INDEX.md)(现行版本计划行)、[release/README.md](release/README.md) |
| 先验工作综述 | [research/prior-art.md](research/prior-art.md) |
| 详细使用手册与已知限制:全部选项、头文件、`-c`/`-S`/对象与归档 | [docs/readme-detail.md 二](docs/readme-detail.md)、[docs/readme-detail.md 七](docs/readme-detail.md),中文原文 [docs/readme-detail_zh.md](docs/readme-detail_zh.md) |
| 冻结的历史说明:决策网表、旧测试套件表、语料观测、C99 覆盖表 | [docs/readme-detail.md](docs/readme-detail.md),中文原文 [docs/readme-detail_zh.md](docs/readme-detail_zh.md) |

<a id="targets"></a>
## 目标

| 系统 | x86-64 | arm64 |
|---|---|---|
| Linux | 是 | 是 |
| macOS | 是 | 是 |
| Windows | 是 | 是(经 `slice-win-arm64` 与 `pkg.bin`,见发布说明) |

各目标的资格与未测范围只以发布页与 prd_release.md 为准;本页不声称 Windows 原生自举。
