# unisacc v0.2.9 开发计划

## 1. 版本定位与硬判据

基于 `v0.2.8` 实测建立的四项 S3 选型硬约束（(1) P4 package 装载之后调用；(2) 单次 VM 指令数 << 2M 零 `warm_ratio` 风险；(3) 零/极少宿主 syscall；(4) 单编译单元瘦胶水 + 共享二进制编解码），本版聚焦迁出 **`deps.o` (`20.36 KB`) + `fwdstub.o` (`16.83 KB`)** 两个后置低预算纯逻辑单元。

本版发版硬判据：
(1) `exec/facts/tape-units.tsv` 新增 `deps` 与 `fwdstub` 两个 S3 单元（`lnx_x86_64=S3`, `lnx_arm64=S3`），全量通过 portable/asm 双引擎对拍、`tape-units-gen --check`、`check-tape-units-gen` 与 `SMOKE 16/0`；
(2) `v0.2.9` 正式候选链 `g2/lnx-x86_64/entry.elf` 与 `readelf -l` 实测较 `v0.2.8` 净减 **>= 20 KB**，且 `POST_PACK_TAPE_VERIFY stream_e3=OK`；
(3) 六目标原生 CI (`candidate-native.yml`) 6/6 全绿（不放宽 `1.10` 阈值），零 `--no-verify` 照常过门提交，完成公开发布为 Latest、Y2 解冻与本机 Root 升级。

## 2. 并行任务拆分

| 任务 ID | 范围与目标 | 写域 | 预期 `.text+.data` 净收益 | 验收命令 |
|---|---|---|---|---|
| U209-1 | `deps.o` (`cx/driver/deps.cx`, `20.36 KB`) 单编译单元 S3 迁出：`cxd_body` 迁入 `exec/tape/guests/deps_guest.cx`，host 单单元 `cx/driver/deps_m1.cx` 仅留 `cxd_default_target` + 末行 `fopen/fwrite/fclose` | `exec/tape/guests/deps_guest.cx`, `cx/driver/deps_m1.cx`, `tools/check-deps-parity.cx` | `-14 ~ 16 KB` | `check-deps-parity` + `SMOKE` |
| U209-2 | `fwdstub.o` (`cx/compiler/fwdstub.cx`, `16.83 KB`) 单编译单元 S3 迁出：纯字符串拼接迁入 `exec/tape/guests/fwdstub_guest.cx`，零 syscall，单单元 `cx/compiler/fwdstub_m1.cx` | `exec/tape/guests/fwdstub_guest.cx`, `cx/compiler/fwdstub_m1.cx`, `tools/check-fwdstub-parity.cx` | `-11 ~ 13 KB` | `check-fwdstub-parity` + `SMOKE` |
| U209-3 | 事实表登记与派生物合拢：更新 `exec/facts/tape-units.tsv`、`build/chain-facts.tsv`、`build/tlib-packages.tsv`、`tools/check-tape-units-gen.cx` 及全部派生物 | 事实表与派生物 | 合拢并实测 `entry.elf` 净减 25-29 KB | `tape-units-gen --check`, `derive --check` |

## 3. 后续路线预览

- **`v0.2.10`**：单版专攻 **`tapegate.o` (`cx/compiler/tapegate.cx`, `75.64 KB`)**，单单元预计净减 **65-70 KB**（零 syscall、零常规编译 `warm_ratio` 影响，需预先调整 `src/drive.cx:571-572` `pm_open` 顺序）。
