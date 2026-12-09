/* System V complete generic run lifecycle; no C execution fallback. */
#include "layout.h"
#include "../core.h"
#include "actions.h"
#ifdef _WIN32
#error Windows_x64_binding_not_implemented
#endif
#if defined(NATK_TIME) && !defined(NATK_PROFILE)
#error NATK_TIME_requires_NATK_PROFILE
#endif
#if defined(NATK_DIAG) && (defined(NATK_COUNT) || defined(NATK_PROFILE))
#error NATK_DIAG_requires_its_own_variant
#endif
#ifdef __APPLE__
#define CSYM1(x) _##x
#define CSYM(x) CSYM1(x)
#else
#define CSYM(x) x
#endif
#if (MACHINE_SIZE % 8) != 0 || (RESULT_SIZE % 8) != 0 || PS_SIZE != 64
#error ABI_alignment_or_PS_SIZE_mismatch
#endif
#if OP_ADV != 0 || OP_MARK != 1 || OP_JUMP != 2 || OP_LDI != 3 || OP_COPYW != 4 || OP_ALU != 5 || OP_ALUI != 6 || OP_CMP != 7 || OP_CMPI != 8 || OP_RLD != 9 || OP_BYTE != 45 || OP_C64 != 53 || OP_C64U != 54 || OP_INC != 55 || OP_COUNT != 57
#error Fast_action_dispatch_table_no_longer_matches_actions_h
#endif
#if FRAME_SIZE != 32
#error Fast_action_frame_stride_no_longer_matches_layout_h
#endif
.text
.macro FRAMEP
    movl M_FRAMES+STACK_COUNT(%r12),%edi
    decl %edi
    shlq $5,%rdi
    addq M_FRAMES+STACK_ENTRIES(%r12),%rdi
.endm
/* r10 = action words, r11d = remaining actions, r8d = decoded arity. */
.macro FDISP
    movl (%r10),%eax
    cmpl $OP_COUNT,%eax
    jae Lfa_slow
    leaq Lxrarity(%rip),%r8
    movzbl (%r8,%rax),%r8d
    movslq (%r9,%rax,4),%rax
    addq %r9,%rax
    jmp *%rax
.endm
.macro FNEXT
    leaq 8(%r10,%r8,8),%r10
    decl %r11d
    je Lxrloop
    FDISP
.endm
.p2align 2
Lxrfree_if:
    testq %rdi,%rdi
    je Lxrfree_skip
    jmp CSYM(free)
Lxrfree_skip:
    ret
.p2align 2
Lxrzero:
    movq $0,(%rdi)
    addq $8,%rdi
    subl $8,%ecx
    jne Lxrzero
    ret
.p2align 2
.macro FREE_MEMBER off
    movq \off(%r12),%rdi
    call Lxrfree_if
.endm
.globl CSYM(core_run)
CSYM(core_run):
    pushq %rbx
    pushq %rbp
    pushq %r12
    pushq %r13
    pushq %r14
    pushq %r15
#if defined(NATK_DIAG)
#define NATK_FRAME 440
#elif defined(NATK_PROFILE) || defined(NATK_COUNT)
#ifdef NATK_TIME
#define NATK_FRAME 392
#else
#define NATK_FRAME 376
#endif
#else
#define NATK_FRAME 360
#endif
    subq $NATK_FRAME,%rsp
    movq %rsp,%r12
    movq %rdi,%rbx
    movq %r9,%rbp
    movq %r8,%r13
    movq %rsi,%r14
    movq %rcx,320(%rsp)
    movl %edx,328(%rsp)
    movq %r12,%rdi
    movl $MACHINE_SIZE,%ecx
    call Lxrzero
    movq %rbp,%rdi
    movl $RESULT_SIZE,%ecx
    call Lxrzero
    movq %rbx,M_MODEL(%r12)
    movq %rbp,M_RESULT(%r12)
    movq %r14,M_INPUT(%r12)
    movq %r14,M_X(%r12)
    movl CM_NRG(%rbx),%edi
    incl %edi
    movl $8,%esi
    call CSYM(calloc)
    testq %rax,%rax
    je Lxroom
    movq %rax,M_REGS(%r12)
    leaq M_BLOBS(%r12),%rdi
    leaq Lxrempty(%rip),%rsi
    xorl %edx,%edx
    call CSYM(core_blob_add)
    movq 320(%rsp),%rdi
    call CSYM(strlen)
    movl %eax,%edx
    movq 320(%rsp),%rsi
    leaq M_BLOBS(%r12),%rdi
    call CSYM(core_blob_add)
    movl 328(%rsp),%edi
    incl %edi
    movl $8,%esi
    call CSYM(calloc)
    testq %rax,%rax
    je Lxroom
    movq %rax,M_XATTR(%r12)
    movl 328(%rsp),%ecx
    movq %rcx,M_XN(%r12)
    movq %r14,288(%rsp)
    movq %rax,296(%rsp)
    movq $0,304(%rsp)
    movq %rcx,312(%rsp)
    leaq M_FRAMES(%r12),%rdi
    leaq 288(%rsp),%rsi
    call CSYM(core_frame_push)
#ifdef NATK_DIAG
    movq $0,360(%rsp) /* a structurally matched descriptor rejected its content */
    movq $0,368(%rsp) /* jumps into translated code */
#endif
    call Lnat_find
    movq %rax,352(%rsp)
#ifdef NATK_COUNT
    /* count build (test kernel only, tests/native-count.cx): 368(%rsp) counts jumps into translated code */
    movq $0,368(%rsp)
