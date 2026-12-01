# v0.1.16 冻结前延后项对账

报告扫描时读到 24 条 OPEN_DEAD 和 8 条 OPEN_LIVE，共 32 个原账本摘要。版本内容对账固定在 a3f4bf1d683d6b7f2b2f63fb706430888656d697。已逐键用 `git diff --name-only HEAD_OID TREE_OID --` 取原变更路径，再以 `git diff --name-only TREE_OID VERSION_OID -- PATHS...` 对拍模式和字节。路径数写作原变更数/仍不同数。账本摘要是原记录最后一列，重复树和门以不同摘要分开。

内容已合入表示原变更路径在版本树逐字节一致。已替代表示后续落库修订可追到；待验证表示只有差异证据，不能由 OPEN_DEAD 标签推断废弃。全部分类只作审核证据。门的通过仍须取实际验证回执。

| 属主 | 门 | 账本键 SHA-256 | 原树 | 提交 | 报告态 | 分类 | 证据提交 | 路径数 |
|---|---|---|---|---|---|---|---|---|
| omp-ggl-api | derive | 0b3078cf9320bad3ae1b8cc8ef2351b268b392e8305e2c36e7f2bd146a246236 | e5cb5a60a907ec15846381913648fcbbdf321c8f | - | OPEN_LIVE | 待验证 | a3f4bf1d683d6b7f2b2f63fb706430888656d697 | 3/3 |
| cdx-devsvc | derive | bd349f82b8680e00129567b13b46063f664a4b6648bcb576598c0835245f723f | 5ea5bba25deeef55a19986acdfeded578ff829ab | 338c5fcc8587caca0ba3d9bd0a0f041bb81c94bd | OPEN_LIVE | 已替代 | de1cb91b7cb6f5405fa0dc8945ab5617ae0e24ec | 6/4 |
| cdx-devsvc | derive | d7008b4b6306fb4046755c205e4a6e5741dc2c7cf2a4974cc72f7aa569e75dce | 3650153feb0ec1d504a225773e2d87e4a42e6ac1 | de1cb91b7cb6f5405fa0dc8945ab5617ae0e24ec | OPEN_LIVE | 内容已合入 | a3f4bf1d683d6b7f2b2f63fb706430888656d697 | 6/0 |
| cdx-devsvc | derive | 25543ea3b6907af99e09c4145ca3f0cea2803fd83281b4343bd3b23dcbc33073 | 5ae7fd6ce6a90346a68fcea6c9465b252308625c | 7bb06413fcb652b8352942001f4420323b3bc50c | OPEN_LIVE | 内容已合入 | a3f4bf1d683d6b7f2b2f63fb706430888656d697 | 2/0 |
| cdx-devsvc | derive | 0d6e8513755bc60012e5921c513ba1e7ae3d23a1d8f224f115965f396602f7da | 39f3b6ee115783d17e9954ac33ae0e452a03263e | - | OPEN_DEAD | 待验证 | a3f4bf1d683d6b7f2b2f63fb706430888656d697 | 5/4 |
| cdx | derive | 851ffdc1a329d1863ece548f6f4952dd70c8c9623087c2860973f60eb2045cb6 | df3c9c5ca686feb2f92ee2d6ff3a99ad27e676f3 | - | OPEN_DEAD | 已替代 | deb6d1640baac6e3134a6d184daaf956679e5ac8 | 7/1 |
| cdx | genall | a4d93c957ab53548a1c96b431d27cf261a4f90430a8623ca8b294393988c0256 | df3c9c5ca686feb2f92ee2d6ff3a99ad27e676f3 | - | OPEN_DEAD | 已替代 | deb6d1640baac6e3134a6d184daaf956679e5ac8 | 7/1 |
| cdx-devsvc | derive | 9e1405e1309cfddc372b60cdd675d64ab7fec570aa3408c3b6cfe4397917f5f2 | df3d18b9bdd65c8cf0d4d991b936cdf7381f49b2 | - | OPEN_DEAD | 待验证 | a3f4bf1d683d6b7f2b2f63fb706430888656d697 | 7/6 |
| cdx-devsvc | genall | 56ecaf7261dd441acbd1156d3389d470323b12561fe368891217bc131351ac67 | df3d18b9bdd65c8cf0d4d991b936cdf7381f49b2 | - | OPEN_DEAD | 待验证 | a3f4bf1d683d6b7f2b2f63fb706430888656d697 | 7/6 |
| cdx-devsvc | derive | 72c7f8003cff113b38210b47d6641a85c7b33f5fceb90c53bf8becea455ae461 | 86957ef51ecb94cf360514b1b17b371dfd184bad | - | OPEN_DEAD | 待验证 | a3f4bf1d683d6b7f2b2f63fb706430888656d697 | 3/2 |
| cdx | derive | 6b7c5fa0982480ab1065e88e9408ba1723529214999b9b5dec53db03e16fe55a | 8ff19c3725c73112e8c9d0036334c70e2a0f5b86 | - | OPEN_DEAD | 已替代 | deb6d1640baac6e3134a6d184daaf956679e5ac8 | 7/1 |
| cdx | genall | d407f4b3561eab6b149a9020e8c037c1470761fe181cf6cfe2bd23f937d9b3dd | 8ff19c3725c73112e8c9d0036334c70e2a0f5b86 | - | OPEN_DEAD | 已替代 | deb6d1640baac6e3134a6d184daaf956679e5ac8 | 7/1 |
| cdx-devsvc | derive | f7f2bda8664ded70dc95991f9d748a1e59024d0bd993f78909f68c7daaad62bd | 2c77f4ac47ad83331cb040a5db865fd47e64cea5 | - | OPEN_DEAD | 待验证 | a3f4bf1d683d6b7f2b2f63fb706430888656d697 | 5/2 |
| cc3 | derive | b204e9545d92d6e974083a28ddc39974fb29033429a4e4d6f7c635cb2593d689 | 7f7aac56d50dc84ce49fb562836e3b21d149bc81 | - | OPEN_DEAD | 待验证 | a3f4bf1d683d6b7f2b2f63fb706430888656d697 | 6/4 |
| cdx-c | derive | 509d06cd77a083812c0b957d9e177c483510921c00cbff2b2262521dbac0d9fc | cbe188c332e32a1afd7b7df0c97279c23cd0a992 | - | OPEN_DEAD | 待验证 | a3f4bf1d683d6b7f2b2f63fb706430888656d697 | 2/1 |
| cdx-devsvc | derive | 067b14aa9ad935fd45f1bd99e6859b7e6c9ca63fd7e4d0350bbb27223342484f | f6711a9d427a784ca5b9f8977850e08548fd13e6 | - | OPEN_DEAD | 待验证 | a3f4bf1d683d6b7f2b2f63fb706430888656d697 | 3/3 |
| cdx-b | derive | ba797d5b93f47f0f7e625765e199a4150b8bab67d313579e5190334c8080dc68 | fedc25e4ac55cc0c416f5ac8bea99918587a9a1d | - | OPEN_DEAD | 待验证 | a3f4bf1d683d6b7f2b2f63fb706430888656d697 | 4/3 |
| cdx-devsvc | derive | a919defe313b30c480a084d1dfcc16e15a7e0f69705ab2194333b83e41e58543 | d08e26318de58cad9bcfd13aa0b1a185bff51370 | - | OPEN_DEAD | 待验证 | a3f4bf1d683d6b7f2b2f63fb706430888656d697 | 8/3 |
| cdx-devsvc | genall | f872b28497d979f932f7d7b33ae9433933e6814b436aae4974d9bb1b3f2790bb | d08e26318de58cad9bcfd13aa0b1a185bff51370 | - | OPEN_DEAD | 待验证 | a3f4bf1d683d6b7f2b2f63fb706430888656d697 | 8/3 |
| cdx-devsvc | derive | a1b2ca3367e2656ad02b86ca296602c9e8e0ef81b77aef4667589816b1c211b3 | d08e26318de58cad9bcfd13aa0b1a185bff51370 | - | OPEN_DEAD | 待验证 | a3f4bf1d683d6b7f2b2f63fb706430888656d697 | 8/3 |
| cdx-devsvc | genall | 3ca478d6ee280f693490bef43b2299970bbd887d3e5de2a163680ba9667eab5b | d08e26318de58cad9bcfd13aa0b1a185bff51370 | - | OPEN_DEAD | 待验证 | a3f4bf1d683d6b7f2b2f63fb706430888656d697 | 8/3 |
| cc3 | derive | f68096e1e95f8d487120b59bd82351e59885e1e9051fe3abed858370dbb22f7f | d1c59c63f93022ff153ac4a7c50db24d0f90fb0e | - | OPEN_DEAD | 已替代 | 7436895cf2218d2195f652b41e587e652ad14954 | 3/1 |
| cdx-c | derive | f7d17cd6959b723c79f3fb16fa6703096fe0762f9a1b981af0a51ae92f95aea0 | ef17d38381299f56afd1b9741de5ef1386250c5a | - | OPEN_DEAD | 待验证 | a3f4bf1d683d6b7f2b2f63fb706430888656d697 | 3/2 |
| cdx-b | derive | 8f178d579b6b4f9845a79b691bd4a67ad8d6084619a1a01a3a813f13d7144ed0 | e0c0579d19aed293776de5081c7ff0b169d84e8e | - | OPEN_DEAD | 待验证 | a3f4bf1d683d6b7f2b2f63fb706430888656d697 | 3/3 |
| cdx-b | derive | 51f6d18d47861df5e63d857b17f45c2ff3ae1ac4c945957f885c052932fd20e0 | 7590091eb011c2c0c4804f63d432345ec9a95b2b | - | OPEN_DEAD | 待验证 | a3f4bf1d683d6b7f2b2f63fb706430888656d697 | 3/3 |
| cdx-c | derive | 7287a3c9dd1ed253f710d0625599245da22bc3f6a7e81fccfe2f439b2a28dffc | 680209725c9e9cde4ca8233aa5a22fe74a0576f1 | - | OPEN_DEAD | 待验证 | a3f4bf1d683d6b7f2b2f63fb706430888656d697 | 3/3 |
| cdx-b | derive | d8e280413751606aaf6204473bf0bf01a3618a1e6a13dc77be917ecf480d412e | 516b2b5bc8c00bc9ff6ac2bae1be11d053a85f9a | - | OPEN_DEAD | 已替代 | 3ef3c3e7083b11733b9f5d671318ae16a40abe54 | 3/2 |
| cdx-b | derive | b8d498633124f028c080f80cc9ca30ba8ed2069ef7688804cb9f7e27256c6071 | 137be6a2737e7b64250879df9555c6ea593807a1 | - | OPEN_DEAD | 已替代 | 10c7128f97be92835b25f64f17bb1df332da3927 | 3/3 |
| cdx-b | derive | 2aa9b0a4be765fe4bfc5c226a4b1adebc344ad035eb970962aeb9ad629ff7be5 | ff3398e7acccb21c91e13932fafcd93d4692fbf9 | - | OPEN_LIVE | 已替代 | 10c7128f97be92835b25f64f17bb1df332da3927 | 2/1 |
| cdx-b | derive | 3a08418700e849d6bab66616b6901a0899f71219f73170e81e5685aedd33abc0 | c2178b19e9d1673ac5983f5cff88bdef08288244 | - | OPEN_LIVE | 内容已合入 | a3f4bf1d683d6b7f2b2f63fb706430888656d697 | 1/0 |
| cdx-b | derive | d503cf14be87d11fd0191ced123c31cd1476a6af5b5b0fb3fed756195f24ccc8 | a3a915867863b53df8701bfed1f55c3757841dbc | - | OPEN_LIVE | 内容已合入 | a3f4bf1d683d6b7f2b2f63fb706430888656d697 | 1/0 |
| cdx-devsvc | derive | 1405ea8512ca93ce2eb53ec78e0cef946d3f0c0d0bc8b51a662086539608e159 | 9b758ebd287dba0e9c2bd3a2bdb91a35ecb896f3 | - | OPEN_LIVE | 待验证 | a3f4bf1d683d6b7f2b2f63fb706430888656d697 | 2/1 |

