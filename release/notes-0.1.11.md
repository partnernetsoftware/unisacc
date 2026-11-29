# unisacc 0.1.11 发布说明

0.1.11 是六切片逻辑迁移第二步。macOS 和 Windows 的四个切片启用 S2，Linux arm64 进入密封 S3，driveutil/path 迁移到 S2。本版明确登记各目标的执行器选择，并在 devsvc 中加入发布路径守卫。上一公开版为 0.1.10。

## 真实身份

| 对象 | 身份 |
| --- | --- |
| 正式链提交 C0b | `6ce2e3a525735366a902c20c67adbb871bbaa24c` |
| 冻结基点 C0a | `4bcfe8236dc76178f04697b829254260ed3e7ac9` |
| SOURCES_SID | `e293de5023ddcb9b791c4e0abab319eaf6dc3f2967784745262d18e33b340cee` |
| 候选 APE SHA-256 | `c1b21ca699df3817edfdadd44dfe4dd20ebdbaaafe25b409d8c5248b8fcccb1b` |
| 打包 REV、正式 CI 测试提交 X、公开读回 | PENDING |

## 产品与发布工具改动

(1) 六个 tape 单元在六个目标上形成 36 个明确的路由。Linux 两个目标采用 S3，macOS 和 Windows 的四个目标采用 S2。Linux arm64 密封入口包含 driveargs M1。路由和执行器见 `exec/facts/tape-units.tsv` 与 `exec/facts/executor-selection.tsv`。

(2) driveutil/path 的迁移覆盖路径相关的 S2 单元。devsvc 发布路径守卫保护冻结域和发布入口，集成发布仍依据候选表与发布证据。

## 执行器测量

以下记录绑定上表的同一 APE 摘要。五个目标的实测记录见 `build/executor-measure.tsv`。

| 目标 | 工作流 | 运行编号 | 结果 |
| --- | --- | --- | --- |
| Linux x86_64 | candidate-native.yml | PENDING | PENDING，等待正式打包候选的 CI |
| Linux arm64 | lnx-arm64-native.yml | 46195094480 | PASS |
| macOS x86_64 | osx-m53-s1-parity.yml | 46195085854 | PASS |
| macOS arm64 | osx-m53-s1-parity.yml | 46195085854 | PASS |
| Windows x86_64 | win-m53-s1-parity.yml | 46195090238 | PASS |
| Windows arm64 | win-m53-s1-parity.yml | 46195090238 | PASS |

## 已知问题与未测范围

最终严格折叠共有 894 批，842 批 PASS、29 批 FAIL、23 批 UNKNOWN。G1 另记录 11 条被后续 PASS 取代的原始行。

### 上一公开版对照

> The following batches end FAIL on the v0.1.11 candidate c1b21ca6; on the same test tree the published v0.1.10 (e5c8f24b) fails with the same rc and assertion count: judged not introduced by this version, not a pass

下列 17 批的 prior 声明到期版本均为 0.1.12。返回码和断言数取原始批次行。随发布归档的证据文件名对应 `release/evidence/0.1.11/expected-fail.tsv` 的策略引用。

prior 类以 `release/candidate.tsv` 首父历史中的发布行记录的上一公开 APE SHA 为锚，发布证据目录中的证据文件和策略行以摘要绑定并接受评审，同时改写两者只能由评审发现，代码无法阻止。

| 批次 | rc | 断言数 | 前版证据 |
| --- | ---: | ---: | --- |
| cx-l0-sys-sig | 1 | 33 | prior-first.tsv |
| constexpr-sizeof | 1 | 13 | prior-first.tsv |
| ext-net-httpd | 1 | 173 | prior-second.tsv |
| cx-model-lifetime | 1 | 5 | prior-second.tsv |
| cx-l0-sys-spawn | 1 | 76 | prior-third.tsv |
| bad-package | 1 | 11 | prior-fourth.tsv |
| examples-smoke | 1 | 18 | prior-fourth.tsv |
| unitobj | 1 | 1 | prior-fourth.tsv |
| nets | 2 | 2 | strict-Z11-prior-nets.tsv |

#### 八项弱证据

> candidate regression cannot be excluded

相同结果只覆盖已记录的失败点。五项记录为零条 RAW 断言，三项词域检查各记录一条 RAW 断言，实质覆盖有限。

| 批次 | rc | 断言数 | 前版证据 |
| --- | ---: | ---: | --- |
| cx-model-lifetime-runtime | 1 | 0 | prior-second.tsv |
| cx-process-group-osx | 2 | 0 | prior-second.tsv |
| stream-e1-lex-tokens | 2 | 1 | prior-third.tsv |
| stream-e1-lex-bytes | 2 | 1 | prior-third.tsv |
| stream-e1-lex-refusals | 2 | 1 | prior-third.tsv |
| cx-l0-sys-net | 1 | 0 | prior-third.tsv |
| lower-fnreuse | 1 | 0 | prior-fourth.tsv |
| cx-deflate | 1 | 0 | prior-fifth.tsv |