#endif
#ifdef NATK_PROFILE
    /* profile build: count state entries of every network model with ns >= 100 (see tools/native-profile.cx) */
    movq $0,360(%rsp)
    cmpl $0,CM_ISNET(%rbx)
    je Lnp_none
    movslq CM_NS(%rbx),%rdi
    cmpq $100,%rdi
    jl Lnp_none
#ifdef NATK_TIME
    movl $56,%esi
#else
    movl $8,%esi
#endif
    call CSYM(calloc)
    movq %rax,360(%rsp)
Lnp_none:
#ifdef NATK_TIME
    movq $0,376(%rsp)
#endif
#endif
    xorl %r14d,%r14d
    movl CM_START(%rbx),%r15d
.p2align 4
Lxrloop:
#ifdef NATK_PROFILE
    movq 360(%rsp),%rax
    testq %rax,%rax
    je Lnp_skip
    incq (%rax,%r15,8)
Lnp_skip:
#endif
    /* translated state of a registered, hash-verified model: run it natively (native_x86_64.inc) */
    movq 352(%rsp),%rax
    testq %rax,%rax
    je Lxrstep
    movl (%rax,%r15,4),%ecx
    testl %ecx,%ecx
    je Lxrstep
    addq %rcx,%rax
#ifdef NATK_TIME
    call Lnt_h1
#endif
    movq M_REGS(%r12),%rdx
    movl M_FRAMES+STACK_COUNT(%r12),%edi
    decl %edi
    shlq $5,%rdi
    addq M_FRAMES+STACK_ENTRIES(%r12),%rdi
    movq %rdx,%r15
    movq %rdi,%rbp
    movq FRAME_CURSOR(%rdi),%rbx
#if defined(NATK_DIAG) || (defined(NATK_COUNT) && !defined(NATK_COUNT_INTERP))
    incq 368(%rsp)
#endif
    jmp *%rax
Lxrstep:
#ifdef NATK_TIME
    call Lnt_h0
#endif
    cmpq %r13,%r14
    jge Lxrtimeout
    incq %r14
#if defined(NATK_COUNT) && defined(NATK_COUNT_INTERP)
    /* NATK_COUNT_INTERP (measurement only, with NATK_COUNT): the record's entries field counts steps taken by the
       interpreter instead of jumps into translated code; native steps of the run = steps - entries. */
    incq 368(%rsp)
#endif
Lxr_afterbudget:
    movq CM_PACKED(%rbx),%rsi
    testq %rsi,%rsi
    je Lxrunpacked
    movslq %r15d,%rax
    shlq $6,%rax
    addq %rax,%rsi
    movl PS_MODE(%rsi),%eax
    cmpl $1,%eax
    je Lxrstack
    testl %eax,%eax
    jne Lxrresult
    movq M_FRAMES+STACK_ENTRIES(%r12),%rax
    movl M_FRAMES+STACK_COUNT(%r12),%ecx
    decl %ecx
    shlq $5,%rcx
    addq %rcx,%rax
    movq FRAME_CURSOR(%rax),%rcx
    movl $256,%edx
    cmpq FRAME_END(%rax),%rcx
    jge Lxrkey
    movq FRAME_BYTES(%rax),%rax
    movzbl (%rax,%rcx),%edx
    jmp Lxrkey
Lxrstack:
    movl $-1,%edx
    movl M_STACK+STACK_COUNT(%r12),%eax
    testl %eax,%eax
    je Lxrkey
    decl %eax
    movq M_STACK+STACK_ENTRIES(%r12),%rcx
    movl (%rcx,%rax,4),%edx
    jmp Lxrkey
Lxrresult:
    movq M_R(%r12),%rdx
    movl $256,%eax
    cmpq %rax,%rdx
    cmova %rax,%rdx
Lxrkey:
    /* Inlined transition reading from single 64-byte CorePackedState at (%rsi) */
    movslq %edx,%rdx
    movq PS_RET_OK(%rsi),%rax
    testq %rax,%rax
    je Lxt_noret
    testl %edx,%edx
    js Lxt_noret
    cmpl CM_NS(%rbx),%edx
    jge Lxt_noret
    cmpb $0,(%rax,%rdx)
    je Lxt_noret
    movl PS_RET_SEQ(%rsi),%ecx
    movl %edx,%r15d
    jmp Lxt_dispatch
Lxt_noret:
    cmpl $0,CM_ISNET(%rbx)
    je Lxt_table
    cmpl PS_LO(%rsi),%edx
    jl Lxt_domain
    cmpl PS_HI(%rsi),%edx
    jg Lxt_domain
    movslq PS_BASE_NEXT(%rsi),%r9
    movslq PS_BASE_SEQ(%rsi),%r10
    movl PS_COUNT(%rsi),%r8d
    testl %r8d,%r8d
    je Lxt_bounds
    movq PS_KEYS(%rsi),%rdi
    xorl %r11d,%r11d
Lxt_search:
    cmpl %r8d,%r11d
    jae Lxt_sum
    leal (%r11,%r8),%eax
    shrl $1,%eax
    leal 1(%rax),%ecx
    cmpl (%rdi,%rax,4),%edx
    cmovgel %ecx,%r11d
    cmovll %eax,%r8d
    jmp Lxt_search
Lxt_sum:
    testl %r11d,%r11d
    je Lxt_bounds
    movq PS_NEXT(%rsi),%rcx
    movq PS_SEQ(%rsi),%rdi
Lxt_unit:
    movslq (%rcx),%rax
    movslq (%rdi),%r8
    addq %rax,%r9
    addq %r8,%r10
    addq $4,%rcx
    addq $4,%rdi
    decl %r11d
    jne Lxt_unit
