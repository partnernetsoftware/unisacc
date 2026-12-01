# cx 包分层与镜像归属

从 v0.1.17 起，`cx-pkgs/std/` 是 sys、mem、text、core、stream 的上游。unisacc 在 `cx/` 保留逐字节镜像，原有 `cxroot.tsv` 映射和 `build/core-closure.tsv` 保持不变。同步时核对 Git 路径、模式和内容；`cx/text/mem` 与 `cx/core/mem` 保持模式 `120000`，目标字节为 `../mem`。

核心层包括 `cx/sys`、`cx/mem`、`cx/text`、`cx/core`、`cx/runtime`、`cx/stream`、`cx/compiler` 和 `cx/driver`。判定其他包时，核查 `build/core-closure.tsv` 与 `seed/`、`src/`、`include/`、`cx/`、`kernel/`、`exec/` 的实际引用。闭包外且没有保留决策的包归扩展应用层，由本地镜像和离线钉供工具及构造使用。拆分包按 `cxroot.tsv` 最长前缀规则处理。

| 包或路径 | V17 归属 |
| --- | --- |
| `ext/stream/rw.cx`、`ext/textx/deflate.cx` | 永久保留为本仓核心例外。stream.rw 进入产品闭包，deflate 是 `seed/ident.c` 明列的支持输入。 |
| `ext/testx/`、`ext/workspace/driver.cx` | 永久保留为本仓核心基础设施例外。通用 root-walk 仍由 cx-pkgs 的 workspace.cxrootwalk 提供。 |
| `os`、`path`、`net`、`fsx`、`textx` | 扩展包，钉为 `chain`，沿用本仓镜像路径。textx 清单排除本仓核心 deflate。 |
| `crypto` | v0.1.17 保留现有库。采用 cx-pkgs 字节及链范围包钉的工作延至 v0.1.18。上游含行为变化和新 sha512.cx，清单生成器与离线验证器仍需新增 crypto 映射。 |
| `sysx` | `pkgs/sysx` 对应 `ext/sysx`，钉为 `kernel`，供 `tools/cxlib/netpack.cx` 使用。六个车道 A 别名只在本地保留，并从包清单排除。 |
| `net-httpd` 拆分 | 延至 v0.1.18。v0.1.17 沿用 `ext/net/httpd.cx`，不纳入上游拆分提交 7b4d3f8。 |

钉住的上游提交必须可从 cx-pkgs main 到达。发布前的本地占位号不作为最终钉值。unisacc 侧 `build/ext-package-pins.tsv` 登记包、上游仓、非全零 40 位提交号、两侧路径、清单 SHA256 和范围。`build/ext-package-files/<pkg>.tsv` 的列依次为 `upstream_relative`、`mirror_relative`、`mode`、`sha256`。常规叶为 `100644`，符号链接摘要覆盖目标字符串。

产品范围仅在同时登记 `mem` 产品包时接受上述两条 mem 链接。链范围的 `fsx/path -> ../path` 依赖对应的专用模式规则。sysx 另外核对本地 `120000` 别名。目录别名 `sys` 的目标是 `../../cx/sys`，`fd.cx`、`guard.cx`、`net.cx`、`poll.cx`、`tty.cx` 各指向该目录的同名叶。内核范围的独立 `pkgs/kernel-asm -> exec/c/asm` 映射仍按 `tools/cxlib/kernelinputs.cx` 精确核对该目录的输入。

`tools/ext-manifest-gen.cx` 以两侧固定提交生成清单，用 `--check FILE` 或 `--compare FILE` 与现有清单逐字节核对。`tools/ext-package-pin.cx` 在绑定的提交和快照上离线校验。默认检查所有登记包并输出 `EXT_PIN_SET`，显式指定 `--scope` 时输出所选范围的 `EXT_PIN_SCOPE_SET`。同步上游镜像须同时更新钉和清单，并验证源身份与受影响检查。
