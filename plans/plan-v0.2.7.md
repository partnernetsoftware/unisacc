# unisacc v0.2.7 迭代计划

## 1. 背景与纠偏
- `v0.2.0` ~ `v0.2.6` 完成了 7 项切片局部热路径优化与 8 个独立 tape guest 双引擎对拍, 但 `exec/facts/tape-units.tsv` 仍停留在 `v0.1.21` 的 8 个单元 (其中仅 4 个在 Linux 两目标为 S3), 其余 91 个单元仍留在原生切片, 六切片体积未实现结构性下降。
- 按项目所有者 2026-12-06 讨论结论, 自 `v0.2.7` 起将主线正式拉回「六切片逻辑真实 S3 迁出 + 剥离原原生实现 + 实测六切片体积下降」, 后续每版均需有真实切片单元升 S3 或真实大体积单元迁出才冻结发版。

## 2. v0.2.7 核心目标与可验收判据

### U207-1 (主线核心): `route.o` (94 KB) 真实升 S3 并从 Linux 双切片剥离原生实现
- **写域**:
  - 新增 `cx/driver/route_m1_impl.cx`、`src/driver/route_m1.cx`
  - 更新 `exec/facts/tape-units.tsv` (新增 `route`, `lnx_x86_64=S3`, `lnx_arm64=S3`, `osx/win=S2`)
  - 更新 `build/chain-facts.tsv` (追加 `lnx/x86_64:route.o` 与 `lnx/arm64:route.o` 的 `root_target` 与 `tape_unit` 行)
  - 重算派生物 (`cx/driver/tape_unit_table.cx` 等, 经 `tape-units-gen --write`、`chain-facts-gen --write`、`derive --write`)
- **可验收判据**:
  (1) `sh ./unisacc.com tools/tape-units-gen.cx -- --check` 退出 0;
  (2) `sh ./unisacc.com tools/chain-facts-gen.cx -- --check` 退出 0;
  (3) `sh ./unisacc.com tools/check-tape-units-gen.cx --` 与 `tools/check-chain-facts-gen.cx --` 退出 0;
  (4) `sh ./unisacc.com tools/derive.cx -- --check` 退出 0;
  (5) 正式候选链 `candidate-chain` 产出的 `g2/lnx-x86_64/route.o` 与 `g2/lnx-arm64/route.o` 由 `route_m1.cx` 编译, `p4_records` 嵌入 `route.tapeslice` (`p4_records >= 12`), 且 `lnx-x86_64`/`lnx-arm64` 切片较 `v0.2.6` 实测体积下降;
  (6) 六目标原生 CI 全绿, `CHECK_V01X_EXIT gaps=0 verdict=GREEN`。

### U207-2 (正交并行): `src/runcache.cx` 热启动去死 SHA256 与环境变量缓存
- **写域**: `src/runcache.cx`
- **优化点**:
  (1) `rc_open`: 仅在 `-c` 路由 (`mode == 5`) 计算 `rc_srcraw` SHA256, 消除所有 `-run` 热启动的死堆分配与死哈希;
  (2) 缓存 `UNISACC_RUN_CACHE`、`UNISACC_RR_DEBUG`、`UNISACC_RR_TIME`、`UNISACC_RUN_CACHE_KEY_OLD`, 消除重复线性扫 `environ`;
  (3) `rc_lookup_kind`: 仅在 `rc_time_on()` 为真时调用 `hs_ns()` (`clock_gettime` syscall);
  (4) `rc_try`: 将循环内 `pp[4097], res[4097]` 提升至循环外共享栈槽。
- **可验收判据**:
  (1) `sh ./unisacc.com tests/run.cx -- --smoke` (`16/0`) 与 `tests/srcshape.cx -- --check` 全绿;
  (2) 改前改后 `-run` 热启动微基准实测耗时下降。

## 3. 后续版本动态路线图 (v0.2.8+)
- **v0.2.8**: 将已过对拍的 `codec.o` (131 KB, `codec_crc` + `codec_inflate`) 与 `tape-units.tsv` 中现有 S2 单元 (`routespan`/`path`/`driveutil`/`modelnumber`) 批量升 S3, 进一步实测缩小 Linux 双切片体积。
- **v0.2.9**: 攻克大体积切片单元 (`cli.o` 251 KB 完整 guest 化升 S3; 调研 `source_frame.cx` 648 KB / `rcident.cx` 529 KB 拆分迁出方案)。
- **v0.2.10+**: 打通 `osx`/`win` 四目标的 APE tape S3 打包接线, 让已升 S3 的全部单元同步在 6 份原生切片中剥离原实现, 实现全六目标体积大幅瘦身, 并推进大体积业务逻辑向 `nn` 权重网与 `tape` 持续迁移。
