# unisacc v0.2.10 开发计划（体系级大迁移 M1：Tape VM L0 Hostcall 桥）

## 1. 战略定位与硬判据

自 `v0.2.10` 起，主线从「逐单元搬家（每版减几十 KB）」升级为 **「体系级大迁移（M1 -> M2 -> M3，目标将六切片从 2.37 MB 压至 < 600 KB）」**：
- **M1 (`v0.2.10`)**：打通跨平台 **Tape VM L0 Hostcall 桥**（复用现有 `args[8]` `tape_disp_fn_t` 与 canonical 37-slot 体系，零破坏现有 S3 单元），并完成首个带文件 I/O 大单元（`src/driveface.cx` `59.7 KB` 或 `cx/compiler/cxmod.cx` `223.5 KB`）S3 迁出与双路径对拍；
- **M2 (`v0.2.11`)**：整层合并 `cx/compiler` + `cx/driver` + `src/` 编排层为统一 **`compiler.tapeslice`**，宿主原生切片只保留 `main()` + APE/P4 装载器 + Tape VM + L0 Hostcall 壳，目标一次净减 `1.5 ~ 1.8 MB`；
- **M3 (`v0.2.12`)**：将统一 `compiler.tapeslice` + L0 Hostcall 壳同步扩面到 `osx/*` 与 `win/*` 四切片。

本版 (`v0.2.10` M1) 发版硬判据：
(1) 新增 `cx/runtime/tape_host_l0.cx`（零 `#include`、零直接 libc、零平台 `#if`，全走 `sy_*`/`mm_*` 与无符号沙箱边界校验），实现 `open(5)/read(1)/write(2)/close(6)/fstat(8)/stat(9)/lseek(10)/mmap(3)/munmap(4)`；
(2) `cx/runtime/tape_exec.cx` 与 `tools/tape/asm/tape_x86_64.S` 同步放行 `slot 9 (stat)` / `slot 10 (lseek)`，`cx/driver/stream_s1_m1.cx` 新增按单元授权字段 `allowed_host_mask`（现有 S3 单元默认 0，零回归）；
(3) 新增 `tools/check-tape-hostcall-l0.cx` 验证 portable (`tape_run_cx` + `tape_host_l0_dispatch`) 与 asm (`tape_run_x86_64` + `hoststub_lnx_x86_64`) 双路径 `open -> fstat -> read -> close` 字节等价及越界指针 `-EFAULT` 拒绝；
(4) 完成首个带 I/O 大单元（优先 `src/driveface.cx` `59.7 KB` 或 `cx/compiler/tapelink.cx` `55.1 KB`，并完成 `cxmod.o` `223.5 KB` 符号盘点）升 S3，实测 `entry.elf` 较 `v0.2.9` 再净减 `>= 35 KB` 且六目标原生 CI 6/6 全绿（不放宽 `1.10` 阈值）。

## 2. 并行任务拆分

| 任务 ID | 范围与目标 | 写域 | 验收命令 |
|---|---|---|---|
| U210-1 | L0 Hostcall 桥与双路径 VM 放行：新建 `cx/runtime/tape_host_l0.cx`，在 `cx/runtime/tape_exec.cx` 与 `tools/tape/asm/tape_x86_64.S` 同步放行 `slot 9/10`，在 `cx/driver/stream_s1_m1.cx` 增加 `allowed_host_mask` 接线 | `cx/runtime/tape_host_l0.cx`, `cx/runtime/tape_exec.cx`, `tools/tape/asm/tape_x86_64.S`, `cx/driver/stream_s1_m1.cx` | `check-tape-hostcall-l0` + 现有 S3 回归 + `SMOKE` |
| U210-2 | 双路径 L0 Hostcall 对拍与越界拒绝探针：新建 `tools/check-tape-hostcall-l0.cx` 及测试 guest，覆盖 `open/fstat/stat/lseek/read/write/close` 与越界 `-EFAULT` | `tools/check-tape-hostcall-l0.cx`, `exec/tape/guests/hostcall_l0_probe.cx` | `check-tape-hostcall-l0` (`failed=0`) |
| U210-3 | 首个带 I/O 大单元 S3 迁出 + `cxmod.o` (223KB) 整层合并符号盘点 | 对应大单元 `*_guest.cx` / `*_m1.cx` / `check-*-parity.cx` | 双引擎对拍 + `entry.elf` 实测净减 >= 35 KB |
