# V17-snapshot-reader-lock 设计

本单元在 v0.1.16 公开后实施。目标是让运行中的 chain-run 与 release-cache-retain 对同一快照使用同一把锁。v0.1.16 的静默窗口、生产者探测、冻结与租约检查继续生效。本文只交付设计。

## (1) 获取锁的位置和身份

- `tools/chain-run.cx:812` 的 `ensure_rev_snapshot` 从 `cr_snap` 取得规范快照路径后，先派生 `<snap>.partial.lock`，在读取 `.release-rev` 或 `.chain-snap` 之前取得共享锁。现有快路径在 821 至 825 行，构建锁在 833 至 837 行。复用 `tools/release-cache-retain.cx:named_lock` 所用的同一个文件及 inode 约定。锁文件生命周期独立于快照和部分目录，删除快照时保留锁文件。
- 打开时用 `O_NOFOLLOW`，锁文件须为普通文件。既有 inode 用 lstat、fstat 和加锁后的 lstat 再比对 dev/ino，发现替换则拒绝。开放锁文件创建仅限 `cr_snap` 解析出来的规范目录，使用排他创建或打开现存 inode。一次初始化不能截断已有锁。所有读写者在有持有者时均不得替换锁文件。
- 共享锁内核对完整 40 位 revision、完整快照元数据及现有身份校验。已有完整快照直接交付共享锁 fd。快照确实缺失才释放共享锁，走原归档构造的排他锁，再在排他锁内复查。构造仍先写两个标记，再原子发布目录。发布后回到共享锁时按可能失去排他锁处理，重新核对锁 inode 和完整快照身份，然后才交付路径。遇到半发布、标记不匹配或无法读时具名拒绝。
- 当前 `resolve_tools_root` 在 `ensure_rev_snapshot` 失败后仅凭路径存在再接受一次（`tools/chain-run.cx:883`）。该回退须走同一验锁与身份入口，禁止用它绕过锁冲突。恢复分段及 `repin_tool` 中直接采用旧 `tools_root` 的快路径（1227 行附近）同样适用。对显式 `--tools-root` 和外部候选逐一核实真正读取的受管快照路径。工具根位于其它目录时不为那个目录创建快照锁；读取受管快照的入口仍须取得本锁。

## (2) 持有期、等待界限和兼容

- 锁 fd 随路径交付给 chain-run，覆盖工具身份读取、候选编译、各候选子阶段、rehearse 读，以及最后一个相关子进程回收和最终读校验。分段退出释放，下个分段在任何快照读之前重新获取。成功、拒绝、到期和信号退出均由关闭 fd 或进程退出收口。不要把 fd 无意继承到无关进程。先保存阶段句柄并沿用现有子进程清理；父进程遇 SIGKILL 时仍由维护窗口的生产者探测和现有排他条件兜住可能活着的子进程。
- 用非阻塞 flock 和单调时钟。建议等待至多 **2 秒**，探测间隔最多 **25 毫秒**。上限取各阶段与列车剩余时间的较小值，用已有预算读取逻辑取得恢复分段的剩余量。首次尝试无需等待。EINTR、暂时被占用只用同一截止，永久错误立即拒绝。协调现有 segment/deadline 终态传递，不增加原阶段时限或写出虚假完成回执。超时给出 `snapshot-lock-timeout`，打印所用规范锁路径、revision、耗时和锁模式。
- `candidate-chain` 的 snap 阶段目前还会调用 `chain-step snap`（`tools/candidate-chain.cx:4387`）。`tools/chain-step.cx:505` 先取排他锁，即使只是校验复用也如此。长持有共享锁前必须把该复用分支改成共享锁内做原有完整身份核验，排他锁留给缺失时构造。若子步骤在外层共享锁下请求改写已绑定快照，则具名拒绝，避免自锁。夹具须实际走这条调用链。
- `tools/release-build.cx:1539` 的独立 freeze 路径也会写快照，当前没有在这段取得同一 inode 的排他锁。纳入写者锁审计，独立工具读者和旧二进制在完成迁移前仍受静默窗口约束。单元完成只承诺覆盖已核验入口，禁止据此取消 v0.1.16 清理守卫。

## (3) 验收与变异

用伪缓存、FIFO 或子进程握手，分别记录读者取得锁与真实文件读的时点。由真实排他探针作见证。测试用独立的短等待配置；正式 2 秒上限、冷时限和组进程回收需实测。

| 具名断言 | 负控制 |
| --- | --- |
| snapshot-reader-excludes-prune | 跳过共享锁，或改为另一个锁文件。真实排他锁会在读者窗口拿到，断言红。 |
| snapshot-reader-held-through-child | 在 ensure 返回时或在候选启动前关闭 fd。正在读取的子阶段尚未退出，排他探针提前成功，断言红。 |
| snapshot-two-readers-share | 把共享改成排他。第二个独立读者受第一个阻塞，断言红。 |
| snapshot-writer-wait-bounded | 去掉非阻塞或重置截止，读者超过短限。夹具外限保证清理，且不得把外限杀死当作具名超时。 |
| snapshot-rechecks-inode-and-identity | 在受控的锁转换窗口替换 inode 或完整标记。删掉持锁后复核时，读者接受被替换快照，断言红。 |
| snapshot-no-unlocked-fallback | 恢复仅凭路径存在的回退。排他锁占用时读者返回成功，断言红。 |
| snapshot-resume-and-repin-reacquire | 跳过恢复或 repin 的锁。分别用前一分段已退出、写者随后持锁的夹具，各断言独立红。 |
| snapshot-chain-step-reuse-no-self-lock | 将完成快照的 child 复用退回排他锁。外层真实共享锁下 child 无法复用，断言红。 |
| snapshot-release-after-terminal | 让已退出读者的无关子进程继承 fd。收尾后排他探针仍受阻，断言红。 |

验收同时记录冷缓存归档、已有快照快路径和分段恢复耗时。通过 `tools/check-chain-run*.cx` 的窄分片及 `check-release-cache-retain` 维护窗口负例。真实列车上的锁等待成本、独立读者的覆盖范围和磁盘影响在实现前均为 UNMEASURED。
