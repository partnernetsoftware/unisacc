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
    REL["发布规则: 一候选一类大改\n起链即内容截止,发布期main冻结\n不删tag,回滚见 release/evidence/VER/rollback.txt\nG1 只读 release/evidence/VER/expected-fail.tsv;预跑 allowlist 只管续跑\nprior 证据须为上一版公开 APE 在本版冻结源上实跑 (tools/release-exec.cx prior_compare)\nV17 修复前 release-exec 的 X/Y1/Y2 需集成者手补 (release/evidence/0.1.16/manual-y2.txt)"]
    CUR["当前: v0.2.16 已公开; v0.2.17(冻结 f3294ba3,已解冻)NOT QUALIFIED,不发布(原生 36/42,S3 0/108 为无收据产出,非 deps 主因)\nv0.2.18(冻结 54939f105,候选 7fa2fcc1e,已解冻)NOT QUALIFIED,不发布: 正式矩阵 48090793790 五格两次绿,osx/x86_64 两次超时(stream-pipe 参考单次调用 20 秒内界,可移植执行器下慢机 20.2 秒);依据 fable 2026-12-08,证据 ~/.cache/unisacc/release-evidence/0.2.18/;回滚=恢复冻结行重冻\n下一候选 v0.2.19 = v0.2.18 五项 + osx/x86_64 asm tape 执行器(第六项,配额自 v0.2.16 重算);冻结前置: Intel Mac 原生探针上 65 源参考单次调用连续 3 次 <=12 秒;所有者 2026-12-09 令 cx 模块链接缺陷在本版修(-funit 分编实测 link: multiple definitions of shared_name;模块限定链接名+默认私有导出,ompcdx1 主刀)\nmain 于 2026-12-08 撤回后解冻\n版本序见 build/version-seq.tsv"]
    VSEQ --> CUR
    VSEQ --> REL
    UNV --> REL
    OWN --> VSEQ
    STRAT --> VSEQ
  end

  subgraph S2["2. 协同与提交约束"]
    DEV["devsvc 唯一写与协同入口:\nplans/devsvc.md | tools/devsvc.cx\n读路径直读不经 devsvc\nrelease-post thaw --dry 与 run --dry --step 8 会写 build/freeze.tsv,修复前禁用 (tools/release-post.cx)"]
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
    GATE["证据分层与单一 v3 回执:\ntools/cxlib/receipt.cx (rc_write3/rc_verify)\nLOCAL 证据不得冒充候选结果\next/std 外部包 pin 只用 cx-pkgs origin/main 可达提交 (tools/ext-package-pin.cx)"]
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
    PUB17["v0.1.17 已公开并设为 Latest，Y2 cc448b9c8\nrelease/evidence/0.1.17/INDEX.tsv"]
    PUB --> PUB17
    PUB18["v0.1.18 已公开,Y2 f3bd24db7,2026-12-03T07:09:53Z,真实 CI run 47053938716\n补跑 9 项见 release/evidence/0.1.18/known-reds-and-retries.txt\n预热门 45 秒首次超时,--from-step 5 续跑后 PASS,尚无工具修复\n本机根已升级 82e06751;release-post 默认下载路径沿用旧 build.json commit 8ba191775,root-current 报 commit-mismatch,须加 --layout 重装(待修)"]
    PUB --> PUB18
    PUB19["v0.1.19 已公开并设为 Latest,Y2 8dafa1dbc,2026-12-04T07:44:37Z,候选 F=42ad7b0f0 APE 9182485735a8,CI run 47288299636\n已知红 unit-boundary 7/2 与 realprog 3/0,21 批无产出者未跑,5 批重试后过: release/evidence/0.1.19/known-reds-and-retries.txt\n已知缺口全文: release/notes-0.1.19.md\n事故: 步骤 7 取回标签 v0.1.19 与分支同名,symbolic-ref --short 给 heads/v0.1.19,devsvc 报 unbound,自动回滚为草稿;\n修复 d531640ee 读全引用(先红后绿 check-devsvc-git --cases a2)后重跑 release-exec 通过\n同类未改(不在本路径): tools/freeze-gate.cx 与 freeze-cut.cx 的 rev-parse --abbrev-ref,devsvc-train.cx 的 refname:short\n本机根已升级 91824857;回滚: release/rollback.txt"]
    PUB --> PUB19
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
- **标准库与扩展包不在仓内(cc 2026-12-05)**: `cx/{core,mem,stream,sys,text}` 已删(4fc44cfbd),ext 包随后同法移出;唯一实体在 cx-pkgs(`std/`、`pkgs/`),按 `build/ext-package-pins.tsv` 与 `build/ext-package-files/<pkg>.tsv` 钉住。任何检出或工作树编译前先跑 `sh tools/std-bootstrap.sh`(git archive 钉住提交到 `~/.cache/unisacc/std/<commit>/`,逐文件重哈希,默认 `--copy` 放入被忽略的实文件;找 cx-pkgs 顺序 `$UNISACC_CXPKGS`、`ROOT/../cx-pkgs`、`~/repos/cx-pkgs`)。快照制造者(release-build、release-prep、register、dvqualify、devsvc accept-tree 与启动器固定版本构造、dvmg、commit-own 门根、chain-step、pik1、handoff-check)都在解包后调 `tools/std-materialize.cx -- materialize --root 快照 --copy`;缓存里清单外的文件、已有副本字节不同均拒绝。证据:提交 a33f57a00、4fc44cfbd、72573f615、b78a330e5,验收见各提交说明(根 ident 82a738694cab、三产物逐字节相同)。回滚:`git revert` 删除提交(恢复跟踪镜像)并删 `.gitignore` 里对应行;物化副本与被跟踪镜像字节相同,revert 前先删工作区副本目录以免 untracked 冲突;快照制造者对仍跟踪镜像的提交自动兼容(--snapshot 遇完整跟踪目录 SKIP,--copy 逐行比对相同即通过)。
- **v0.1.14 发布决定(cc2 2026-11-30)**: 已公开,候选 APE `6929841e...`,F2 `5a6befbd9`,CI 46380564733 六目标成功;严格折叠 913/873/19/21/0,19 FAIL 与 21 UNKNOWN 均在 `release/prerun-allowlist-0.1.14.tsv` 与证据表内。(1) W0244 cx-core-run-diff 与 W0263 random-expr 的 `done.Wnnnn` 为人工 MANUAL_RESUME 标记(cc2 授权,过期 1796610000,依据 UNKNOWN rc=3 约 2.1 秒的 MULTIPHASE_REQUIRED/HOST_TOOL_MISSING),非工具产物;随后用显式输入补充 strict-Z91/Z92 取得 PASS,random-expr 为固定版本的旧外部参考编译器路径,0.1.16 切换为 gcc_cx/clang_cx 加 unisacc 的内置预言。证据:`/tmp/cdx-work/postpub/mempalace-W0244-W0263.md`,回滚:删除两个标记与 Z91/Z92 并重折叠。(2) `release-exec` 在版本工作树内 `devsvc git commit --push` 报 `reason=unbound`,X、Y1、Y2 均手工 `git update-ref refs/heads/main NEW OLD` 加 `devsvc git push 完整SHA` 推进,Y2 因此重复三次(1958add1a、8569a7252、f0416f81b),`exec-7-Y2-done` 行为人工补写(备注已标明)。(3) `--baseline` 缺省是 c46-2 旧控制产品,传 0.1.13 APE 会使读回 comm 检查失败并自动回滚为草稿;第 5 步冒烟前 `tool-index --write`,否则根升级被回滚。(4) 冻结窗口内 precommit 的 freeze 门拦 `release/` 路径,需先单独提交 `build/freeze.tsv`。改进候选:release-exec 在无绑定工作树的推进路径、Y2 幂等、baseline 默认值写入预飞文档。