Landlock 两株候选的唯一差异是已落库的检查对象声明。产品图刷新候选之后的修订缩小夹具并修改搜索实现。磁盘估算和磁盘栏的后续提交修复批次 marker，估算清单另有包投影更新。工作树迁移候选的后续属主车道修订及批次域声明都在 a3f4bf1d 中；原来先于合并写出的 VERIFIED 记录仍应由看板按验证树和合并绑定，不按时间猜测。

现有入口为 `tools/precommit.cx -- --verify-deferred --gate G`，只写真实 VERIFIED。没有删除或豁免旧键的入口。建议 cdx-devsvc 增加 `devsvc deferred retire --key SHA256 --version 0.1.16 --tip REV --class superseded|landed-content --evidence FILE`。仅集成者可调用，追加哈希链 RETIRED，回执带原键、属主、门、版本、固定版本 tip、证据文件摘要、授权人与时间。提交前核对原键唯一、版本 tip 未移动、证据对应本键、版本最终树已实际通过相关门，且原候选不会再进入版本；同键重放返回已存在，拒绝重复写。看板一次读取已验链的收据，只消费恰好匹配的原键。保留原始 DEFERRED，退休与 VERIFIED 分列，待验证键继续阻断冻结。回滚新工具时忽略退休状态并恢复阻断。
