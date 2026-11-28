# 接口冻结 Stub: I1 / I4 / I8 (2026-11-28, agyneon3, 11:40 stub; 12:30 终稿只追加)

本文件冻结 v0.1.10 至 v0.1.18 并行单元所依赖的 I1、I4、I8 接口边界。所有字段均以 TAB 分隔、无 `\r`、无引号转义、文件末尾换行。

## I1: exec/facts/tape-units.tsv 列与阶段词表

- 生成器: `tools/tape-units-gen.cx` (`--write` / `--check` / `--emit-chain-rows` / `--sync-chain-facts`)
- 派生产物: `cx/driver/tape_unit_table.cx` (`#pragma unisa module tape_unit_table`) 与 `build/chain-facts.tsv` 的 `root_target` / `tape_unit` 段
- 固定 15 列(只追加, 不可重排既有列):
  1. `unit`: 单元短名 (`[a-z0-9_-]+`, 唯一)
  2. `root_key`: `build/chain-facts.tsv` 中的对象键 (如 `bind.o`, `path.o`, 唯一)
  3. `m1_source`: `src/` 下存在的常规源码文件 (写入 `root_target`)
  4. `guest_source`: 仓内存在的常规 guest 源码文件 (由 `cf_check_routed_guests` 直接消费, 不再用固定模板拼接)
  5. `abi_tag`: DATA 段中的 ASCII ABI 标识 (如 `BINDM1BIN1`, `PATHABI1`)
  6. `guest_sym`: 入口符号 (默认 `main`, `m53` 为 `cxsa_valid`)
  7. `max_ret`: 规范无符号十进制整数, 禁前导零, 域 `[0, 65535]` (超域由运行期判 `embed-vm-bad-return`)
  8. `budget`: 规范无符号十进制整数, 禁前导零, 域 `[1000, 100000000]`
  9. `refuse_tag`: 具名拒绝前缀 (如 `BIND_M1_REFUSE`), 禁止返回裸 `-2`
  10-15. 六目标阶段列: `lnx_x86_64`, `lnx_arm64`, `osx_x86_64`, `osx_arm64`, `win_x86_64`, `win_arm64`

- 阶段词表 (严格枚举, 未知词一律 rc=2 拒绝):
  - `S0`: 仅规划, 无 guest 切片
  - `S1`: 独立 guest 对拍探针已过, 未接入打包
  - `S2`: 已通过纯 guest 对拍 (见 I4), 供目标平台 parity workflow 消费, 未切默认路径
  - `S3`: 权威嵌入运行; **强不变式**: 凡标记 `S3` 的 `(target, unit)` 集合必须与 `build/chain-facts.tsv` 的 `root_target` + `tape_unit` 行**精确集合相等** (多一行或少一行均拒绝), 且正常 APE 打包 (`release-build.cx` / `candidate-chain.cx`) 必须携带对应 `tape/<slug>/manifest.tsv` 与 `<unit>.tapeslice`
  - `not-wired`: 代码已具备路线但构建链尚未接线 (不得标 `S3`)
  - `stay-native`: 经测量判定留原生 (须在 I2 `plans/slice-units.tsv` 记明 re-entry 条件与复测日期)

## I4: 纯 guest 合同 (已审范本, 不起新草稿)

- 权威范本: 已复核的 `path` (`bf2e6ae1e`, `exec/tape/guests/path_guest.cx`, `tools/check-path-s2.cx`) 与 `driveutil` (`0eccafe14`, `exec/tape/guests/driveutil_guest.cx`, `tools/check-driveutil-s2.cx`)。
- 核心契约摘要:
  - 入口与二进制参数块: `int main(int argc, char **argv)`, `argv[1]` 指向小端 `u64[2] = {data_ptr, length}`, `abi` 字符串驻留 DATA 段。
  - 零宿主系统调用: UTAPEBIN v1.3 `HOST` 段仅允许 CRT 槽 `0 (exit)` 与 `2 (write)` (其余槽号在 portable 路径一律 `embed-portable-host-op-disallowed` 拒绝)。
  - 域与拒绝: 合法返回值落 `[0, max_ret]`, 畸形请求返回哨兵超域值 (`BAD_ARG = 2147483646`) 触发 `embed-vm-bad-return`, 预算受 `budget` 限制, 拒绝输出 `refuse_tag`。
  - 对拍检查必含: BSS 窗口逐字节比较 (跳过运行期指针字) + BSS 变异先红 + `null-data` 长度边界 + `ZCAP+1` 截断边界 + 本地参考实现 oracle 逐例断言。

## I8: exec/facts/executor-selection.tsv status 词表与口径

- 固定 11 列: `target`, `executor`, `tape_dir`, `manifest_key`, `tapemode_key`, `slice_prefix`, `hoststub_bind_sym`, `hoststub_sym`, `run_sym`, `abi_tag`, `status`。
- `executor` 词表: `asm` (需 `tapemode.so`, 仅 `lnx-x86_64`) | `portable` (走 `tape_run_cx`, 零 `tapemode.so`, `args[8]==0` 强制 CRT-only HOST 槽)。
- `status` 词表与晋升口径 (只允许以下 5 个词, 禁止未实跑宣称通过):
  - `UNMEASURED`: 尚未在同候选原生目标上取得实跑证据 (默认初值)
  - `S1_PROVED`: 同候选原生目标完成 S1 独立对拍回执 (如 `osx-m53-s1-parity` / `win-m53-s1-parity` 独立 judge PASS)
  - `S2_PROVED`: 同候选原生目标完成全部已登记单元 S2 对拍回执 (含 `check-tape-units-gen` / 单元 S2 check)
  - `S3_NATIVE`: 同候选交付 APE 在原生目标默认路由上直接运行全部内嵌 S3 切片并通过独立 judge (不经 `UNISA_CONTAINER` / `UNISA_EXECUTOR` 覆写, 零 qemu)
  - `BLOCKED`: 已知阻塞 (须在 `prd_mempalace.md` 挂阻塞原因与证据入口)
- 变更规则: 12:30 终稿仅允许追加注释或补充验收示例, 不得更改上述列名、词表名或不变式。