## v0.1.15 发布决定与未验证项

- 发布。v0.1.15 已公开并设为 Latest，标签指向 F `3d2dba6a59a1a12c16b8127a96dac118d0e0d8a1`，公开 APE 为 `89709432eaa6cc2ec85d93af4ce01bafe65243fb01b244fc7e28210a6b827300`。CI 46495732375 对 X 实测 42 PASS，九件资产读回一致。证据见 `release/evidence/0.1.15/INDEX.tsv`、`public-readback.txt` 和 `release-post-state.tsv`。回滚按 `release/rollback.txt` 转草稿并恢复 v0.1.14 为 Latest，保留标签及资产。
- 冻结续期。R `c0a7cfd66` 仅将冻结截止从 1796051006 延至 1796119200，保留 F、候选和 G26。原期限过后 devsvc 拒绝发布路径写入，故集成者获准短开全局 native-fallback，只提交续期行，随后关闭。证据见 R 的 `build/freeze.tsv` 差异和 `release/notes-0.1.15.md`。回滚是关闭 fallback 并恢复写纪律。未完成受控续期时停止后续发布写入。
- 基线和登记。F 缺少已公开 0.1.14 的资产行，W0005 拒绝 previous-public；临时 0.1.2 基线在 W0023 缺少 byte_leaf。B2 自 W0023 在同一 F 目录改用已登记的 0.1.13 环境覆写。R2 `dcf01cb2d` 补入 0.1.14，解决 W0114 与 W0171 的确定性资格输入缺陷。无覆写的 R2 补跑 62 项全过，Z100-Z160、Z163 含 60 个 netregen 和两个登记检查。旧 W 行保留，折叠采用补跑 PASS。证据见 `release/notes-0.1.15.md` 和 `backup-evidence.tsv`。回滚是停止采用补跑折叠并保留原始 W 证据，修复登记后重新核验，不复用 0.1.2 裁决。
- 人工续跑。W0127 和 W0173-W0177 的人工 MANUAL_RESUME 由 cc2 授权，逐窗逐项核对原始诊断、策略行和证据摘要后落标。W0176 的 kernels 缺材料和 W0127 缺少固定版本的外部参考编译器材料由显式输入 Z162/Z161 实测补齐。W0173 因启动策略于 1796060542 到期停机，同证据摘要续发至 1796119200，重启监督器加载策略。旧 netregen 单项到期续发仍要求现场指纹相等。证据见 `release/notes-0.1.15.md`、`prerun-supervise.log` 及 `backup-evidence.tsv` 指向的预跑材料。回滚是保留原严格文件，撤销对应续跑授权并重新判窗。人工标记只授予续跑，不记 PASS。
- 超时与复核。W0160、W0162、W0169、W0219、W0227 八路首轮均在约 58 秒以 rc=124 结束，37 项串行恢复通过。具体子阶段和负载因果未定位。复核窗口不可用时由集成者保持放行控制，依源码与原始收据复核。复核窗口中断的次数、时段和成因未验证。证据见 `release/evidence/0.1.15/prerun-supervise.log` 与 `release/notes-0.1.15.md`。回滚是保持停止点并补足具名复核，不将缺席当批准，不放宽时限。监督归档保留七条临时目录诊断，无个人家目录路径。
- 旧产品对照。七个 prior FAIL 在同一 F 源树用公开 0.1.14 重现，rc、断言和标记一致，两条弱首诊断一致。进程组检查冷启动超时后用热路径实测，旧臂结果保持 FAIL。证据见 `prior-expected-fail.tsv` 和 `expected-fail.tsv`。回滚是撤除不再匹配的 prior 策略并重新分流，禁止改写历史来源身份。
- 打包与发布前检查。p3.pkg 输入取链回执的带 footer 包 `compiler.p4.pkg`，`p3-package.body` 是剥离后的产物。打包取 F，显式快照经双端 SID 核验。旧回滚文本在 Y1 前更新为 v0.1.15 和九件资产。证据见 `chain-promote.txt`、`pack-run.out`、`release/rollback.txt`。回滚是保留失败打包目录，修正输入后重新打包；版本指令过期时暂停 Y1。
- 发布后备份。release-post 第 3 步只校验清单，须先用 release-chain backup-evidence 写模式实备七件，经工具脱敏为 `~/` 后再校验。Step 8 用完整 Y2 和 root-current 校验后解冻，公开旧根备份为 v0.1.14。证据见 `backup-evidence.tsv`、`release-post-state.tsv` 和 `ape-receipt.txt`。回滚是保留备份和冻结状态，校验失败先补证据，根回退按回滚文件实测。
- 推送与索引。冻结期推送显式设 `DEVSVC_OWNER=cc` 与 `UNISACC_INTEGRATOR=cc`，由 prepush 校验所有者，使用 devsvc 按完整 SHA 的第一父顺序发布并远端读回。M 的 `tests/batch-domain-index.tsv` 提交树 blob 为 `d06db0eb4ea48ae0c922e488b7639a90f3417e3a`，路径被忽略导致共享索引保留暂存删除。用提交树或私有索引验 SID 与 blob，X 只提交候选表。证据见 M `5269497d8`、X `0d59a3084` 和 `INDEX.tsv`。回滚是停止推送并比对真实远端、第一父和树对象，保留他人暂存。

