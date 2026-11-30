# 记忆宫殿(地图)

本文件是一张 Mermaid 流程图加少量稳定规则,不是过程账本。主体是下方流程图:节点是房间(现状一句加权威入口),连线是依赖与去向;过程、取证、重跑记录不入图,放提交说明、链日志目录或 `archive/`。

- 历史全文归档: `archive/mempalace-flow-2026-11.md` (2026-11-29 移出,原 1-540 行完整保留)、`archive/prd_mempalace-2026-11-23.md`、`archive/prd_mempalace-versions-2026-11-23.md`、`archive/prd_mempalace-2026-11-14.md`。
- 写法规则: 改图只改节点文字或连线,一个节点一句现状加一个入口;只记三类(别人必须遵守的决定、不可逆的对外动作、阻塞发布的未验证项);子代理不提交本文件,主调度只在里程碑改一次。
- 真源指针: 版本序 `build/version-seq.tsv`、未验证项 `build/state-unverified.tsv` (`tools/state-gen.cx` 核对本图锚点与表)、所有者需求 `build/owner-reqs.tsv`、战略层 `build/north-star.tsv` 与 `build/portfolio.tsv`。

```mermaid
flowchart TD
  subgraph S1["1. 真源与版本发布"]
    VSEQ["版本序唯一权威: build/version-seq.tsv\n各版计划: plans/v0.0.NN.md\n发布证据: release/evidence/"]
    UNV["阻塞与未验证项真源:\nbuild/state-unverified.tsv\n校验: tools/state-gen.cx"]
    OWN["所有者需求只降不升:\nbuild/owner-reqs.tsv\n不得静默砍掉或顺延"]
    STRAT["战略层两表:\nbuild/north-star.tsv\nbuild/portfolio.tsv(上限7条)"]
    REL["发布规则: 一候选一类大改\n起链即内容截止,发布期main冻结\n不删tag,回滚见 release/evidence/VER/rollback.txt"]
    VSEQ --> REL
    UNV --> REL
    OWN --> VSEQ
    STRAT --> VSEQ
  end

  subgraph S2["2. 协同与提交约束"]
    DEV["devsvc 唯一写与协同入口:\nplans/devsvc.md | tools/devsvc.cx\n读路径直读不经 devsvc"]
    WRT["分支与提交:\n一分支内一写者,只提交自己路径\n禁 Co-Authored-By/Signed-off-by (tools/cxlib/trailer.cx)"]
    CXLIB["tools.cxlib 版本号:\n落 main 时按 HEAD 现取号\nlayer-api 与 iface-hash 同提交"]
    PMU["premerge-union:\nrelease/candidate.tsv 与 plans/v0.0.*\n固定取分支侧 rule=branch-side-version-slot"]
    PUSH["已知缺口 git push --no-verify:\n可绕过本地钩子与冻结门\n分支直发落库后再开服务端分支保护"]
    DEV --> WRT
    WRT --> CXLIB
    WRT --> PMU
    WRT --> PUSH
  end

  subgraph S3["3. 门、证据与工具护栏"]
    GATE["证据分层与单一 v3 回执:\ntools/cxlib/receipt.cx (rc_write3/rc_verify)\nLOCAL 证据不得冒充候选结果"]
    CHAIN["整链与预跑:\n工具取自 --rev 快照 (check-chain-tool-identity.cx)\n废除 load1 负载门,只用显式并发上限"]
    PRIV["隐私与卫生:\n禁绝对家目录路径 (ratchet no-home-path)\n写仓内文件只用 Edit/Write 或 .cx 工具"]
    LANE["车道归属与 pragma 方向:\napps/csih 与 ujs(论文B)不跨车道直改\n#pragma unisa -> #pragma cx 分阶段置换"]
    GATE --> CHAIN
    CHAIN --> PRIV
    PRIV --> LANE
  end

  subgraph S4["4. 不可逆对外动作与归档索引"]
    PUB["已公开不可撤回版本:\n版本与状态见 build/version-seq.tsv\nRoot 备份: ~/.unisacc-root-backups/ (不可清扫)"]
    HIST["历史决定与归档全文:\narchive/mempalace-flow-2026-11.md (原1-540行)\n含 v0.1.8-v0.1.12 编排决定与旧版本回滚"]
    FAC["门面仓方向(v0.2.x):\npartnernetsoftware/cx 对外门面\n先完成 #pragma cx 全量置换再迁"]
    PUB --> HIST
    FAC --> HIST
  end

  S1 --> S2
  S2 --> S3
  S3 --> S4
```

