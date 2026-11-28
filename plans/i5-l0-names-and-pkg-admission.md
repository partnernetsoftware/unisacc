# I5 接口规范: L0 新名与库包准入契约 (v0.1.12 / v0.1.13)

状态: REWORK 冻结稿 (2026-11-28, append-only)

## (1) L0 哈希原语 (`cx/sys/sha.cx`)

- 既有 API (保持 ABI 不变):
  - `int sy_sha256_hex(const void *data, long n, char hex[65]);` (`cx/sys/sha.cx:52-57`, `runexec.cx:294` 已声明)
  - 返回约定: 成功返回 `0`, 坏参数 (`!hex || n < 0 || (!data && n > 0)`) 返回 `1`。不得破坏既有调用方。
- 新增 API:
  - `int sy_sha256_bytes(const void *data, long n, unsigned char out[32]);`
  - 与 `sy_sha256_hex` 同文件 (`cx/sys/sha.cx`)、同 ABI 约定: 成功返回 `0`, 坏参数 (`!out || n < 0 || (!data && n > 0)`) 返回 `1`, `n == 0` 允许 `data == 0` 按空输入计算。
- 去重门: `tools/check-exit-dedup.cx` 统计仓内独立 SHA-256 实现副本数, 目标收敛至 L0 单一实现。

## (2) L0 大小写不敏感比较 (`cx/text/text.cx`)

- 新增 API:
  - `int tx_casecmp(const char *a, const char *b);`
  - `int tx_ncasecmp(const char *a, const char *b, size_t n);`
- 冻结契约:
  - 纯 ASCII `A-Z -> a-z` 折叠比较, 无 locale 依赖; 返回值 `< 0` / `0` / `> 0`。
  - `n == 0` (`tx_ncasecmp`): 直接返回 `0`, 不解引用 `a` 或 `b` (即使 `a == 0` 或 `b == 0`)。
  - `NULL` 处理: `a == 0 && b == 0` 返回 `0`; `a == 0 && b != 0` 返回 `-1`; `a != 0 && b == 0` 返回 `1` (确定性顺序, 不触发空指针解引用)。

## (3) 库包准入契约 (`cx/`、`ext/`、`unisa/`)

- 既有行为 vs 新增 API:
  - 既有 L0 API 保持原 ABI (如 `sy_sha256_hex` 返回 `0/1`), 不得静默破坏。
  - 新增可失败 API 统一约定返回 `0` 成功、非零失败 (系统层新原语优先返回负 errno, 或与同模块既有兄弟函数保持一致并在模块头明示)。
  - 谓词返回 `1 / 0`, 存在性检查返回 `1 / 0 / < 0`; 调用方不得丢弃可失败返回值 (`tools/retcheck.cx` 零新增)。
- 实际清单字段:
  - `cxroot.tsv`: 模块名 -> 源路径映射。
  - `tests/batches.tsv`: `id`, `status`, `layer`, `entry`, `source`, `target`, `budget_s`, `args`, `coverage`, `expect`, `scope`, `gate`。
  - `tests/coverage.tsv`: 覆盖项 ID 与说明。
  - `tests/tools-compile-sources.tsv`: 新工具编译登记。
- `public` vs `static` 与版本声明:
  - 仅导出带模块前缀 (`sy_`、`tx_`、`mm_` 等) 的公共符号, 内部帮手一律 `static`; 禁手写 `#include`, 统一 `#pragma unisa module/use`。
  - 模块头声明引入版本 (如 `since v0.1.12` / `v0.1.13`) 与最小兼容编译器版本, 破坏性签名变更必须升版。
- 可执行检查入口:
  - `sh ./unisacc.com tools/retcheck.cx -- --check` (返回值检查零超基线)
  - `sh ./unisacc.com tools/ratchets.cx --` (含 `cxinclude`/`cxapis`/`cxlibc`/`cxplatform`/`cxtrunc`)
  - `sh ./unisacc.com tools/check-<pkg>.cx --` (每个新包/新原语自带检查并登记 `tests/batches.tsv`)