## v0.1.20 argv 越界: 启动代码已改为拒绝 (待自举代与六目标验证)

- 修复 (cc 2026-12-04)。三张事实表的 HEADER 在 argc>=4096 时以 rc 2 退出 (无文案, 数组未放大); tests/stages 夹具已用本地开发产品重生成; 批 `argv-bound` (tests/cases/argv_bound/check.cx, 原 check.c 改名) 已登记, 已装产品下为红。
- 已验证。仅 lnx/x86_64 本地开发产品 (scope LOCAL-PARTIAL): -run 与落盘 ELF 在 argc 4095 成功、4096 拒绝; ELF 在 9999 拒绝。其余五目标未实跑 (启动序列为目标无关 tape)。
- 未过。开发产品自身由旧启动代码编出, argc 约 8500 以上仍在编译器进程段错误, 故红灯 9998 一项未绿; 自举代起才可复核。第二代 dev-product 尝试失败 (kern: unknown constructor format; entry: drive.o rc 1)。
- 待办。native-inc 已按新模型 (ns 13439, nq 11186) 重生成, 10/10 匹配; 但 exec/facts/native-hot.tsv 仅改键 (状态号沿用旧剖析, 只影响速度), 冻结前须用剖析内核重测。

## v0.1.20 argv 越界原缺陷记录 (历史)

