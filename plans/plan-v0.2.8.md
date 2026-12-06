# unisacc v0.2.8 开发计划

## 1. 版本定位与硬判据（基于 v0.2.7 实测纠偏）

`v0.2.7` 已打通第一个复杂逻辑单元 `route` 的真实 S3 剥离与双向纯值序列化协议 (`tape_unit_call_bytes_inout`)，但 `readelf -l` 与 `size *.o` 实测揭示了两条关键事实：
(1) `.o` 磁盘大小主要是符号/重定位表，不进最终切片；真正决定 `entry.elf` 体积的是 `size *.o` 的 `.text + .data`（原生 `route.o` `.text` 仅 `12,949 B`，`codec.o` `.text` 仅 `19,750 B`）；
(2) 将 S3 薄桩拆成 `*_m1.cx` (`4,911 B`) + `*_m1_impl.cx` (`11,065 B`) 两个独立 `.o` 会引入重复公共运行库/内联样板 `.text`（合计 `15,976 B`），反超原生 `route.o` `3,027 B`。

因此 `v0.2.8` 动态纠偏为 **双管齐下确保 `entry.elf` 真实净减体积**：
(1) **S3 单单元合并 + 共享编解码瘦胶水**：合并 `route_m1` / `route_m1_impl` 为单编译单元，并把纯值二进制编解码辅助下沉到共享运行时，将单个 S3 单元的胶水 `.text` 压至 `<= 4 KB`；
(2) **按 `.text + .data` 降序迁出高收益纯逻辑大单元**：从 `v0.2.7` `g2/lnx-x86_64/*.o` `size` Top 榜中选取真实 `.text + .data` 最大的纯逻辑单元（`modeldecode.o` `43,451 B`、`driveunits.o` `47,672 B`、`driveroute.o` `60,430 B` 等）升 S3；
(3) **双口径实测验收**：同时记录 `readelf -l` `LOAD 0 FileSiz + LOAD 1 FileSiz`（排除 4KB 页对齐抖动）与 `entry.elf` 总大小，要求 `v0.2.8` 较 `v0.2.7` 真实净减 `>= 30 KB`；六目标原生 CI 6/6 全绿、零 `--no-verify` 照常过门提交并公开发布为 Latest。

## 2. 并行任务拆分

| 任务 ID | 范围与目标 | 写域 | 预期 `.text+.data` 净收益 | 验收命令 |
|---|---|---|---|---|
| U208-1 | S3 胶水瘦身基础设施：在 `cx/driver/stream_s1_m1.cx` 提供共享纯值编解码辅助，合并 `route_m1.cx` + `route_m1_impl.cx` 为单编译单元，消除双 `.o` 冗余 | `cx/driver/stream_s1_m1.cx`, `cx/driver/route_m1.cx`, `cx/driver/route_m1_impl.cx` (归并), `build/tlib-packages.tsv` | `-8 ~ 11 KB` | `check-route-parity` + `SMOKE` |
| U208-2 | 高 `.text` 单元升 S3（第一候选 `modeldecode.o`, `43,451 B`）：编写 `modeldecode_guest.cx` 与单单元 `modeldecode_m1.cx`，通过 portable/asm 双引擎全量对拍 | `exec/tape/guests/modeldecode_guest.cx`, `cx/driver/modeldecode_m1.cx`, `tools/check-modeldecode-parity.cx` | `-35 ~ 39 KB` | `check-modeldecode-parity` + `SMOKE` |
| U208-3 | 高 `.text` 单元升 S3（第二候选 `driveunits.o`, `47,672 B` 或 `driveroute.o`, `60,430 B`，开工首轮按无 I/O 依赖度二选一）：编写对应 guest 与单单元 `m1.cx` 及对拍检查 | 对应 `exec/tape/guests/*_guest.cx`, `cx/driver/*_m1.cx`, `tools/check-*-parity.cx` | `-40 ~ 52 KB` | 对应 `check-*-parity` + `SMOKE` |
| U208-4 | 事实表与派生物合拢：登记 `exec/facts/tape-units.tsv`、`build/chain-facts.tsv`，重算全部派生物并更新 `tools/check-tape-units-gen.cx` | `exec/facts/tape-units.tsv`, `build/chain-facts.tsv`, `tools/check-tape-units-gen.cx` 及派生物 | 合拢新 S3 单元并验收 `entry.elf` 真实净减 | `tape-units-gen --check`, `check-tape-units-gen`, `derive --check` |

## 3. 执行节奏

(1) `v0.2.7` 公开发布与本机 Root 升级完成后，立即新建 `.claude/worktrees/v0.2.8`（分支 `v0.2.8`）；
(2) 第一波并行派发 U208-1、U208-2、U208-3 三个互不相交写域的子代理；
(3) 三项回报验收后执行 U208-4 合拢、照常过门提交、合并 `main`、冻结、跑候选链并实测 `readelf -l` 与 `entry.elf` 体积净减，完成六目标原生 CI 与公开发布。
