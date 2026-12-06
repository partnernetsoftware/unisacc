# unisacc v0.2.12 开发计划（体系级大迁移 M3：六切片全线 S3 扩面）

## 1. 战略定位与硬判据

在 M1（跨平台 Tape VM L0 Hostcall 桥）与 M2（`TapeSliceCache` + `cxmod`/`driveface`/`driveroute`/`tapelink`/`tapegate`/`route` 等超大单元真实升 S3）打通 Linux 双切片瘦身后，本版执行 **M3：将全部已验证 S3 单元同步扩面到 `osx/x86_64`、`osx/arm64`、`win/x86_64`、`win/arm64` 四切片**（借助已就绪的 `portable` 执行器 `tape_run_cx` + `tape_host_l0_dispatch`，不依赖 `tapemode.so`），实现六切片全线大幅瘦身，并在六目标原生 CI 6/6 全绿后统一公开发布！

本版发版硬判据：
(1) `tools/chain-facts-gen.cx` 放开 `osx/x86_64`、`osx/arm64`、`win/x86_64`、`win/arm64` 的 `tape_unit` / `root_target` 校验；
(2) `tools/candidate-chain.cx` / `tools/release-build.cx` 支持 portable 目标打包 `tape/{osx,win}-{x86_64,arm64}/manifest.tsv` 与 `*.tapeslice`（不强依赖 `tapemode.so`）；
(3) 将全部已验证 S3 单元在 `exec/facts/tape-units.tsv` 的 6 个目标列统一升至 `S3`，实测 **六切片全部净减 `>= 250 ~ 350 KB`**，六目标原生 CI (`candidate-native.yml`) 6/6 全绿（不放宽 `1.10` 阈值），正式公开发布为 Latest！

## 2. 并行任务拆分

| 任务 ID | 范围与目标 | 写域 | 验收命令 |
|---|---|---|---|
| U212-1 | 放开 `tools/chain-facts-gen.cx`（L123/131/145）与 `tools/check-tape-units-gen.cx` 的 4 个非 Linux 目标 S3 校验白名单 | `tools/chain-facts-gen.cx`, `tools/check-tape-units-gen.cx` | `chain-facts-gen --check`, `check-tape-units-gen` |
| U212-2 | 补齐 `tools/candidate-chain.cx` / `tools/release-build.cx` 对 portable 目标（`osx/*`, `win/*`）的 `manifest.tsv` + `*.tapeslice` 打包与校验（跳过 `tapemode.so` 强依赖） | `tools/candidate-chain.cx`, `tools/release-build.cx` | `check-candidate-chain`, `SMOKE` |
| U212-3 | 将 `exec/facts/tape-units.tsv` 中已验证 S3 单元扩面至 6 目标 `S3`，重算全部派生物并跑完整六目标候选链 + 六目标原生 CI | `exec/facts/tape-units.tsv` 及派生物 | `tape-units-gen --check`, 6/6 原生 CI PASS |