`nets` 由 `d9fb62851` 接通 PREPARED 准入。两版均报 `net.parse` 第 5 行 `field domain size differs`。候选和前版对应 Z10、Z11。另有两个计数类预期失败，`unit-boundary` 为 7 通过、2 失败，`realprog` 为 3 通过、0 失败，另有 1 项工具拒绝。

### Windows arm64 镜像预期失败

十项延续 v0.1.10，分别为 `netregen-{small,nested,multi,module,boundary}-win-arm64` 和对应的五项 `netregen-opt-{small,nested,multi,module,boundary}-win-arm64`。新旧镜像指纹与 v0.1.10 的策略逐条一致，到期版本顺延至 0.1.12。原反汇编证明缺失，指令级对照为 UNMEASURED。证据见两版的 `release/evidence/<版本>/expected-fail.tsv`。

### 21 个无材料生产者的批次

这些批次记录为 DEFERRED。随发布归档的策略路径为 `release/evidence/0.1.11/expected-unmeasured.tsv`。

| 缺少的材料生产者 | 批次 |
| --- | --- |
| e2reader | cx0-e2 |
| ri-capture | ri-capture |
| ri-consumers | ri-consumers |
| ri-cli | ri-standalone |
| ri-flow-runtime | ri-flow-e3-empty、ri-flow-e3-absent、ri-flow-e3-missing、ri-flow-e3-to-lower |
| p3-pack-ctx | p3-library-members、p3-library-members-cxcodec、p3-library-api、p3-library-members-cxruntime |
| streams-cc | stream-e4-io-cc、stream-prune-io-cc |
| streams-o1 | stream-e4-o1 |
| streams-cc2 | stream-prune-library |
| p3model-material | cx-model-decode |
| illegal-action-package | illegal-action |
| run-comm-new | run-comm |
| sourceless-product | link-sourceless-tu |
| newpp-run | unipp2-reference |

`clock-targets` 和 `source-bom` 的严格窗口为 55 秒，仍记 UNKNOWN。两批均在窗外通过，批次计时分别为 67.820 秒和 66.266 秒，外层墙钟分别为 91.858 秒和 68.246 秒。随发布归档的证据为 `clock-targets-window.tsv`、`source-bom-window.tsv`，批次拆分列入 0.1.12。

### 显式输入补充运行

| 批次 | 材料 | 结果 |
| --- | --- | --- |
| cx-core-run-diff | 正式链 g3 Linux x86_64 kernel，SHA-256 `dc848eddf5c6ea6b71868b959cce580bd1625d991a3d45ef5cac954a0fafc14d` | 候选和 0.1.10 均 PASS，5 项、0 失败；自动准备原记录为 MULTIPHASE_REQUIRED |
| random-expr | 固定 Ubuntu tcc 包，SHA-256 `8c8617f69cdbd8a9efb6ff20a1930d577a4348f41c53bbaa02932c2101c8c1f1` | 候选和 0.1.10 均 PASS；自动准备原记录为 HOST_TOOL_MISSING |

### 冻结期间的受控测试例外

R4a `119baaa30` 和 R4b `3bbd552a6` 修正了三个手写返回标签预言。按 `131b17e92` 的函数局部编号规则，`main` 的首个返回标签为 `__unisacc_Rmain.1`。冻结布局中 `stream-e3-ref`、`interfaces-lnx-x86_64`、`stream-e3-independent` 分别通过 13、279、38 项。两次修正的范围是测试预言和参考输入。

Linux arm64 的密封 S3 没有原 S2 回退。专用工具保留 17 个共同断言，增加两个密封路由和两个独立 S2 探针。原生运行 46195094480 完成 21 项及 v3 收据裁决。独立 S2 探针使用候选编译器构建，密封路由探针覆盖入口行为。交付 APE 嵌入函数的直接观测为 UNMEASURED。恢复常规 `tests/` 入口列入 0.1.12。

Windows 原生 CI 运行 m53 对拍。tape-units S2 表检查由 macOS 与 Linux arm64 运行，Windows 原生未执行该表检查。

## 安装、升级与回退

从同一个发布页面下载 `unisacc.com` 和 `SHA256SUMS`，核对后使用。升级前保留上一版文件。以下命令以已有 `sh` 的环境为例。

```sh
shasum -a 256 -c SHA256SUMS --ignore-missing
sh ./unisacc.com --version
```

版本应为 `unisacc 0.1.11`。仓库 Root 可用 `tools/install-ape.cx` 安装已校验的公开 APE。回退时恢复上一版公开资产并核摘要及版本。公开后的发布撤回流程见 `release/rollback.txt`。

CI-RESULT: PENDING
