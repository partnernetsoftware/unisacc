# v0.1.16 静默窗口缓存清理

由集成者执行。目标取 20.06 GiB，即 21539260990 个可用字节。口径是 12.054 GiB 空缓存规划量、8 GiB 建议保留量和 1 MiB 回执预算再向上取整。列车实际磁盘峰值仍是 UNMEASURED。清理工具的字节数为表观大小，用 df 判定实际可用空间。

## (1) 建立会话并核输入

先暂停调度新的 chain-run、bg-candidate、prerun 及预热子进程，等在途生产者退出。集成者持有整个静默窗口。已有验收租约由属主在读者完成后移除，或等其过期。工具会对每个完整快照持有对应写锁，复核引用类别、冻结行、租约和生产者，并在删除后再探一次生产者。

```sh
REPO=/home/devali/repos/unisacc
TOOLROOT="$REPO/.claude/worktrees/v0.1.16"
CACHE="$(realpath "$HOME/.cache/unisacc")"
TARGET_BYTES=21539260990
EVIDENCE="$REPO/release/evidence/0.1.15"
LOG="$(mktemp -d /tmp/v016-prune-quiet.XXXXXX)"

verify_quiet() {
    current="$(git -C "$REPO" rev-parse HEAD)" || return 1
    main="$(git -C "$REPO" rev-parse refs/heads/main)" || return 1
    test "$current" = "$main" || return 1
    freeze_status="$(git -C "$REPO" status --porcelain -- build/freeze.tsv)" || return 1
    test -z "$freeze_status" || return 1
    test -s "$REPO/build/freeze.tsv" || return 1
    if rg -n '^[^#]' "$REPO/build/freeze.tsv"; then return 1; else test "$?" -eq 1 || return 1; fi
    leases="$(cd "$REPO" && timeout -k 2 15s sh "$TOOLROOT/unisacc.com" "$TOOLROOT/tools/devsvc.cx" -- accept-tree list)" || return 1
    printf '%s\n' "$leases"
    test "$leases" = "$(printf 'OK\taccept-trees\tn=0')" || return 1
    ps -ww -eo pid=,args= >"$LOG/processes.txt" || return 1
    if rg '(^|[ /])([c]hain-run|[b]g-candidate|[p]rerun)([ .-]|$)' "$LOG/processes.txt"; then return 1; else test "$?" -eq 1; fi
}

free_bytes() {
    df -B1 --output=avail "$CACHE" | tail -n 1 | tr -d '[:space:]'
}

git -C "$REPO" rev-parse 'refs/tags/v0.1.15^{commit}'
git -C "$REPO" cat-file -t HEAD:release/evidence/0.1.15
git -C "$REPO" show HEAD:release/evidence/0.1.15/public-readback.txt |
    rg '^# public-readback|^READBACK_STEP (metadata|tag|asset-sha) PASS$'
df -B1 --output=source,avail,target "$CACHE" "$TOOLROOT" /tmp
verify_quiet

```

任一步失败就停止。前置进程清单用于人工核查命令和 PID，执行工具逐参数探测的结果才是删除放行条件。目标适用于 cache 卷。工作卷或临时卷若分离，单独核它们的可用空间。

## (2) 先处理无引用快照并核回执

先跑计划并检查 `CACHE_RETENTION PASS`、`UNREFERENCED` 和 `STALE_PARTIAL`。工具默认同时处理符合条件的过期部分产物。此轮预期无过期部分产物，若计划出现该类则停下重审。只读计划从已提交事实验证发布状态。指定回执目标的选项在执行时使用。

```sh
timeout -k 2 55s sh "$TOOLROOT/unisacc.com" "$TOOLROOT/tools/release-cache-retain.cx" -- \
  --prune --dry-run "$REPO" "$CACHE" snap >"$LOG/01-plan.log" 2>&1
cat "$LOG/01-plan.log"
verify_quiet

```

核对计划并再次检查当前可用空间，达到目标可跳过实删。否则由集成者执行下面这段。

```sh
rc=0
timeout -k 2 55s sh "$TOOLROOT/unisacc.com" "$TOOLROOT/tools/release-cache-retain.cx" -- \
  --prune --execute --record-live-receipt --evidence-version 0.1.15 --maintenance-window \
  "$REPO" "$CACHE" snap >"$LOG/02-unreferenced.log" 2>&1 || rc=$?
cat "$LOG/02-unreferenced.log"
printf 'prune_rc=%s\n' "$rc"

```