Lxt_bounds:
    cmpq $-1,%r9
    jl Lxt_invalid
    movslq CM_NS(%rbx),%rax
    cmpq %rax,%r9
    jge Lxt_invalid
    testq %r10,%r10
    js Lxt_invalid
    movslq CM_NQ(%rbx),%rax
    cmpq %rax,%r10
    jge Lxt_invalid
    movl %r9d,%r15d
    movl %r10d,%ecx
    jmp Lxt_dispatch
Lxt_table:
    movl PS_MODE(%rsi),%r11d
    movq PS_NEXT(%rsi),%rcx
    movq PS_SEQ(%rsi),%rdi
    cmpl $1,%r11d
    jne Lxt_direct
    movl PS_COUNT(%rsi),%r8d
    movq PS_KEYS(%rsi),%rax
    testl %r8d,%r8d
    je Lxrmissing
Lxt_find:
    cmpl (%rax),%edx
    je Lxt_found
    addq $4,%rax
    addq $4,%rcx
    addq $4,%rdi
    decl %r8d
    jne Lxt_find
    jmp Lxrmissing
Lxt_direct:
    leaq (%rcx,%rdx,4),%rcx
    leaq (%rdi,%rdx,4),%rdi
Lxt_found:
    movl (%rcx),%r15d
    movl (%rdi),%ecx
    jmp Lxt_dispatch
Lxrunpacked:
    movq CM_MODE(%rbx),%rax
    movl (%rax,%r15,4),%eax
    cmpl $1,%eax
    je Lxru_stack
    testl %eax,%eax
    jne Lxru_result
    movq M_FRAMES+STACK_ENTRIES(%r12),%rax
    movl M_FRAMES+STACK_COUNT(%r12),%ecx
    decl %ecx
    shlq $5,%rcx
    addq %rcx,%rax
    movq FRAME_CURSOR(%rax),%rcx
    movl $256,%edx
    cmpq FRAME_END(%rax),%rcx
    jge Lxru_key
    movq FRAME_BYTES(%rax),%rax
    movzbl (%rax,%rcx),%edx
    jmp Lxru_key
Lxru_stack:
    movl $-1,%edx
    movl M_STACK+STACK_COUNT(%r12),%eax
    testl %eax,%eax
    je Lxru_key
    decl %eax
    movq M_STACK+STACK_ENTRIES(%r12),%rcx
    movl (%rcx,%rax,4),%edx
    jmp Lxru_key
Lxru_result:
    movq M_R(%r12),%rdx
    movl $256,%eax
    cmpq %rax,%rdx
    cmova %rax,%rdx
Lxru_key:
    movl $-1,280(%rsp)
    movl $0,284(%rsp)
    movq %rbx,%rdi
    movl %r15d,%esi
    leaq 280(%rsp),%rcx
    leaq 284(%rsp),%r8
    call CSYM(core_transition)
    movq %rax,RESULT_REASON(%rbp)
    testq %rax,%rax
    jne Lxrtransitionbad
    movl 280(%rsp),%r15d
    movl 284(%rsp),%ecx
Lxt_dispatch:
    testl %r15d,%r15d
    js Lxrmissing
    movq CM_QOFF(%rbx),%rax
    movslq (%rax,%rcx,4),%r10
    shlq $3,%r10
    addq CM_QA(%rbx),%r10
    movq CM_QLEN(%rbx),%rax
    movl (%rax,%rcx,4),%r11d
    testl %r11d,%r11d
    jle Lxrloop
    movq M_REGS(%r12),%rsi
    leaq Lfa_tab(%rip),%r9
    FDISP
Lfa_ADV:
    FRAMEP
    incq FRAME_CURSOR(%rdi)
    FNEXT
Lfa_MARK:
    FRAMEP
    movq FRAME_CURSOR(%rdi),%rax
    movq 8(%r10),%rcx
    movq %rax,(%rsi,%rcx,8)
    FNEXT
Lfa_JUMP:
    movq 8(%r10),%rax
    movq (%rsi,%rax,8),%rax
    FRAMEP
    movq %rax,FRAME_CURSOR(%rdi)
    FNEXT
Lfa_LDI:
    movq 16(%r10),%rax
    movq 8(%r10),%rcx
    movq %rax,(%rsi,%rcx,8)
    FNEXT
Lfa_COPYW:
    movq 16(%r10),%rax
    movq (%rsi,%rax,8),%rax
    movq 8(%r10),%rcx
    movq %rax,(%rsi,%rcx,8)
    FNEXT
Lfa_RLD:
    movq 8(%r10),%rax
    movq (%rsi,%rax,8),%rax
    movl $256,%ecx
    cmpq %rcx,%rax
    cmova %rcx,%rax
    movq %rax,M_R(%r12)
    FNEXT
Lfa_INC:
    movq 8(%r10),%rax
    movl (%rsi,%rax,8),%edx
    incl %edx
    movq %rdx,(%rsi,%rax,8)
    FNEXT
Lfa_BYTE:
    xorl %eax,%eax
    FRAMEP
    movq FRAME_CURSOR(%rdi),%rcx
    cmpq FRAME_END(%rdi),%rcx
    jge Lfa_BYTEw
    movq FRAME_BYTES(%rdi),%rdx
    movzbl (%rdx,%rcx),%eax
Lfa_BYTEw:
    movq 8(%r10),%rcx
    movq %rax,(%rsi,%rcx,8)
    FNEXT
Lfa_CMPI:
    movq 8(%r10),%rax
    movq (%rsi,%rax,8),%rcx
    movq 16(%r10),%rdx
    xorl %eax,%eax
    xorl %edi,%edi
    cmpq %rdx,%rcx
    setge %al
    setg %dil
    addq %rdi,%rax
    movq %rax,M_R(%r12)
    FNEXT