## 稳定约束速查指针

- **版本与发布**: 跳过号 `0.0.64`、`0.0.69`、`0.0.70`; 整链起链只设 `UNISACC_IDENT_HELPER`,不设 `UNISACC_RUN_CACHE` 与 `UNISACC_CACHE_DIR`; 版本工作树起链前 `unisacc.com` 与 `unisacc.com.build.json` 须为真实副本 (`tools/chain-ready.cx` 前置 12-14)。
- **分支与合并**: `main -> 分支` 只经 merge,`分支 -> main` 只经冻结 merge,禁跨基点 cherry-pick; 共享表与派生表在集成时由 `tools/register.cx` 与 `tools/derive.cx --write` 重算。
- **窗口职责与不变式**: 主调度管派工与裁决; 报告提交须附 `GIT_COMMIT rc=0 commit=<sha>` 与 `git cat-file -t <sha>`; 重复代码按 `tools/dup-census.cx` 测量后决定,不为降数字合并; `agentwork` 已退役到 `archive/agentwork-retire-2026-11/`。
- **产品与架构边界**: 新增拒绝两步走(第 N 版告警清扫,告警连续两版为 0 后单版翻拒绝); TapeRuntime 启动不设校验缓存; 磁带桥接仅暴露 `call_u64`/`fetch_str`/`call_out`; `tier 64/102` VM 单元判定 stay-native (`tools/check-tape-tldce-speed.cx`)。
- **不可逆对外动作**: 已公开版本的 tag 与 release 永不删除,回滚只改回 draft、回指 Latest、前向 `git revert` 并经 `tools/install-ape.cx --rollback` 回装 Root; 历史路径泄露(v0.0.85)不重写历史。详情均在 `archive/mempalace-flow-2026-11.md`。
- **v0.1.14 发布决定(cc2 2026-11-30)**: 已公开,候选 APE `6929841e...`,F2 `5a6befbd9`,CI 46380564733 六目标成功;严格折叠 913/873/19/21/0,19 FAIL 与 21 UNKNOWN 均在 `release/prerun-allowlist-0.1.14.tsv` 与证据表内。(1) W0244 cx-core-run-diff 与 W0263 random-expr 的 `done.Wnnnn` 为人工 MANUAL_RESUME 标记(cc2 授权,过期 1796610000,依据 UNKNOWN rc=3 约 2.1 秒的 MULTIPHASE_REQUIRED/HOST_TOOL_MISSING),非工具产物;随后用显式输入补充 strict-Z91/Z92 取得 PASS,random-expr 为固定版本的旧外部参考编译器路径,0.1.16 切换为 gcc_cx/clang_cx 加 unisacc 的内置预言。证据:`/tmp/cdx-work/postpub/mempalace-W0244-W0263.md`,回滚:删除两个标记与 Z91/Z92 并重折叠。(2) `release-exec` 在版本工作树内 `devsvc git commit --push` 报 `reason=unbound`,X、Y1、Y2 均手工 `git update-ref refs/heads/main NEW OLD` 加 `devsvc git push 完整SHA` 推进,Y2 因此重复三次(1958add1a、8569a7252、f0416f81b),`exec-7-Y2-done` 行为人工补写(备注已标明)。(3) `--baseline` 缺省是 c46-2 旧控制产品,传 0.1.13 APE 会使读回 comm 检查失败并自动回滚为草稿;第 5 步冒烟前 `tool-index --write`,否则根升级被回滚。(4) 冻结窗口内 precommit 的 freeze 门拦 `release/` 路径,需先单独提交 `build/freeze.tsv`。改进候选:release-exec 在无绑定工作树的推进路径、Y2 幂等、baseline 默认值写入预飞文档。
