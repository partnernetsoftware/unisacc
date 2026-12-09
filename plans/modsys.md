# modsys:cx 模块系统重设计(v0.2.21 版本线,单类大改)

所有者 2026-12-10 令:对标 Rust 整体重设计,一次切换,不留兼容模式;两臂(unisacc、cx.com)与
gcc/clang 宿主路径同一份规格、同一套共享用例。决定见 D-1210-01、D-1210-02。

## 1 设计(已实测:gcc 11.4、clang 15,`-std=c99 -pedantic-errors`,lnx x86_64)

全部是 C99 pragma,不引入新语法与属性;pragma 必须在本单元首个声明之前、不得在条件编译内。

```
#pragma cx module PATH [prefix NAME]            前缀默认取 PATH 末段
#pragma cx use PATH [as ALIAS] [(ITEM as LOCAL, ...)]
#pragma cx pub NAME, ...                        公开名单,名字必须以"前缀_"开头
#pragma cx pub use PATH                         再导出
#pragma cx pub_pkg NAME, ...                    包内可见
#pragma cx extern_c NAME, ...                   对外 C 接口,不受前缀规则约束
#pragma cx move_only NAME, ...                  只移句柄类型(lint 候选,不在本线)
```

- 符号即记号:公开项在源码里写全名(`fs_read`),链接符号就是它,不做改名。
- 私有:未列 pub 的文件级项,由生成的自身头写 `static` 预声明,按 C99 6.2.2 成为内部链接;
  无插件也是硬保证(伪造原型调用在链接期失败;两模块各有私有 `helper` 不冲突,已实测)。
- `as`:只在使用方生效,使用头里一行 `long ns_read(...) __asm__("sock_read");`,两臂按表本地替换。
- 依赖不传递;只有 `pub use` 把他模块的 pub 项并入本模块公开面。
- 前缀在一次链接全集内唯一,由包索引登记;现有 483 个模块末段零重复(粗测)。
- 废除:`use M::sym`、`export`、`unisa` 拼写、无绑定的旧全局名(E107)。

拒绝码(诊断行 `FILE:LINE: CXM-Ennn 文案`,各路径只比对码与行号):

| 码 | 触发 |
|---|---|
| E101 | 引用非 pub 项(含包外引用 pub_pkg、取不透明类型字段) |
| E102 | 模块或项不存在 |
| E103 | 两个绑定产生同一本地名 |
| E104 | 某条 use 绑定的名字无一被引用 |
| E105 | 本单元标识符与绑定名相同 |
| E106 | pub use 成环或自引 |
| E107 | 旧写法 |
| E108 | 宏体内引用绑定名 |
| E109 | pragma 语法或位置错误 |
| E110 | 公开名单错误(无定义、static、重复、对象、缺前缀) |
| E111 | extern_c 冲突,或两模块前缀相同 |
| E112 | 模块 use 成环 |

生成物:每单元 `UNIT.cxi.h`(自身私有 static 预声明 + 使用方原型,仅 as 行带 asm 标签)与
`UNIT.cxi.tsv`(`kind local module item vis symbol line`,插件与两臂共用)。

## 2 规格与用例形态

- 规格以声明表为源:build/claims/modsys.tsv(id、类别、字面量、状态 CHECKED/CODE_ONLY/PLANNED/
  UNVERIFIED、批次、用例、已验版本、属主),生成器渲染 prd_cx_spec.md 第 3 节,带 `--check`。
- 共享用例落 cx-pkgs `tests/modsys/`:M01..M40 加"pub 名缺前缀""两模块前缀相同""包外调 pub_pkg"
  "伪造私有原型链接失败""两模块同名私有不冲突";每例一列期望码,四路径(cx.com、unisacc、
  gcc+插件、clang+插件)同码;另列无插件宿主的预期行为。

## 3 单元与归属(并行)

| 单元 | 内容 | 主 | 写域 |
|---|---|---|---|
| S0 | 声明表、生成器、prd_cx_spec 第 3 节重写、共享用例 M01..M45 | agy1 | cx-pkgs tests/modsys/、本树 build/claims/、prd_cx_spec.md |
| P0 | 旧写法源码:cx-gcc/cx-clang 种子把 cx.com 编到 g2==g3,双种子 g2 相同 | agy1 | cx 仓 CI |
| R1 | 单源解析器:pragma 解析、绑定、E101..E112、两份生成物;cx/cx0/plan.cx 为源,src/cxmod.c、cx/compiler/cxmod.cx、cx 仓副本为生成物 | agy1 | 本树 cx/cx0/、生成链;cx 仓 src/cxmod.c |
| W1 | 改名总表与重写器:旧全局名 -> 前缀名(sy_read -> fs_read),生成 pub 名单与 use 行;基于 refactor.cx rename,幂等,带 --check;总表是切换前唯一人工评审物 | agy0 | 本树 tools/modsys-rewrite.cx、build/modsys-rename.tsv |
| P1 | nn 臂:词法网吃新 pragma;unisacc 整链能否用外来 stage0(cx.com g2 或 cx-gcc) | agy0 | 只读探查 + 本树 |
| H1 | gcc 与 clang 插件(薄检查器,读 cxi.tsv,判 E101..E104;C++ 是只用 cx 规则的显式例外) | ompcdx3(v0.2.19 公开后) | cx 仓 host/ |
| T1 | 内嵌源码测试与旧文案批次改造;全量前后对比 | ompcdx2(公开后) | 本树 tests/ |

## 4 切换顺序

1. S0 + P0 + P1 并行起步;P0 失败则退回 GEN1 双收方案。
2. R1、W1 并行;R1 过 S0 全部用例(unisacc 与 cx.com 两路)。
3. 私有解包目录里一次转换全部源码,种子编出新产品并装好,再落转换提交(否则仓内工具无可跑产品)。
4. cx.com 先出(g2==g3,双种子),unisacc 再起整链,最后换 cx 仓对 unisacc 的钉。
5. 全批前后对比:批次集合相同、结论相同、覆盖不减。

## 5 证伪

- 两模块各 pub `fs_read`/`sock_read`、各有私有 `helper`:四路径链接并 rc 8。
- 伪造私有原型调用:无插件时链接失败。
- 共享用例四路径码与行号全同;不一致先改规格。
- tools/affected.cx 转换后同输入输出字节相同。
- 未核:Mach-O/PE 上 asm 标签前导下划线;`-Wextra` 下 static 预声明的警告;块作用域遮蔽(M19)与宏体引用(M30)两臂判定一致性。