Lfa_CMP:
    movq 8(%r10),%rax
    movq (%rsi,%rax,8),%rcx
    movq 16(%r10),%rdx
    movq (%rsi,%rdx,8),%rdx
    xorl %eax,%eax
    xorl %edi,%edi
    cmpq %rdx,%rcx
    setge %al
    setg %dil
    addq %rdi,%rax
    movq %rax,M_R(%r12)
    FNEXT
Lfa_CMPU:
    movq 8(%r10),%rax
    movq (%rsi,%rax,8),%rcx
    movq 16(%r10),%rdx
    movq (%rsi,%rdx,8),%rdx
    xorl %eax,%eax
    xorl %edi,%edi
    cmpq %rdx,%rcx
    setae %al
    seta %dil
    addq %rdi,%rax
    movq %rax,M_R(%r12)
    FNEXT
Lfa_ALUI:
    movl 8(%r10),%edi
    movq 24(%r10),%rax
    movq 32(%r10),%rdx
    movq (%rsi,%rax,8),%rsi
    jmp Lfa_alucall
Lfa_ALU:
    movl 8(%r10),%edi
    movq 24(%r10),%rax
    movq 32(%r10),%rdx
    movq (%rsi,%rdx,8),%rdx
    movq (%rsi,%rax,8),%rsi
Lfa_alucall:
    movq %r10,336(%rsp)
    movl %r8d,344(%rsp)
    movl %r11d,348(%rsp)
    call CSYM(core_alu32)
    movq 336(%rsp),%r10
    movl 344(%rsp),%r8d
    movl 348(%rsp),%r11d
    movq M_REGS(%r12),%rsi
    leaq Lfa_tab(%rip),%r9
    movq 16(%r10),%rcx
    movq %rax,(%rsi,%rcx,8)
    FNEXT
Lfa_slow:
    movq %r10,336(%rsp)
    movl %r11d,348(%rsp)
    movq %r12,%rdi
    movq %r10,%rsi
    call CSYM(core_action)
    testl %eax,%eax
    jne Lxrfinished
    movq 336(%rsp),%r10
    movl 348(%rsp),%r11d
    movl (%r10),%eax
    leaq Lxrarity(%rip),%r8
    movzbl (%r8,%rax),%r8d
    movq M_REGS(%r12),%rsi
    leaq Lfa_tab(%rip),%r9
    FNEXT
.p2align 2
Lfa_tab:
    .long Lfa_ADV-Lfa_tab, Lfa_MARK-Lfa_tab, Lfa_JUMP-Lfa_tab, Lfa_LDI-Lfa_tab, Lfa_COPYW-Lfa_tab
    .long Lfa_ALU-Lfa_tab, Lfa_ALUI-Lfa_tab, Lfa_CMP-Lfa_tab, Lfa_CMPI-Lfa_tab, Lfa_RLD-Lfa_tab
    .long Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab
    .long Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab
    .long Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab
    .long Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab
    .long Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab
    .long Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab
    .long Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab
    .long Lfa_BYTE-Lfa_tab, Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab
    .long Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab, Lfa_slow-Lfa_tab, Lfa_CMP-Lfa_tab, Lfa_CMPU-Lfa_tab
    .long Lfa_INC-Lfa_tab, Lfa_slow-Lfa_tab
Lxt_domain:
    leaq Lxt_domain_text(%rip),%rax
    movq %rax,RESULT_REASON(%rbp)
    jmp Lxrtransitionbad
Lxt_invalid:
    leaq Lxt_invalid_text(%rip),%rax
    movq %rax,RESULT_REASON(%rbp)
    jmp Lxrtransitionbad
Lxrtimeout:
    leaq Lxrtime(%rip),%rax
    movq %rax,RESULT_REASON(%rbp)
    movl $3,M_STATUS(%r12)
    jmp Lxrfinished
Lxrmissing:
    leaq Lxrnone(%rip),%rax
    movq %rax,RESULT_REASON(%rbp)
Lxrtransitionbad:
    movl $2,M_STATUS(%r12)
Lxrfinished:
#ifdef NATK_DIAG
    cmpl $0,CM_ISNET(%rbx)
    je Lnd_done
    movabsq $0x00002f6b74616e00,%rax /* "\0natk/\0\0" */
    movq %rax,376(%rsp)
    movl CM_NS(%rbx),%eax
    movl %eax,384(%rsp)
    movl CM_NQ(%rbx),%eax
    movl %eax,388(%rsp)
    movl CM_NRG(%rbx),%eax
    movl %eax,392(%rsp)
    movl CM_START(%rbx),%eax
    movl %eax,396(%rsp)
    movq 360(%rsp),%rax
    cmpq $0,352(%rsp)
    je Lnd_kind
    movq $2,%rax
    cmpq $0,368(%rsp)
    je Lnd_kind
    movq $3,%rax
Lnd_kind:
    movq %rax,400(%rsp)
    movq 368(%rsp),%rax
    movq %rax,408(%rsp)
    movq %r14,416(%rsp)
    leaq 376(%rsp),%rdi
    movl $48,%esi
    leaq 424(%rsp),%rdx
    leaq 432(%rsp),%rcx
    call CSYM(core_host_fetch)
