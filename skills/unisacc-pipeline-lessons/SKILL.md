---
name: unisacc-pipeline-lessons
description: 把事故或慢点转成产线改进、评估复用与缓存提案、拆解版本墙钟时调用;收录事故到改进的方法与 数据结论(选批洪泛、按身份复用收益、验证下限、三大浪费源、复用边界、devsvc 定位、北极星面板、触发式复盘、常驻顾问)。
---

# 事故到产线改进

## (1) 方法

事故 -> 读发出拒绝的源码行定因 -> 找最便宜拦截点(提交时秒级检查优于整链分钟级发现)-> 造工具或检查并登记批次 -> 记 `prd_mempalace.md`。原因:每次事故都应让同类事故以后在更早、更便宜的地方被拦。

## (2) 数据结论

- 代码关系图边太粗导致选批洪泛:文件级依赖让小改动选中大量无关批次。改进方向是细化到符号或合同级边,而不是扩大并行。
- 按身份复用对 A 类改动(改产品输入本身的改动)合法收益为 0:输入身份变了,缓存全部失效,复用不能也不应命中。复用提案先算 A 类占比再谈收益。
- 一般小改动验证有下限:编译受影响 .cx、跑选中批次、棘轮,这三项不可省;再快只能靠缩小选批,不能靠跳过执行。
- 版本墙钟三大浪费源:(1) 整链因前置未核失败后重起;(2) 等待期空转无人派工;(3) 预跑窗口超窗后整窗重跑而非 resume。
- 复用边界:可复用的是构造产物(按内容身份核过);不可复用的是测试结论。原因:铁律禁止缓存测试结论冒充执行。

## (3) devsvc 定位

devsvc 只做登记与对账层(锁、事件、身份、状态查询),不接管长作业的执行。原因:接管长作业会让常驻服务承担超时与崩溃恢复,违反常驻有截止与自退。

## (4) 北极星指标面板

少量指标看全局:冻结到可发布墙钟、整链一次通过率、小改动从改到绿的时间、空闲窗口分钟数。原因:指标多了没人看,少了才驱动行动。

## (5) 触发式复盘

复盘由事件触发(整链失败、同一失败两次、超过分治时限),不按日程定时。原因:定时复盘常无新事实,浪费时间又稀释注意。

## (6) 常驻顾问与外部笔记

拿不准时开常驻顾问(`Agent(model=fable)`)咨询,结论由编排者自己裁决执行。顾问的长期观察写在仓外笔记,定期把成熟结论提炼进仓内技能或 `prd_mempalace.md`。原因:顾问保持独立视角,但结论必须进唯一协同入口才对别的窗口生效。

## (7) Pin continuation policy before launch

The supervisor loads the allowlist once. Before resuming, verify the table digest, evidence leaf digests, source revision, expiry and authorizer. A policy edit requires a safe restart with the same environment, candidate and output directory. Fresh status checks the disk policy; it does not inspect the old supervisor's memory. For FAIL, compare the actual fingerprint, counts or first diagnostic before authorizing continuation.

## (8) Classify material deferrals from the producer log

For UNKNOWN rc=3, follow the exact window stderr QUALIFY_BATCH_LOG to its final attempt and read DEFERRED. The no-producer class requires a matching producer slug and no RAW row. W0244 MULTIPHASE_REQUIRED and W0263 HOST_TOOL_MISSING did not meet that automatic contract. Route legacy host-tool tests through a pinned explicit input when approved. random-expr uses in-repo gcc_cx, clang_cx and unisacc for three-way differential verification (historical W0263 reference-compiler note archived in archive/external-compiler-purge-a3/a3-2.md).

## (9) Prove cold versus warm and isolate scheduler interference

Retain W0000, W0085, W0112 and W0130 attempts and measure an authorized quiet rerun with the same candidate and unchanged batch limit. W0114 changed from four lanes to one and passed; the specific contested resource remains unverified. W0111 compared warm and cold stderr (7 versus 403 bytes). Use isolated baseline and worker caches, retain exact byte equality, and re-cut when the checker changes (03aaa4095). For product changes to diagnostics or exits, replay the full affected contract before freeze.

## (10) Record every manual marker before continuing

Record the decision, authorizer, expiry, window, batch, reason, source, candidate and exact strict SHA-256 in the ledger entry or its linked receipt before using a hand-written MANUAL_RESUME marker. W0244 and W0263 kept their original rc 3 rows and required explicit supplements. A marker skips a window; it does not qualify it. Retain original evidence and require an approved replay to withdraw a marker.

## (11) Treat UNKNOWN as a release gate evidence obligation

G1 requires a declared no-producer or timeout reason supported by the relevant evidence. The timeout forms are load-wait-timeout, outer-timeout and window-timeout. An arbitrary rc 3 or watchdog stop is insufficient. Reconcile the final strict rows with policy and check their leaf files after folding. Never treat a continuation allowlist as the release policy.

## (12) Put supplements after the original windows

Use a new strict-Znn-*.tsv name sorting after the strict-W*.tsv files, with source, candidate digest and RAW evidence. Preserve the original window files. Fold in filename order and confirm the latest terminal result actually comes from the supplement. For F2, Z91 is the explicit random-expr PASS and Z92 the formal-kernels cx-core-run-diff PASS.

## (13) Catch object key and installed record drift early

The routespan root m26.o collided with a closure key. Use descriptive root keys and require chain-facts-gen --check before starting a chain (111e6c7b7, 977d29054). For post step 5 pass the packed layout with its sibling build record and check the root commit before thaw. v0.1.13 exposed the stale record failure; the v0.1.14 fix is 0dcc3f2f2. Do not infer the live install result from source.

## (14) Recover X by verifying and pushing the exact commit

F2 release-exec logged X commit rc=-1, then X_PUSHED refused a local commit absent on origin. Check whether X already exists before retrying. Verify its sole parent is the approved freeze or pack revision and its only path is the exact candidate table. If the reviewed object exists but the ref is still at the expected old SHA, the integrator can use git update-ref refs/heads/main X OLD under exclusive ownership and reconcile the checkout and index without touching foreign bytes. If HEAD already equals X, skip that update. Push the reviewed full first-parent range with devsvc git push, read origin back, and rerun at X step 1 to record INDEX. F2 recovered at 6dc01c41d; see /tmp/n25/exec.out, exec2.out and exec3.out.