执行后按第 (4) 节处理回执。只有 rc 0、回执 COMPLETE 且复测无拒绝才继续。非零退出、部分删除、超时或复核拒绝时保留日志和已有回执，停止并查清原因。

## (3) 复查并按空间缺口决定旧公开版本快照

```sh
verify_quiet
df -B1 --output=source,avail,target "$CACHE" "$TOOLROOT" /tmp
AVAILABLE="$(free_bytes)"
test "$AVAILABLE" -lt "$TARGET_BYTES"

```

若已达到目标，收工。若上段最后一条因低于目标而成功，则先审阅下列计划。第二轮会重新验证无引用快照，并显式纳入旧公开版本引用的快照。若计划出现新的无引用快照，先回第 (2) 节处理。保留最近两个公开版本，保留钉住的条目。无引用和旧公开两轮均由工具重新判类。

```sh
timeout -k 2 55s sh "$TOOLROOT/unisacc.com" "$TOOLROOT/tools/release-cache-retain.cx" -- \
  --prune --dry-run --include-published-old "$REPO" "$CACHE" snap >"$LOG/03-old-plan.log" 2>&1
cat "$LOG/03-old-plan.log"
verify_quiet
test "$(free_bytes)" -lt "$TARGET_BYTES"

```

只在计划通过、复核通过且仍低于目标时执行。

```sh
rc=0
timeout -k 2 55s sh "$TOOLROOT/unisacc.com" "$TOOLROOT/tools/release-cache-retain.cx" -- \
  --prune --execute --record-live-receipt --evidence-version 0.1.15 --maintenance-window --include-published-old \
  "$REPO" "$CACHE" snap >"$LOG/04-published-old.log" 2>&1 || rc=$?
cat "$LOG/04-published-old.log"
printf 'prune_rc=%s\n' "$rc"
verify_quiet
df -B1 --output=source,avail,target "$CACHE" "$TOOLROOT" /tmp

```

按第 (4) 节处理回执。实测仍低于目标就暂停起车，交集成者重新安排。计划字节数和已删除表观字节数不能代替 df。

## (4) 提交回执与故障恢复

逐轮使用 `02-unreferenced.log` 或 `04-published-old.log`。从 `CACHE_PRUNE_LIVE` 的 `file=` 取一个裸文件名，必须匹配 `cache-prune-live-<epoch>-<pid>.tsv`。工具在扫描前创建回执并同步表头，执行结束才追加分类行和终态。没有有效的 `# outcome=` 尾行一律记 UNKNOWN。即使已有表头、分类行或删除前回执，也不能据此判断已删条目或认定没有变更。若终止前无文件名输出，保留原始日志和新建的未完成回执供排查。示例从第一轮取文件名。

```sh
RECEIPT="$(rg -o --no-filename 'file=cache-prune-live-[0-9]+-[0-9]+\.tsv' "$LOG/02-unreferenced.log" | cut -d= -f2)"
printf '%s\n' "$RECEIPT" | rg -x 'cache-prune-live-[0-9]+-[0-9]+\.tsv'
test -f "$EVIDENCE/$RECEIPT" && test ! -L "$EVIDENCE/$RECEIPT"
cat "$EVIDENCE/$RECEIPT"
RUN_ID="$(printf '%s\n' "$RECEIPT" | cut -d- -f4- | cut -d. -f1)"
find "$EVIDENCE" -maxdepth 1 -type f -name "cache-retention-$RUN_ID-*.tsv" -print
git -C "$REPO" status --short -- "release/evidence/0.1.15/$RECEIPT"

```

核对尾行的版本、执行源码 revision、结果和失败计数，再核各类条目数、表观字节和已通过的复核。将该轮新摘要与同 epoch/pid 的逐项删除前回执按列出的明确路径提交。仅出现逐项删除前回执时，不能把它算作已删除。PARTIAL 或 REFUSED 的回执按实际结果保留。`quarantined_unfinished` 表示原路径已经移入隔离区但清理未完成，结果为 PARTIAL。它不计入已删条目或已清理字节。字节溢出记 UNMEASURED，仍保留实际已删条目数。过期部分产物和旧预跑完成删除后的事后静默探测标记为 `not-required`。没有完成删除的类别标记为 `skipped`。已有发布证据原位保留。

清理没有 Git 回滚。若日志显示 partial-quarantine，停止并保留日志给出的隔离目录。仍有完整隔离副本时，在确认原路径空闲、写锁及引用后才恢复原名。已经删除的快照只能从独立的受核验备份恢复，或从发布所绑定的源提交重建，再核对 revision 和快照身份。
