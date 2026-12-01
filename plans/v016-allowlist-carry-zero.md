# Win/Arm64 放行退出核对

v0.1.15 执行策略 SHA-256 为 14dfe9d613d9aeedf9aa7e2296d1494affaf863cd949881f94b9b6419feb9f90。下表行号对应该策略的第 2 至 11 行，与 v0.1.14 策略的十条 image-class 批次相同。

各行 class 均为 expected-fail，原文 reason 均为 `known image-class expected-fail; fingerprint equals 0.1.13 row; fix targeted v0.1.15`。

| 行 | 批次 | 修复依据 | R2 补测叶 |
|---|---|---|---|
| 2 | netregen-small-win-arm64 | 旧基线 FAIL，R2 PASS | Z105-W0010 |
| 3 | netregen-nested-win-arm64 | 旧基线 FAIL，R2 PASS | Z111-W0016 |
| 4 | netregen-multi-win-arm64 | 旧基线 FAIL，R2 PASS | Z117-W0022 |
| 5 | netregen-module-win-arm64 | 本轮原窗与 R2 均 PASS | Z123-W0028 |
| 6 | netregen-boundary-win-arm64 | 本轮原窗与 R2 均 PASS | Z129-W0034 |
| 7 | netregen-opt-small-win-arm64 | 本轮原窗与 R2 均 PASS | Z135-W0041 |
| 8 | netregen-opt-nested-win-arm64 | 本轮原窗与 R2 均 PASS | Z141-W0047 |
| 9 | netregen-opt-multi-win-arm64 | 本轮原窗与 R2 均 PASS | Z147-W0053 |
| 10 | netregen-opt-module-win-arm64 | 本轮原窗与 R2 均 PASS | Z153-W0059 |
| 11 | netregen-opt-boundary-win-arm64 | 本轮原窗与 R2 均 PASS | Z159-W0065 |

前三条是十条的子集。v0.1.15 的 F 缺 0.1.14 登记，前三条原窗用 0.1.2。R2 增加经公开回读验证的 0.1.14 登记，同一候选十条补测均 PASS。其余七条未做单独的 0.1.2 对照，不能逐条归因。v0.1.16 已有 0.1.15 登记，旧放行表不应复制到新版本；完整资格照跑十条，出现 FAIL 时保留原始证据并重新定因。

发布后的 expected-fail.tsv 已无上述十条。支持撤销的是 v0.1.15 的同候选补测，v0.1.16 候选实跑仍待资格窗口。历史原表与 FAIL 原叶保留。
