# unisacc v0.2.11 开发计划（体系级大迁移 M2：统一 `compiler.tapeslice`）

## 1. 战略定位与硬判据（大迁移完成前仅内部草稿归档、不公开发布）

基于 `v0.2.10` (M1) 已打通的跨平台 Tape VM L0 Hostcall 桥，本版执行 **M2 整层合并**：不再「1 个 `.o` 配 1 个独立 `.tapeslice`」，而是通过统一聚合入口 `exec/tape/guests/compiler_slice_guest.cx` 一次编译打包为单个 `compiler.tapeslice`，宿主侧共享 `TapeSliceCache`（按 `sl_key` 全进程只加载校验一次），直接把超大模块（`cxmod.o` `223.5 KB` + `driveface.o` `59.7 KB` + `driveroute.o` `60.4 KB`）整块迁出！

本版发版硬判据：
(1) `cx/driver/stream_s1_m1.cx` 实现按 `sl_key` 共享的 `TapeSliceCache`，多单元共享同一个 `compiler.tapeslice` 全进程仅解压/CRC/建 ibitmap 一次；
(2) `exec/tape/guests/compiler_slice_guest.cx` 首批聚合 `cx/compiler/cxmod.cx` (`223.5 KB`) + `src/driveface.cx` (`59.7 KB`)，通过 portable + asm 双路径逐字节对拍；
(3) `g2/lnx-x86_64/entry.elf` 实测较 `v0.2.10` 净减 **>= 250 ~ 350 KB**，且 `warm_ratio <= 1.10`。

## 2. 并行任务拆分

| 任务 ID | 范围与目标 | 写域 | 验收命令 |
|---|---|---|---|
| U211-1 | 运行时共享切片缓存 `TapeSliceCache`：在 `cx/driver/stream_s1_m1.cx` 按 `sl_key` 共享解压/校验/ibitmap 实例，支持多逻辑单元共享同一 `compiler.tapeslice`；新建单测 `tools/check-tape-slice-cache.cx` | `cx/driver/stream_s1_m1.cx`, `tools/check-tape-slice-cache.cx` | `check-tape-slice-cache` + `check-tape-hostcall-l0` + `SMOKE` |
| U211-2 | `cxmod.o` (`223.5 KB`) 聚合 guest 与薄转发壳：新建 `exec/tape/guests/compiler_slice_guest.cx`（首批承载 `cxmod` 全部纯逻辑与经 L0 Hostcall 的文件读写）、`cx/compiler/cxmod_m1.cx`（零 raw libc）、`tools/check-cxmod-parity.cx` | `exec/tape/guests/compiler_slice_guest.cx`, `cx/compiler/cxmod_m1.cx`, `tools/check-cxmod-parity.cx` | `check-cxmod-parity` + `size cxmod_m1.o` (目标 <= 25 KB，净减 ~200 KB) |
| U211-3 | `driveface.o` (`59.7 KB`) 薄转发壳与对拍：接入 `compiler_slice_guest.cx`（或在 U211-2 完成后合入），新建 `src/driveface_m1.cx` 与 `tools/check-driveface-parity.cx` | `src/driveface_m1.cx`, `tools/check-driveface-parity.cx` | `check-driveface-parity` + `size driveface_m1.o` |