Lnd_done:
#endif
#ifdef NATK_COUNT
    /* append {ns,nq,nrg,start (int32 each), entries, steps (int64 each)} = 32 bytes, for every run of a network model */
    cmpl $0,CM_ISNET(%rbx)
    je Lnc_done
    movl CM_NS(%rbx),%eax
    movl %eax,288(%rsp)
    movl CM_NQ(%rbx),%eax
    movl %eax,292(%rsp)
    movl CM_NRG(%rbx),%eax
    movl %eax,296(%rsp)
    movl CM_START(%rbx),%eax
    movl %eax,300(%rsp)
    movq 368(%rsp),%rax
    movq %rax,304(%rsp)
    movq %r14,312(%rsp)
    movl $2,%eax
    leaq Lnc_path(%rip),%rdi
    movl $0x441,%esi
    movl $0x1a4,%edx
    .byte 0x0f,0x05
    movq %rax,%r9
    movl $1,%eax
    movq %r9,%rdi
    leaq 288(%rsp),%rsi
    movl $32,%edx
    .byte 0x0f,0x05
    movl $3,%eax
    movq %r9,%rdi
    .byte 0x0f,0x05
Lnc_done:
#endif
#ifdef NATK_PROFILE
    movq 360(%rsp),%r8
    testq %r8,%r8
    je Lnp_done
    movl CM_NS(%rbx),%eax
    movl %eax,288(%rsp)
    movl CM_NQ(%rbx),%eax
    movl %eax,292(%rsp)
    movl CM_NRG(%rbx),%eax
    movl %eax,296(%rsp)
    movl CM_START(%rbx),%eax
    movl %eax,300(%rsp)
    movl $2,%eax
    leaq Lnp_path(%rip),%rdi
    movl $0x441,%esi
    movl $0x1a4,%edx
    .byte 0x0f,0x05
    movq %rax,%r9
    movl $1,%eax
    movq %r9,%rdi
    leaq 288(%rsp),%rsi
    movl $16,%edx
    .byte 0x0f,0x05
    movslq CM_NS(%rbx),%rdx
#ifdef NATK_TIME
    movq %rdx,%rax
    shlq $6,%rdx
    shlq $3,%rax
    subq %rax,%rdx
#else
    shlq $3,%rdx
#endif
    movl $1,%eax
    movq %r9,%rdi
    movq %r8,%rsi
    .byte 0x0f,0x05
    movl $3,%eax
    movq %r9,%rdi
    .byte 0x0f,0x05
    movq %r8,%rdi
    call CSYM(free)
    movq $0,360(%rsp)
Lnp_done:
#endif
    movq %r14,RESULT_STEPS(%rbp)
    cmpl $0,M_STATUS(%r12)
    jne Lxrerrorout
    movq M_OUT+BUF_BYTES(%r12),%rax
    movl M_OUT+BUF_LENGTH(%r12),%ecx
    movq %rax,RESULT_OUT+BUF_BYTES(%rbp)
    movl %ecx,RESULT_OUT+BUF_LENGTH(%rbp)
    movq $0,M_OUT+BUF_BYTES(%r12)
Lxrerrorout:
    movq M_ERR+BUF_BYTES(%r12),%rax
    movl M_ERR+BUF_LENGTH(%r12),%ecx
    movq %rax,RESULT_ERR+BUF_BYTES(%rbp)
    movl %ecx,RESULT_ERR+BUF_LENGTH(%rbp)
    movq $0,M_ERR+BUF_BYTES(%r12)
    FREE_MEMBER M_OUT+BUF_BYTES
    FREE_MEMBER M_OUT+BUF_ATTR
    FREE_MEMBER M_ERR+BUF_BYTES
    FREE_MEMBER M_ERR+BUF_ATTR
    FREE_MEMBER M_SCRATCH+BUF_BYTES
    FREE_MEMBER M_SCRATCH+BUF_ATTR
    FREE_MEMBER M_FRAMES+STACK_ENTRIES
    FREE_MEMBER M_STACK+STACK_ENTRIES
    movq M_X(%r12),%rdi
    cmpq M_INPUT(%r12),%rdi
    je Lxrkeepinput
    call Lxrfree_if
Lxrkeepinput:
    FREE_MEMBER M_XATTR
    FREE_MEMBER M_REGS
    FREE_MEMBER M_MEMORY+MEM_KEYS
    FREE_MEMBER M_MEMORY+MEM_VALUES
    FREE_MEMBER M_MEMORY+MEM_USED
    movl M_BLOBS+BLOBS_COUNT(%r12),%r15d
    movq M_BLOBS+BLOBS_ENTRIES(%r12),%r14
    testl %r15d,%r15d
    je Lxrblobsdone
Lxrblobs:
    movq BLOB_BYTES(%r14),%rdi
    call Lxrfree_if
    addq $BLOB_SIZE,%r14
    decl %r15d
    jne Lxrblobs
Lxrblobsdone:
    FREE_MEMBER M_BLOBS+BLOBS_ENTRIES
    movq M_STRINGS+INTERN_CAP(%r12),%r15
    movq M_STRINGS+INTERN_ENTRIES(%r12),%r14
    testq %r15,%r15
    je Lxrstringsdone
Lxrstrings:
    movq ENTRY_BYTES(%r14),%rdi
    testq %rdi,%rdi
    je Lxrstringnext
    call CSYM(free)
Lxrstringnext:
    addq $ENTRY_SIZE,%r14
    decq %r15
    jne Lxrstrings
Lxrstringsdone:
    FREE_MEMBER M_STRINGS+INTERN_ENTRIES
    movl M_RESOURCES+RES_COUNT(%r12),%r15d
    movq M_RESOURCES+RES_ENTRIES(%r12),%r14
    testl %r15d,%r15d
    je Lxrresourcesdone
Lxrresources:
    movq RES_KEY(%r14),%rdi
    call Lxrfree_if
    addq $RES_ENTRY_SIZE,%r14
    decl %r15d
    jne Lxrresources