- 缺陷。启动代码 `_start` 把 argv 指针无上界复制进 `.bss __argvv 32768` (4096 槽)。argc 达到 4096 起覆盖其后的全局数据, argv[argc] 的 NULL 也不再保证; 约 6300 到 7600 起段错误, 阈值随运行浮动 (-run 实测 6340/6341 与 7535/7536, 落盘 ELF 6858/6859)。公开 0.1.18 与 0.1.19 同样崩溃。源头 `exec/facts/parse-constants.tsv` 的 HEADER (经 k2-gen2, k2-libraryenv 的 lm_header_text 进网)。红灯 `tests/cases/argv_bound/check.c -- PRODUCT SCRATCH`, 现为 ARGV_BOUND_FAIL, 未登记批次, 修复时登记。修法方向: 启动时 argc>=4096 明确拒绝, 不放大数组; 需重生成事实表与网并重建产品, 本次未做。
- 决定(2026-12-09): `build/host-toolchain.tsv` 的 `baseline_release` 由 1 调至 2(新增 `tools/hostseed-step.cx:var-ccpath`, `class=release`, `ships=hostseed`, `identity=pinned`, `exit_plan=v0.3-selfhost-no-hostseed`), 同步扩展 `tools/host-toolchain.cx` R1 捕获 `var-ccpath` 变量调用; 回滚办法为撤回该提交并还原基线 1。
- 决定(2026-12-09,依据 fable 冻结时间线复盘 + agy0 身份探针): 自 v0.2.19 起资格绑定内容身份(源树身份 + APE 摘要),不绑定冻结提交。版本列在起链前的编号提交里设好;整链、矩阵、K2(三路并发)、预跑都在冻结前对同一内容身份跑完;冻结提交只改 `build/freeze.tsv` 与 `release/candidate.tsv` 提交列,冻结后只做身份核对、草稿、公开、读回。依据: ccdd90bd9 对 25967a57a 仅这两文件各一行,`seed/ident.c:96` 排除 `release/candidate.tsv`,`tools/ape-pack.cx:756` 只读版本列,故 APE 字节相同。冻结前硬门: 最后一次链驱动工具提交之后有同工具树开发链全绿,此后不改链驱动路径;合入提交上三路 Intel 探针各 <=12 秒;矩阵窗口 main 停推。已知: `~/.cache/unisacc/release-evidence/0.2.18/` 不存在(第 17 行引用失效)。回滚: 恢复先冻结后起链的旧流程。
- 决定(2026-12-09,依据 fable 工具漂移取证): 链驱动工具一律取自 REV(策略 A)。链驱动路径只在 main 改,版本分支不得直接改,经合入 main 获得;整链只消费 REV 内的工具与 `build/chain-phases.tsv`、`build/limits.tsv`;`--tools-root` 覆盖只用于开发链抢修,回执标 qualifies=no,不产生资格证据。起链时活根与 REV 在链驱动路径上不同或活根有未提交改动即拒(chain-driver-skew)。依据: 今晚 kernel-route 修复到不了 v0.2.19、main 的 chain-phases 并行度 8 被 main 自身 candidate-chain(只收 1-4)拒、旧 REV 新输出目录钉活根源码三起故障都出在内层取快照外层取活根的接缝。v0.2.19 尚缺 main 的 revinput/release-exec/chain-run 等,最终候选前须整体合入 main 并跑同工具树开发链。回滚: 恢复混合取法。
- 决定(2026-12-09 晚,依据 fable 主线对齐审计): 策略 A 有例外: v0.2.19 公开前 `tools/candidate-chain.cx` 与 `tools/release-build.cx` 归版本分支所有(执行器身份 v2 收据只在版线,最窄接缝经真实 P3 收据证伪),其余链驱动路径仍归 main。nn 主线纠偏: 自 12-08 起约九成提交落在工具与门禁,nn 迁移完成数 0/72(`build/slice-receipts.tsv` 0 行),分母 81->99 单元;取消 north-star 的 v0.2.19 豁免,每个版本计划至少含 1 个带六目标收据的 nn 迁移单元,v0.2.19 为 m13.o(cx/sys/sha.cx,唯一已裁定迁 VM 字节码的单元);`tools/` 提交占比按周目标不超过 40%;非阻塞的工具打磨排在该单元收据之后。体积不作门(`plans/slice-nn-batch1-design.md` 的 Δpkg<Δslice 判定作废)。证伪: m13 两个工作日内无收据且卡在产线,则下调偏航判断。回滚: 恢复 north-star 豁免。
- 决定(2026-12-10,2:cc / fable): v0.2.19 冻结候选 `501f7b6c3` 未获资格，不公开；预跑仍有 57 窗未跑、139 个失败，且未折叠，不以 known-red 代替通过。撤回冻结，保留唯一 `v0.2.19` 私有草稿；原始预跑备份位置见 `~/.cache/unisacc/review/release-0.2.19/withdrawal.tsv`，旧候选与本候选配对收据见同目录 `quiet-triage/`。回滚条件：24 小时内修复回归且同身份全量清查确认零既有红，按正式流程重新冻结 v0.2.19；不复用旧资格证据。
- 决定(2026-12-10 08:10,2:cc / fable 冻结关键路径): 上条"24 小时内零既有红"改为下列冻结判定(全部满足才冻结,否则顺延一天,不缩范围): (1) 同一内容身份(源树 + APE 摘要)全量清查零未跑窗且已折叠; (2) 红批不超过 8 个,且每个都有 `release-exec` 产出的 v0.2.16 prior_compare 收据,手工配对不算; (3) 六目标矩阵在同一 APE 摘要上绿; (4) 最后一次开发链全绿之后无链驱动路径提交; (5) 发布说明如实写已知缺口。相对 v0.2.16 的新回归(如 devfast 关缓存 6 倍慢化、check-devfast fallback-cache-set 撞 30 秒)在 v0.2.16 上证不出失败,不能算 expected-fail,只能修复或顺延。候选 APE 从 main 加 span r6 加 as-limit 的私有快照并行构造,不等 layer-api 分包与 D3(两者延后 v0.2.20)。12-10 18:00 起 main 不收链驱动路径提交,例外一次须重跑开发链并顺延。第 102 行 m13.o 六目标收据要求维持,如不带须另写改判行。依据 fable 只读评审(本会话),回滚办法: 删除本行即恢复上条。
- 决定(2026-12-10 13:00,2:cc): v0.2.19 冻结顺延,不去掉 m13.o 硬发。m13.o 三次复核均拦(回执 m13-nn、m13-Ua、m13-UaUb、m13-combined):迁移后的壳在产品里会拒绝而原函数恒成功,`cx/driver/unitobj.cx` 丢弃返回值致缓存键静默错误,5 个产品文件仍用 `sys.sha`。裁定不加软件回退(否则原实现仍链入),壳须为全函数(单元必嵌入、燃料按长度、64 位长度、调用者全查返回值),agy0 估 1.5 到 2 天。新冻结判定时点: m13.o 合并补丁过守门且六目标收据齐的当晚,最早 12-12 晚;上条其余五项判定不变,链驱动路径截止相应改为冻结前一日 18:00。span、配对命令、生成门接缝照常今日落库。回滚: m13.o 提前过审则按原 12-11 判定。
- 决定(2026-12-10 晚,2:cc / fable 迁移模板审查): 停 m13.o(仅保留 unitobj 返回值修复),v0.2.19 的 nn 硬发单元改为 m54.o(cellname)。依据: m13 四轮被拦的根因是迁一个单元要手改五处共享物(chain-facts 根行、tape-units 路由、slice-native-verify 的 ORACLE_TABLE、golden 请求、根数字面量 46)而无检查合看;sha 被装载器自身用于校验 tape 块(cx/driver/stream_s1_m1.cx:308),迁移会重入,且输入无界、消费者在缓存键热路径。顺序(agy0,逐单元守门复核): 先一条命令查 memlayout 的 --produce 为何产不出收据(19 单元已路由而收据 0 行);U1 exec/facts/slice-migrate.tsv 加生成器;U2 tools/slice-migrate.cx --check 九条具名拒绝 R1 到 R9;U3 私有 P4 容器夹具与 verify 表驱动分段;U4 用模板迁 m54.o 再 m20.o。先红: 重放 m13-combined 补丁须打出 R1 到 R8。冻结判定第 13:00 条中"m13.o"读作"m54.o",其余不变。回滚: 若 m54.o 用模板仍超三轮,停下重评 VM 与 guest 工具链。
- 决定(2026-12-10 晚,2:cc / fable 冻结可行性): v0.2.19 公开顺延到 12-15(最早),不缩范围,不放宽"至多 8 红、逐红 prior_compare"。依据: 88 复扫 62 红(`~/.cache/unisacc/review/release-0.2.19/census/main-1a5960194-88/verified/explain.tsv`),在途全落后仍约 33 红,其中 OLD_FAIL_DIFF 与 UNOBSERVED 约 16 个不能占名额只能修;88 只是复跑子集,冻结集是同身份全量 `tests/batches.tsv`;0.2.14-0.2.16 没有 expected-fail 账,旧红无账累积。Windows 文件身份原语修复不进本版(转 v0.2.20),发布说明列 Windows 切片收据缺口与 Windows lstat 不报链接两项既有缺陷。同时立两项结构: (1) `build/known-red.tsv` 为红的唯一居所(总额 8,每属主 2,带指纹与到期),落库门对受影响批次核账,账外红即拒;(2) main 每夜全量清查并自动出 prior_compare。证伪: 12-11 12:00 非 OLD_FAIL_SAME 红不超过 4 且 OLD_FAIL_SAME 不超过 12,则按原 12-12 晚。回滚: 恢复 12-12 晚时间表。
- 决定(2026-12-10,2:cc)：Span 单次计划边界从 7 秒改为 20 秒，因为同一计划从每片重算改为每目标独立准备一次，实测 9.1 至 11.5 秒。每目标计划预算由 7 秒乘 4 片的 28 秒降至 20 秒；每片 40 秒和每单元 15 秒不变。PREPARED 只绑定材料，不产生通过结论。回滚时成对撤回计划物料和分片登记，恢复每片 7 秒重算，不复用已封存计划或其通过记录。
- 决定：产品根按目标读取路由事实，不再假定默认源码闭包等于六目标闭包。`tools/check-sixtarget-roots.cx` 对照事实验证替换，计划材料按目标绑定身份。回滚前先验证六目标根和源码身份等价。
- 决定(2026-12-10 晚,项目所有者经 2:cc): 暂停 unisacc 开发与 v0.2.19 发布,候选二普查停止,只保留原始回执,不作资格证据;main 仅由所有者做收尾。nn 臂迁入 `cx` 的 `v0.5.95`(基点 `60be49d64ee0c8e96a6e23377ef70385f5ff4473`),unisacc 冻结源 `00a32678bad39e1785afe5dc8e8632b83c056dc4` 和已装引导器保留为只读对照。依据:先搬产品构造闭包并核等价,不带 devsvc、普查及发布工具链。证据: `~/.cache/unisacc/review/nn-migration-plan.md`、`unisacc.com.build.json` 的 `product_digest=1173ad640ca9c6038ae1993bcc061b2c492efd9122702ada7289ca973dd7ae76` 和 `sources_sha256=1039867958699bdf7cc01fc23746dc03ad2dbed07afadd09765ca7e36d997504`、迁入树 `nn/PROVENANCE.tsv`;按源身份、产物字节、固定输入行为顺序验证,失败即停。回滚:停止迁入构造并保留两仓证据,在 `cx` 前向撤回迁移提交,继续以冻结安装物为对照;只有所有者另行解冻才恢复 unisacc 写入及重新资格验证,不重用已中止普查。
\nv0.2.18(冻结 54939f105,候选 7fa2fcc1e,已解冻)NOT QUALIFIED,不发布: 正式矩阵 48090793790 五格两次绿,osx/x86_64 两次超时(stream-pipe 参考单次调用 20 秒内界,可移植执行器下慢机 20.2 秒);依据 fable 2026-12-08,证据 ~/.cache/unisacc/release-evidence/0.2.18/;回滚=恢复冻结行重冻\n下一候选 v0.2.19 = v0.2.18 五项 + osx/x86_64 asm tape 执行器(第六项,配额自 v0.2.16 重算);冻结前置: Intel Mac 原生探针上 65 源参考单次调用连续 3 次 <=12 秒\nmain 于 2026-12-08 撤回后解冻\n版本序见 build/version-seq.tsv"]
