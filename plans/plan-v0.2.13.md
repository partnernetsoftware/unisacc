# unisacc v0.2.13 开发计划（体系级大迁移 M4：Tape VM 加速与热路径优化）

## 1. 战略定位与发布口径

按项目所有者「末尾偶数版本公开发布、末尾奇数版本内部基线推进」口径，本版为内部基线版本（不公开发布，为下一偶数公开发布版 `v0.2.14` 奠基）。

本版核心目标：攻克 `v0.2.12` 中因解释执行指令数/高频调用而暂保 `S2` 的三个超大单元（`cxmod.o` 223.5 KB、`driveface.o` 59.7 KB、`tapelink.o` 55.1 KB），通过批量调用合并、VM 热指令 inline fast path 与批量内存内置 hostcall，在不放宽 `100M` 预算上限与 `1.10` 性能门的前提下解锁全 6 目标 S3。

## 2. 技术方案（按 ROI 排序）

(1) **ROI-1：`tapelink_m1` 批量合并调用**：将 `tl_unitver`+`tl_unit`+`tl_note_links` 合并为单次 `TLM1_OP_UNIT_ALL`，新增归档批量扫描 `TLM1_OP_AR_SCAN`，将链接期数百次 VM 进出压降至 `<15` 次，状态拷贝量降 95%+。
(2) **ROI-2：VM 热指令 inline fast path**：在 `tools/tape/asm/tape_x86_64.S` 为 `op 21..24` (`load64/store64/loadn/storen`)、`op 29` (`call`)、`op 38` (`frame`) 增加 inline fast path；在 `cx/runtime/tape_exec.cx` 补齐对等 inline fast path 与紧凑 `switch` 分发，所有 S3 单元普惠提速 3x-5x。
(3) **ROI-3：批量内存内置 hostcall (`slot 11..14`)**：在 `tape_exec.cx` 与 `tape_x86_64.S` 内置 `mem_copy`/`mem_cmp`/`mem_chr`/`mem_set`（单次整段边界校验 + 原生循环，零 libc 依赖），将 `cxmod.o`/`driveface.o` 指令数削减 50%-70%，稳落 `100M` 预算内。

## 3. 并行任务拆分

| 任务 ID | 范围与目标 | 写域 | 验收命令与预期 |
|---|---|---|---|
| U213-1 | `tapelink_m1` 批量合并调用并升 6/6 S3 | `src/compiler/tapelink_m1.cx`, `exec/tape/guests/tapelink_guest.cx`, `src/drivelink.cx` | `check-tapelink-parity` PASS；链接期 VM 调用 `<15` 次且产物字节等价 |
| U213-2 | `tape_x86_64.S` 与 `tape_exec.cx` 热指令 inline fast path | `cx/runtime/tape_exec.cx`, `tools/tape/asm/tape_x86_64.S` | `check-tape-hostcall-l0` 与差分测试 PASS；`cxmod`/`driveface` 耗时下降 `>=2.5x` |
| U213-3 | 批量内存 hostcall (`slot 11..14`) + `cxmod`/`driveface`/`tapelink` 全 6 目标 S3 | `cx/runtime/tape_exec.cx`, `tools/tape/asm/tape_x86_64.S`, `exec/facts/tape-units.tsv` 及派生物 | `tape-units-gen --check`, `check-tape-units-gen` 19/19 PASS；`cxmod`/`driveface` 稳落 100M 预算内 |