Lxrresourcesdone:
    FREE_MEMBER M_RESOURCES+RES_ENTRIES
    movl M_STATUS(%r12),%eax
    addq $NATK_FRAME,%rsp
    popq %r15
    popq %r14
    popq %r13
    popq %r12
    popq %rbp
    popq %rbx
    ret
Lxroom:
    leaq Lxroommsg(%rip),%rdi
    call CSYM(core_host_panic)
    ud2
/* ---- native translation support. Native code (native_x86_64.inc) keeps r15 = register file and rbp = current frame
   while it runs; r12 (machine), r13 (budget), r14 (steps) and rbx (model) keep their interpreter meaning.
   Every exit below restores rbp = result and r15 = state exactly as the interpreter expects. ---- */
.p2align 2
.globl natk_timeout
.globl natk_gen
.globl natk_toint
.globl natk_slow
.globl natk_out
.globl natk_copy
.globl natk_copyt
.globl natk_push
.globl natk_pop
.globl natk_mset
.globl natk_alu
.globl natk_mget
.globl natk_sbout
natk_alu:
    jmp CSYM(core_alu32)
natk_mget:
    leaq M_MEMORY(%r12),%rdi
    jmp CSYM(core_memory_get)
natk_sbout:
    leaq M_SCRATCH(%r12),%rdi
    xorl %edx,%edx
    jmp CSYM(core_buffer_put)
natk_timeout:
    movq %rbx,FRAME_CURSOR(%rbp)
    movq M_RESULT(%r12),%rbp
    movq M_MODEL(%r12),%rbx
    jmp Lxrtimeout
natk_gen:
    movq %rbx,FRAME_CURSOR(%rbp)
    movq M_RESULT(%r12),%rbp
    movq M_MODEL(%r12),%rbx
#ifdef NATK_TIME
    call Lnt_h2
#endif
    jmp Lxr_afterbudget
natk_toint:
    movq %rbx,FRAME_CURSOR(%rbp)
    movq M_RESULT(%r12),%rbp
    movq M_MODEL(%r12),%rbx
    jmp Lxrloop
#ifdef NATK_TIME
/* time build (measurement only, with NATK_PROFILE): the record gains, after the ns visit counters, three tables of
   ns (count, tsc ticks) pairs: 0 = steps the interpreter took in a state, 1 = native runs entered at a state (the run
   lasts until translated code comes back), 2 = steps a translated state handed to the generic engine (natk_gen).
   A segment ends where the next one starts; 376(%rsp) = its pair, 384(%rsp) = its starting tsc. */
Lnt_h0:
    pushq %rcx
    xorl %ecx,%ecx
    jmp Lnt_h
Lnt_h1:
    pushq %rcx
    movl $1,%ecx
    jmp Lnt_h
Lnt_h2:
    pushq %rcx
    movl $2,%ecx
Lnt_h:
    pushq %rax
    pushq %rdx
    pushq %rsi
    pushq %rdi
    movq 408(%rsp),%rsi
    testq %rsi,%rsi
    je Lnt_x
    .byte 0x0f,0x31
    shlq $32,%rdx
    orq %rdx,%rax
    movq 424(%rsp),%rdi
    testq %rdi,%rdi
    je Lnt_new
    subq 432(%rsp),%rax
    addq %rax,8(%rdi)
    incq (%rdi)
Lnt_new:
    movslq CM_NS(%rbx),%rdi
    leaq (%rsi,%rdi,8),%rsi
    movl %r15d,%eax
Lnt_kind:
    testl %ecx,%ecx
    je Lnt_slot
    addq %rdi,%rax
    decl %ecx
    jmp Lnt_kind
Lnt_slot:
    shlq $4,%rax
    addq %rax,%rsi
    movq %rsi,424(%rsp)
    .byte 0x0f,0x31
    shlq $32,%rdx
    orq %rdx,%rax
    movq %rax,432(%rsp)
Lnt_x:
    popq %rdi
    popq %rsi
    popq %rdx
    popq %rax
    popq %rcx
    ret
#endif
Lnat_finished:
    movq M_RESULT(%r12),%rbp
    movq M_MODEL(%r12),%rbx
    jmp Lxrfinished
/* esi = byte offset of one action in the model's qa array; runs it in the assembly action engine. */
natk_slow:
    subq $8,%rsp
    movq %rbx,FRAME_CURSOR(%rbp)
    movq %r12,%rdi
    movslq %esi,%rsi
    movq M_MODEL(%r12),%rax
    addq CM_QA(%rax),%rsi
    call CSYM(core_action)
    testl %eax,%eax
    jne Lnat_slowdone
    movq M_REGS(%r12),%r15
    movl M_FRAMES+STACK_COUNT(%r12),%edi
    decl %edi
    shlq $5,%rdi
    addq M_FRAMES+STACK_ENTRIES(%r12),%rdi
    movq %rdi,%rbp
    movq FRAME_CURSOR(%rbp),%rbx
    addq $8,%rsp
    ret
Lnat_slowdone:
    addq $16,%rsp
    jmp Lnat_finished
/* Fast paths of core_stack_push / core_stack_pop / core_memory_set for the value stack and the sparse memory; the
   growth, overflow and underflow cases tail-jump to the original routines so every refusal stays identical. */
natk_push:
    movl M_STACK+STACK_COUNT(%r12),%eax
    cmpl M_STACK+STACK_CAP(%r12),%eax
    jge Lnat_pushslow
    movq M_STACK+STACK_ENTRIES(%r12),%rcx
    movl %esi,(%rcx,%rax,4)
    incl %eax
    movl %eax,M_STACK+STACK_COUNT(%r12)
    ret
Lnat_pushslow:
    leaq M_STACK(%r12),%rdi
    jmp CSYM(core_stack_push)
