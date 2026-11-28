# I5 接口冻结桩: L0 新名与库包准入契约 (v0.1.12 / v0.1.13)

状态: 冻结桩 (2026-11-28, append-only; 终稿 12:30)

## (1) L0 哈希原语 (`cx/sys/sha256.cx`)

- `int sy_sha256_bytes(const unsigned char *in, size_t len, unsigned char out[32]);`
  - 输入 `in` (允许 `len == 0` 时非空或空指针均按空输入处理) 与 `out` (`out == 0` 返回 `-EINVAL`)。
  - 返回 `0` 表示成功, 负 errno 表示失败。
- `int sy_sha256_hex(const unsigned char *in, size_t len, char hex[65]);`
  - 输出小写十六进制 64 字符加 NUL 终止 (`hex == 0` 返回 `-EINVAL`), 返回 `0` 表示成功。
- 单一实现约束: 全仓产品与工具统一调用 L0 `sy_sha256_bytes` / `sy_sha256_hex`, 其余重复副本由 `tools/check-exit-dedup.cx` 拦截。

## (2) L0 大小写不敏感比较 (`cx/sys/text.cx`)

- `int tx_casecmp(const char *a, const char *b);`
- `int tx_ncasecmp(const char *a, const char *b, size_t n);`
- 语义: 纯 ASCII `A-Z -> a-z` 折叠比较, 不依赖宿主 locale, 返回值 `< 0` / `0` / `> 0` 与 `strcmp` / `strncmp` 一致。

## (3) 库包准入契约 (`cx/`、`ext/`、`unisa/`)

- 返回值约定:
  - 可失败函数: 成功返回 `0`, 失败返回负 errno。
  - 谓词函数: 返回 `1` (真) 或 `0` (假)。
  - 存在性检查: 三态 `1` (存在) / `0` (不存在) / `< 0` (错误)。
  - 调用方不得丢弃可失败返回值 (`tools/retcheck.cx` 零新增)。
- `public` vs `static`:
  - 仅导出带模块前缀 (`sy_`、`tx_`、`mm_` 等) 的公共符号, 内部帮手一律 `static`。
  - 上层禁止手写 `#include`, 统一使用 `#pragma unisa module/use`。
- 版本声明:
  - 包清单与模块头声明包版本与最小兼容编译器版本; 破坏性签名变更必须升版。
  - 入库必须附带 `tools/check-*.cx` 回归检查并登记 `tests/batches.tsv` 与 `tests/coverage.tsv`。
