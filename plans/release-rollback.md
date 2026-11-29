# 0.1.12 发布与撤回

下列为执行前核对表。集成者 cc 使用 `R=partnernetsoftware/unisacc`、`TAG=v0.1.12`、`PREV=v0.1.11`，提交号和 CI 运行号取本版 INDEX 实录。

| 动作 | 执行人 | 执行前检查 | 撤回命令或限制 |
| --- | --- | --- | --- |
| 发布谱系迁移 | cc | 冻结期间独占共享检出。保留引用 `refs/keep/u12-l1-main-0af` 应指向旧 main `0af001155`。核旧远端是新版本分支 tip 的祖先，核 C0b 到新 tip 的线性尾链及 PIK1 | 本地一次性用 `git update-ref refs/heads/main "$NEW_MAIN" "$OLD_MAIN"` 比较并交换。远端用版本分支 tip 以快进方式推进 origin/main。远端尚未推进且本地值仍为新 tip 时，可反向比较并交换并同步检出。远端推进后以前向提交修正 |
| X 推送候选表 | cc | 正式 dry 和打包核验通过，`origin/main == HEAD == REV == candidate.commit`，X 仅含 `release/candidate.tsv` | 推送历史保留。需撤回时在发布 main 执行 `git revert --no-edit "$X"`，核路径后 `dv git push "$NEW_SHA"`。若已有 Y2 或 Y1，先逆序撤回 |
| 建私有草稿并上传资产 | cc | X 已推，G2 资产名称、数量、摘要与正式 pack 一致 | 失败时保留草稿隔离，核 `gh -R "$R" release view "$TAG" --json tagName,isDraft,assets`。保留草稿、标签和资产供取证 |
| 派发候选原生 CI | cc | 草稿读回通过，候选摘要及 X 与派发绑定一致，记录真实运行号 | 在途用 `gh -R "$R" run cancel "$CI_RUN"`。已结束运行及日志保留 |
| Y1 推送证据 | cc | 同候选 CI 成功，证据、说明和裁决已核，Y1 只含发布路径 | 历史保留。需要撤回时在 Y2 之后、X 之前执行 `git revert --no-edit "$Y1"`，核路径后按新提交 SHA 推送 |
| 公开发布并设为 Latest | cc | Y1 已推，同候选 CI 成功，最终公开正文与资产通过门禁 | `gh -R "$R" release edit "$TAG" --draft=true`，再 `gh -R "$R" release edit "$PREV" --latest`。版本号已使用，公开期间的下载不可收回，保留两版标签和资产 |
| 公开读回 | cc | 发布已公开，读回预热仍绑定当前检出和 pack | 只读。若摘要、资产或冒烟不符，按上一行撤回并读回两版，核 `gh api "repos/$R/releases/latest" --jq .tag_name` |
| Y2 推送公开读回证据 | cc | 公开读回成功，裁决重算通过，确认 Y2 绑定同候选 | 历史保留。需撤回时先执行 `git revert --no-edit "$Y2"`，核路径后按新提交 SHA 推送，原始读回证据保留 |
| release-post 安装仓根产品 | cc | 公开读回和 Y2 完成，已备份旧仓根并核 SHA，工具索引已更新 | `sh ./unisacc.com tools/install-ape.cx -- "$REPO" --rollback --write`。核恢复版本、APE SHA 与 `ROOT_CURRENT` |

谱系迁移结果:C0b `d82a76d55`;本地 main 由 `0af001155` 经 update-ref 比较并交换退回远端旧 SHA `eca626eb3`,随后移到尾部尖端 `128f61e87`(与 v0.1.12 同尖,线性尾 4 个提交通过 FREEZE_TAIL);保留引用 `refs/keep/u12-l1-main-0af` 指向 `0af001155`,公开后删除;`origin/main` 与 `origin/v0.1.12` 均快进到 `128f61e87`。devsvc git merge 在索引与 HEAD 不一致时会造出合并提交,本次发生一次(`a54d3a268`),已用同一方式的第二次比较并交换替换,二者树相同。回滚:`git update-ref refs/heads/main 0af001155 128f61e87`(仅限未推送阶段;已推送后只能后续提交修正)。
八条 prior 失败策略绑定已发布 0.1.11 的 APE SHA、同批证据叶 SHA 和到期版本 0.1.13。发布前核最终正文中的弱证据附录，列明弱行仍不能排除候选回归；prior 仍是失败。
依据为发布手册 v2 第 (8) 节、v0.1.11 发布前账本提交 `2ac40636f`、本版暂存的 `rollback.draft.txt` 和 `EV/expected-fail.tsv`。