natk_pop:
    movl M_STACK+STACK_COUNT(%r12),%eax
    testl %eax,%eax
    je Lnat_popslow
    decl %eax
    movl %eax,M_STACK+STACK_COUNT(%r12)
    ret
Lnat_popslow:
    leaq M_STACK(%r12),%rdi
    jmp CSYM(core_stack_pop)
natk_mset:
    movq M_MEMORY+MEM_COUNT(%r12),%rax
    incq %rax
    addq %rax,%rax
    cmpq M_MEMORY+MEM_CAP(%r12),%rax
    ja Lnat_msetslow
    movq M_MEMORY+MEM_CAP(%r12),%rcx
    decq %rcx
    movq %rsi,%r10
    shrq $4,%r10
    movabsq $0x9e3779b97f4a7c15,%rax
    imulq %r10,%rax
    shrq $20,%rax
    shlq $4,%rax
    movq %rsi,%r10
    andq $15,%r10
    orq %r10,%rax
    andq %rcx,%rax
    movq M_MEMORY+MEM_USED(%r12),%r8
    movq M_MEMORY+MEM_KEYS(%r12),%r9
Lnat_mprobe:
    cmpb $0,(%r8,%rax)
    je Lnat_mnew
    cmpq %rsi,(%r9,%rax,8)
    je Lnat_mval
    incq %rax
    andq %rcx,%rax
    jmp Lnat_mprobe
Lnat_mnew:
    movb $1,(%r8,%rax)
    movq %rsi,(%r9,%rax,8)
    incq M_MEMORY+MEM_COUNT(%r12)
Lnat_mval:
    movq M_MEMORY+MEM_VALUES(%r12),%r8
    movq %rdx,(%r8,%rax,8)
    ret
Lnat_msetslow:
    leaq M_MEMORY(%r12),%rdi
    jmp CSYM(core_memory_set)
/* OUT/COPY helpers; rbp = current frame. Same byte/attribute choice as LxaOUT/LxaCOPY in action_x86_64.S. */
natk_copy:
    movq %rbx,%rax
    cmpq FRAME_END(%rbp),%rax
    jge Lnat_ret
    movq FRAME_BYTES(%rbp),%rcx
    movzbl (%rcx,%rax),%esi
    movq M_OT(%r12),%rdx
    movq FRAME_ATTR(%rbp),%rcx
    testq %rcx,%rcx
    je Lnat_outv
    movq (%rcx,%rax,8),%rdx
    jmp Lnat_outv
natk_copyt:
    movq %rbx,%rax
    cmpq FRAME_END(%rbp),%rax
    jge Lnat_ret
    movq FRAME_BYTES(%rbp),%rcx
    movzbl (%rcx,%rax),%esi
    movq M_OT(%r12),%rdx
    jmp Lnat_outv
natk_out:
    movq M_OT(%r12),%rdx
Lnat_outv:
    cmpl $0,M_OSEL(%r12)
    jne Lnat_outslow
    movl M_OUT+BUF_LENGTH(%r12),%eax
    cmpl M_OUT+BUF_CAPACITY(%r12),%eax
    jge Lnat_outslow
    movq M_OUT+BUF_BYTES(%r12),%rcx
    movb %sil,(%rcx,%rax)
    movq M_OUT+BUF_ATTR(%r12),%rcx
    movq %rdx,(%rcx,%rax,8)
    incl %eax
    movl %eax,M_OUT+BUF_LENGTH(%r12)
    ret
Lnat_outslow:
    subq $8,%rsp
    leaq M_OUT(%r12),%rdi
    cmpl $0,M_OSEL(%r12)
    je Lnat_outc
    leaq M_ERR(%r12),%rdi
    xorl %edx,%edx
Lnat_outc:
    call CSYM(core_buffer_put)
    addq $8,%rsp
Lnat_ret:
    ret
.macro NMIX
    xorq %rax,%r8
    imulq Lnat_k1(%rip),%r8
    movq %r8,%rcx
    shrq $32,%rcx
    xorq %rcx,%r8
    addq %rax,%r9
    imulq Lnat_k2(%rip),%r9
    movq %r9,%rcx
    shrq $29,%rcx
    xorq %rcx,%r9
.endm
.macro NARR off
    movq \off(%rdi),%rbp
    xorl %edx,%edx
Lna\@:
    cmpl %r15d,%edx
    jae Lnb\@
    movl (%rbp,%rdx,4),%eax
    NMIX
    incl %edx
    jmp Lna\@
Lnb\@:
.endm
.p2align 2
Lnat_k1: .long 0x7F4A7C15, 0x9E3779B9
Lnat_k2: .long 0x6659FD93, 0xD6E8FEB8
/* rbx = model. Returns the translation table address, or 0. natk_find_models (generated, native_x86_64.inc) tries one
   descriptor per translated model; a descriptor compares ns, nq, nrg and start and then calls natk_check, which is used
   only when the 128-bit hash of everything the translated states read (their packed rows, return sets and the action
   sequences they run) equals the hash recorded at generation. tools/native-gen.cx computes the same hash. */
Lnat_find:
    cmpl $0,CM_ISNET(%rbx)
    je Lnf_none
    cmpq $0,CM_PACKED(%rbx)
    je Lnf_none
    jmp natk_find_models
Lnf_none:
    xorl %eax,%eax
    ret
