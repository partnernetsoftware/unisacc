# v0.1.16 External Compiler Reference Purge -- Slice A Verbatim Archive (Regenerated)

- Scope: verbatim pre-purge lines from `docs/cx/ref-quickjs.md`, `examples/win/README.md`, `include/stdlib.h`, `include/cx-flat.h`, `plans/q-p-design.md`, and `prd_spec.md` (base `76b2680c5`).
- Status: regenerated replacement for the missing accepted Slice A v2 patch (`f63946b4`); NOT the original `f63946b4` bytes. Landed as `A-docs` (4 active docs + this shared archive INDEX, including the verbatim `include/` quotations below) plus `A-include` (`include/stdlib.h`, `include/cx-flat.h`, and real-generator derived tables, landing first in the v0.1.16 candidate).

## `docs/cx/ref-quickjs.md:195`

```markdown
- (5) 2024-01-13 起 bellard 版支持 cosmopolitan 构建; ng v0.18.0 也加了。与 unisacc.com 的单文件多目标形态最接近的先例在这里。
```

## `examples/win/README.md:175-177`

```markdown
Windows 上要同时支持两条路线：**原生 Win32 libc/DLL**，和**包装出来的 Win POSIX**
（类似 cosmopolitan，但更轻）。实测下来这两条路线不是二选一，而是应该分工——
因为仓库里其实有**三条**互不相同的 Windows 互操作通道，各自的能力上限不同：
```

## `include/stdlib.h:449,533` (inlined in `include/cx-flat.h:2584,2668,4242,4326`)

```c
   Windows (2026-10-26, after Cosmopolitan): open the path and ask GetFinalPathNameByHandleA
   Windows (2026-10-26, after Cosmopolitan): CreateDirectoryA, mode ignored.
```

## `plans/q-p-design.md:7,17`

```markdown
整域分母 609 里混着四种东西:应测且可测(PASS/FAIL 有意义)、应测但缺材料(no-producer)、本平台不适用(平台不适用 15)、尚未实现的源(非 IMPLEMENTED SOURCE 9),以及环境缺失(kernels 多相备料 1、缺主机 tcc 1)。笼统说 "UNKNOWN=0" 会逼人把不适用的批放宽成 PASS 或删掉,违反不缩覆盖。需要一张具名分类让分母诚实。
| env-missing | 环境缺失(主机 tcc、多相备料) | 是 | 补环境或具名退役,到期未补则发布门红 |
```

## `prd_spec.md:58,150,655,801,802,815`

```markdown
**这个实验在证明什么**：一个决策层由确定性神经策略驱动的 C99 编译器（对标 tinycc / `tcc -run`），支持 6 个目标，体积小到离谱。不是"AI 写代码"，恰恰相反——编译器的决策表是**构造/学出来的产物**：可热插拔、形式统一、可穷举验证。**主张是接口统一性，不是体积**（[R-2]；体积主张已被 E-3′ 与 Boniol et al. NFM'26 打掉）。让论点成立的交付物是 §5.3 那张表——旁边摆 `tcc`、裸表、BDD 三条基线，并诚实报告我们输在哪里。

**出货的编译器 `unisacc`（`unisacc.com`）的契约** [S-11] [S-15 C1]——上面是 Python 驱动，这才是用户拿到的东西。每个 flag 与 `tests/cli.sh` 里的一条用例对应；行为对标 cc/tcc，凡有出入处写明：

**I-19** **一个文件带多条 ISA**：macOS 的标准容器是 Mach-O universal（fat）——大端的 slice 描述表 + 各自按页对齐的普通镜像，内核挑 slice，`codesign -f -s -` 会把每个 slice 都签掉。这是多 ISA 主张**诚实的前半**：它是**一个 OS 之内**的多架构；cosmopolitan 那种同时是 ELF / Mach-O / PE 的文件是另一个问题，我们还没做。

| **B-2a** | **对比基线必须写明** | **训练**权重比裸表大（E-3），故其体积主张只能对"手写算法代码"成立；**构造**权重比裸表小 2.19×（E-22），无此限制 | 报告时并列四列：裸表 / 训练权重 / 构造权重 / tcc |
| **B-3** | 对比 tinycc | `size $(which tcc)` 或 tcc 发布二进制 | 记录比值 |

| **S-2 目标** | 一条 tape → 六份镜像，stdout/exit 一致 | 六个目标**在真机上**逐例一致 | **已达**。`unisa fat` 是**一个 OS 内**的多架构；cosmo 式一文件多目标（MZ + shell 自选切片）**已达**，见 S-7 #9；真正同时合法为 ELF/Mach-O/PE 的**单一字节序列**仍未开工 |
```
