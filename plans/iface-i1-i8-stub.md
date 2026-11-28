# 接口冻结定稿: I1 / I4 / I8 (2026-11-28, agyneon3, 按 cdx 复核修订)

本文件冻结 v0.1.10 至 v0.1.18 并行单元所依赖的 I1、I4、I8 接口边界。所有表字段均以 TAB 分隔、无 `\r`、无引号转义、文件末尾换行。

## I1: exec/facts/tape-units.tsv 列与阶段词表

- 生成器: `tools/tape-units-gen.cx` (`--write` / `--check` / `--emit-chain-rows` / `--sync-chain-facts`)
- 派生产物: `cx/driver/tape_unit_table.cx` (`#pragma unisa module tape_unit_table`) 与 `build/chain-facts.tsv` 的 `root_target` / `tape_unit` 段
- 固定 15 列 (严格与 `b0dcda7ea` 生成器一致, 不增列、不重排):
  1. `unit`: 单元短名 (`[a-z0-9_-]+`, 唯一)
  2. `root_key`: `build/chain-facts.tsv` 中的对象键 (如 `bind.o`, `path.o`, 唯一)
  3. `m1_source`: 存在的常规源码文件 (写入 `root_target`)
  4. `guest_source`: 仓内存在的常规 guest 源码文件 (由 `chain-facts-gen.cx` 写入 `cf_tu_guests[]` 并由 `cf_check_routed_guests` 直接消费)
  5. `abi_tag`: DATA 段中的 ASCII ABI 标识 (如 `BINDM1BIN1`, `PATHABI1`)
  6. `guest_sym`: 入口符号 (默认 `main`, `m53` 为 `cxsa_valid`)
  7. `max_ret`: 规范无符号十进制整数, 禁前导零, 域 `[0, 65535]` (超域由运行期判 `embed-vm-bad-return`)
  8. `budget`: 规范无符号十进制整数, 禁前导零, 域 `[1000, 100000000]`
  9. `refuse_tag`: 具名拒绝前缀 (如 `BIND_M1_REFUSE`), 禁止返回裸 `-2`
  10-15. 六目标阶段列: `lnx_x86_64`, `lnx_arm64`, `osx_x86_64`, `osx_arm64`, `win_x86_64`, `win_arm64`

- 阶段词表 (严格 5 词枚举, 与生成器 `valid_stage()` 一致, 不新增同义词或 `stay-native`, 未知词一律 rc=2 拒绝):
  - `S0`: 仅规划, 无 guest 切片
  - `S1`: 独立 guest 对拍探针已过, 未接入打包
  - `S2`: 已通过纯 guest 对拍 (见 I4), 供目标平台 parity workflow 消费, 未切默认路径
  - `S3`: 权威嵌入运行; **双向精确集合相等不变式**: `tape-units.tsv` 中全部 `S3` 的 `(target, unit)` 集合必须与 `build/chain-facts.tsv` 所属的 `root_target` + `tape_unit` 行双向精确相等 (`table S3 -> chain-facts` 且 `chain-facts owned rows -> table S3`, 少一行或多一行均 rc=2 拒绝), 且正常 APE 打包 (`release-build.cx` / `candidate-chain.cx`) 携带对应 `tape/<slug>/manifest.tsv` 与 `<unit>.tapeslice`
  - `not-wired`: 代码已具备路线但构建链尚未接线 (不得标 `S3`)

## I4: 纯 guest 合同 (已审范本, 不起新草稿)

- 权威范本: 已复核的 `path` (`bf2e6ae1e`, `exec/tape/guests/path_guest.cx`, `tools/check-path-s2.cx`) 与 `driveutil` (`0eccafe14`, `exec/tape/guests/driveutil_guest.cx`, `tools/check-driveutil-s2.cx`)。
- 核心契约摘要:
  - 入口与二进制参数块: `int main(int argc, char **argv)`, `argv[1]` 指向小端 `u64[2] = {data_ptr, length}`, `abi` 字符串驻留 DATA 段。
  - 零宿主系统调用: UTAPEBIN v1.3 `HOST` 段仅允许 CRT 槽 `0 (exit)` 与 `2 (write)` (其余槽号在 portable 路径一律 `embed-portable-host-op-disallowed` 拒绝)。
  - 域、拒绝与每单元既有例外:
    - 合法返回值落 `[0, max_ret]`, 预算受 `budget` 限制, 拒绝输出 `refuse_tag`。
    - `path` 与 `driveutil` 既有契约例外: 当 `!data || length < 1` 或载荷未在 `ZCAP` 内以 NUL 终止时返回 `0` (与原生空/非法路径语义一致); 当 `argc < 2` 或 `path` 收到未知 `op` 时返回哨兵超域值 `BAD_ARG = 2147483646` 触发 `embed-vm-bad-return`。新单元若需偏离统一 `BAD_ARG` 行为, 必须在自身 S2 check 中显式声明并逐例断言。
  - 对拍检查必含: BSS 窗口逐字节比较 (跳过运行期指针字) + BSS 变异先红 + `null-data` 长度边界 + `ZCAP+1` 截断边界 + 本地参考实现 oracle 逐例断言。

## I8: exec/facts/executor-selection.tsv 列顺序、status 词表与实测口径

- 固定 11 列 (与实存 `exec/facts/executor-selection.tsv` 完全一致):
  `target`, `executor`, `tape_dir`, `manifest_key`, `tapemode_key`, `slice_prefix`, `hoststub_bind_sym`, `hoststub_sym`, `run_sym`, `abi_tag`, `status`。
- `executor` 词表: `asm` (仅 `lnx-x86_64`, 需 `tapemode.so`) | `portable` (`tape_run_cx`, 零 `tapemode.so`, `args[8]==0` 强制 CRT-only HOST 槽)。
- 选择输入 `status` 词表 (保持与 `tools/executor-selection-gen.cx:86` 完全一致, 仅允许 2 词, 不在此表引入实测结论):
  - `UNMEASURED`: 初始未准备/未实测状态 (当前六目标行均为 `UNMEASURED`)
  - `PREPARED`: 目标侧材料已按契约准备就绪 (不代表功能或性能 PASS)
- 实测与证明状态存放位置与口径:
  - 任何 S1/S2/S3 实测或证明状态均**不写入** `executor-selection.tsv`, 而是写入绑定候选二进制 SHA-256 与提交号的独立回执 (receipt v3, 如 `lnx-arm64-native` / `osx-m53-s1-parity` / `win-m53-s1-parity` 独立 judge 产物)。
  - **静态生成器检查永不计为运行 (static gen checks never count as a run)**: `--check` / `tape-units-gen` / `executor-selection-gen` 仅证明表与生成物一致, 不可替代同候选原生目标上的实跑回执。