/* rsi = table, rdi = state list (count, ids), rdx = sequence list (count, ids), r10:r11 = expected hash. */
.globl natk_check
natk_check:
    pushq %rbp
    pushq %r12
    pushq %r13
    pushq %r14
    pushq %r15
    pushq %rsi
    pushq %r10
    pushq %r11
    pushq %rdx
    movq %rdi,%r12
    movabsq $0x243F6A8885A308D3,%r8
    movabsq $0x13198A2E03707344,%r9
    movl CM_NS(%rbx),%eax
    NMIX
    movl CM_NQ(%rbx),%eax
    NMIX
    movl CM_NRG(%rbx),%eax
    NMIX
    movl CM_START(%rbx),%eax
    NMIX
    movl CM_ISNET(%rbx),%eax
    NMIX
    movl (%r12),%r13d
    addq $4,%r12
Lnf_st:
    testl %r13d,%r13d
    je Lnf_sq
    movl (%r12),%r14d
    movl %r14d,%eax
    NMIX
    movq CM_PACKED(%rbx),%rdi
    movq %r14,%rax
    shlq $6,%rax
    addq %rax,%rdi
    movl PS_MODE(%rdi),%eax
    NMIX
    movl PS_COUNT(%rdi),%eax
    NMIX
    movl PS_LO(%rdi),%eax
    NMIX
    movl PS_HI(%rdi),%eax
    NMIX
    movl PS_BASE_NEXT(%rdi),%eax
    NMIX
    movl PS_BASE_SEQ(%rdi),%eax
    NMIX
    movl PS_RET_SEQ(%rdi),%eax
    NMIX
    movq PS_RET_OK(%rdi),%rbp
    testq %rbp,%rbp
    jne Lnf_ret
    xorl %eax,%eax
    NMIX
    jmp Lnf_arr
Lnf_ret:
    movl $1,%eax
    NMIX
    movslq CM_NS(%rbx),%r15
    xorl %edx,%edx
Lnf_rb:
    cmpq %r15,%rdx
    jge Lnf_rend
    leaq 8(%rdx),%rax
    cmpq %r15,%rax
    ja Lnf_rbyte
    cmpq $0,(%rbp,%rdx)
    jne Lnf_rbyte
    addq $8,%rdx
    jmp Lnf_rb
Lnf_rbyte:
    movzbl (%rbp,%rdx),%eax
    testl %eax,%eax
    je Lnf_rnext
    leal 1(%rdx),%eax
    NMIX
Lnf_rnext:
    incq %rdx
    jmp Lnf_rb
Lnf_rend:
    movl $-1,%eax
    NMIX
Lnf_arr:
    movl PS_COUNT(%rdi),%r15d
    NARR PS_KEYS
    NARR PS_NEXT
    NARR PS_SEQ
    addq $4,%r12
    decl %r13d
    jmp Lnf_st
Lnf_sq:
    movq (%rsp),%r12
    movl (%r12),%r13d
    addq $4,%r12
Lnf_qs:
    testl %r13d,%r13d
    je Lnf_cmp
    movl (%r12),%r14d
    movl %r14d,%eax
    NMIX
    movq CM_QOFF(%rbx),%rdi
    movl (%rdi,%r14,4),%r15d
    movl %r15d,%eax
    NMIX
    movq CM_QLEN(%rbx),%rdi
    movl (%rdi,%r14,4),%edx
    movl %edx,%eax
    NMIX
    movslq %r15d,%rax
    movq CM_QA(%rbx),%rbp
    leaq (%rbp,%rax,8),%rbp
Lnf_qa:
    testl %edx,%edx
    je Lnf_qnext
    movl (%rbp),%eax
    cmpl $OP_COUNT,%eax
    jae Lnf_fail
    leaq Lxrarity(%rip),%rdi
    movzbl (%rdi,%rax),%r10d
    xorl %r11d,%r11d
Lnf_qw:
    movl (%rbp,%r11,8),%eax
    NMIX
    movl 4(%rbp,%r11,8),%eax
    NMIX
    cmpl %r10d,%r11d
    je Lnf_qwd
    incl %r11d
    jmp Lnf_qw
Lnf_qwd:
    leaq 8(%rbp,%r10,8),%rbp
    decl %edx
    jmp Lnf_qa
Lnf_qnext:
    addq $4,%r12
    decl %r13d
    jmp Lnf_qs
Lnf_cmp:
    cmpq 16(%rsp),%r8
    jne Lnf_fail
    cmpq 8(%rsp),%r9
    jne Lnf_fail
    movq 24(%rsp),%rax
    jmp Lnf_out
Lnf_fail:
    xorl %eax,%eax
Lnf_out:
    addq $32,%rsp
    popq %r15
    popq %r14
    popq %r13
    popq %r12
    popq %rbp
#ifdef NATK_DIAG
    testq %rax,%rax
    jne Lnd_matched
    movq $1,360(%r12)
Lnd_matched:
#endif
    ret
#include "native_x86_64.inc"
.p2align 2
Lxrarity:
    .byte CORE_ACTION_ARITIES
#ifdef __APPLE__
.section __TEXT,__cstring,cstring_literals
#else
.section .rodata
#endif
Lxrempty: .asciz ""
#ifdef NATK_COUNT
#ifndef NATK_COUNT_PATH
#define NATK_COUNT_PATH "natk-count.bin"
#endif
Lnc_path: .asciz NATK_COUNT_PATH
#endif
#ifdef NATK_PROFILE
#ifndef NATK_PROFILE_PATH
#define NATK_PROFILE_PATH "/tmp/natk-profile.bin"
#endif
Lnp_path: .asciz NATK_PROFILE_PATH
#endif
Lxrtime: .asciz "timeout"
Lxrnone: .asciz "no transition"
Lxroommsg: .asciz "out of memory"
Lxt_domain_text: .asciz "observation outside network domain"
Lxt_invalid_text: .asciz "invalid network output"
#ifndef __APPLE__
.section .note.GNU-stack,"",@progbits
#endif
