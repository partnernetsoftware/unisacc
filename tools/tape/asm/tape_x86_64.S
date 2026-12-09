/* Standalone SysV x86_64 tape instruction decoder.
   rdi = cursor, rsi = exclusive CODE end, rdx = 48-byte decoded record.
   Return next cursor in rax, or null on malformed/truncated input.
   Record: opcode byte 0, register count byte 1, immediate count byte 2,
   ULEB tag bitset byte 3, packed register nibbles u32 at 4, immediates at 8.
   The caller consumes the record only on success. */
.text
.p2align 4
.globl tape_decode_x86_64
.type tape_decode_x86_64,@function
tape_decode_x86_64:
    cmpq %rsi,%rdi
    jae .Lbad_leaf
    movzbl (%rdi),%eax
    cmpb $72,%al
    jae .Lbad_leaf
    movb %al,0(%rdx)
    leaq .Lshape(%rip),%r8
    movzbl (%r8,%rax),%eax
    movl %eax,%r8d
    andl $15,%r8d
    shrl $4,%eax
    movb %r8b,1(%rdx)
    movb %al,2(%rdx)
    movb $0,3(%rdx)
    movl $0,4(%rdx)
    incq %rdi
    leal 1(%r8),%r9d
    shrl $1,%r9d
    movq %rsi,%r10
    subq %rdi,%r10
    cmpq %r9,%r10
    jb .Lbad_leaf
    testb $1,%r8b
    jz .Lreg_copy
    movzbl -1(%rdi,%r9),%r10d
    andl $0xf0,%r10d
    cmpl $0xf0,%r10d
    jne .Lbad_leaf
.Lreg_copy:
    xorl %r10d,%r10d
.Lreg_next:
    cmpl %r9d,%r10d
    jae .Lreg_done
    movb (%rdi,%r10),%r11b
    movb %r11b,4(%rdx,%r10)
    incl %r10d
    jmp .Lreg_next
.Lreg_done:
    addq %r9,%rdi
    testl %eax,%eax
    jz .Lsuccess_leaf
    pushq %rbx
    pushq %r12
    pushq %r13
    pushq %r14
    movl %eax,%r12d
    xorl %r13d,%r13d
.Loperand:
    cmpq %rsi,%rdi
    jae .Lbad
    movzbl (%rdi),%r14d
    incq %rdi
    cmpl $1,%r14d
    ja .Lbad
    testl %r14d,%r14d
    jz .Ltag_done
    movl %r13d,%ecx
    movb $1,%al
    shlb %cl,%al
    orb %al,3(%rdx)
.Ltag_done:
    xorl %ecx,%ecx
    xorl %r8d,%r8d
    xorl %r9d,%r9d
.Lleb:
    cmpq %rsi,%rdi
    jae .Lbad
    movzbl (%rdi),%r10d
    incq %rdi
    movl %r10d,%ebx
    andl $127,%ebx
    cmpl $63,%ecx
    jne .Lleb_acc
    testl %r14d,%r14d
    jz .Lsleb_last
    cmpl $1,%r10d
    ja .Lbad
    jmp .Lleb_acc
.Lsleb_last:
    testl %r10d,%r10d
    jz .Lleb_acc
    cmpl $127,%r10d
    jne .Lbad
.Lleb_acc:
    shlq %cl,%rbx
    orq %rbx,%r8
    testb $128,%r10b
    jz .Lleb_done
    movl %r10d,%r9d
    addl $7,%ecx
    jmp .Lleb
.Lleb_done:
    testl %r14d,%r14d
    jz .Lsleb_done
    testl %ecx,%ecx
    jz .Lstore
    testl %r10d,%r10d
    jz .Lbad
    jmp .Lstore
.Lsleb_done:
    testl %ecx,%ecx
    jz .Lsign
    testl %r10d,%r10d
    jnz .Lcheck_minus
    testb $64,%r9b
    jz .Lbad
.Lcheck_minus:
    cmpl $127,%r10d
    jne .Lsign
    testb $64,%r9b
    jnz .Lbad
.Lsign:
    cmpl $57,%ecx
    jae .Lstore
    testb $64,%r10b
    jz .Lstore
    addl $7,%ecx
    movq $-1,%rbx
    shlq %cl,%rbx
    orq %rbx,%r8
.Lstore:
    movq %r8,8(%rdx,%r13,8)
    incl %r13d
    cmpl %r12d,%r13d
    jb .Loperand
    movq %rdi,%rax
    jmp .Lrestore
.Lbad:
    xorl %eax,%eax
.Lrestore:
    popq %r14
    popq %r13
    popq %r12
    popq %rbx
    ret
.Lsuccess_leaf:
    movq %rdi,%rax
    ret
.Lbad_leaf:
    xorl %eax,%eax
    ret
.size tape_decode_x86_64,.-tape_decode_x86_64

/* rdi=CODE, rsi=length, rdx=bitmap, rcx=bitmap capacity.
   Return 0 for a completely decoded stream, 2 otherwise. */
.p2align 4
.globl tape_bitmap_x86_64
.type tape_bitmap_x86_64,@function
tape_bitmap_x86_64:
    testq %rdi,%rdi
    jz .Lbitmap_bad_leaf
    testq %rsi,%rsi
    jz .Lbitmap_bad_leaf
    testq %rdx,%rdx
    jz .Lbitmap_bad_leaf
    movq %rsi,%r8
    shrq $3,%r8
    testb $7,%sil
    jz .Lbitmap_cap
    incq %r8
.Lbitmap_cap:
    cmpq %r8,%rcx
    jb .Lbitmap_bad_leaf
    movq %rdi,%r9
    addq %rsi,%r9
    jc .Lbitmap_bad_leaf
    movq %rdx,%r10
    addq %r8,%r10
    jc .Lbitmap_bad_leaf
    cmpq %r10,%rdi
    jae .Lbitmap_clear
    cmpq %r9,%rdx
    jb .Lbitmap_bad_leaf
.Lbitmap_clear:
    pushq %rbx
    pushq %r12
    pushq %r13
    pushq %r14
    pushq %r15
    subq $48,%rsp
    movq %rdi,%r12
    movq %rdi,%rbx
    movq %r9,%r13
    movq %rdx,%r14
    movq %rdx,%rdi
    movq %r8,%rcx
    xorl %eax,%eax
    rep stosb
.Lbitmap_next:
    movq %rbx,%rdi
    movq %r13,%rsi
    movq %rsp,%rdx
    call tape_decode_x86_64
    testq %rax,%rax
    jz .Lbitmap_bad
    movq %rbx,%rcx
    subq %r12,%rcx
    movq %rcx,%rdx
    shrq $3,%rdx
    andl $7,%ecx
    movb $1,%r8b
    shlb %cl,%r8b
    orb %r8b,(%r14,%rdx)
    movq %rax,%rbx
    cmpq %r13,%rbx
    jb .Lbitmap_next
    xorl %eax,%eax
    jmp .Lbitmap_done
.Lbitmap_bad:
    movl $2,%eax
.Lbitmap_done:
    addq $48,%rsp
    popq %r15
    popq %r14
    popq %r13
    popq %r12
    popq %rbx
    ret
.Lbitmap_bad_leaf:
    movl $2,%eax
    ret
.size tape_bitmap_x86_64,.-tape_bitmap_x86_64

/* Minimal M1 entry: imm, mov, sys(write), nop and exit. The loader owns DATA and RELO
   validation. Unsupported instructions fail with their current CODE offset. */
.p2align 4
.globl tape_run_x86_64
.type tape_run_x86_64,@function
tape_run_x86_64:
    testq %rdi,%rdi
    jz .Lrun_noresult
    movq 48(%rdi),%rdx
    testq %rdx,%rdx
    jz .Lrun_noresult
    pushq %rbx
    pushq %r12
    pushq %r13
    pushq %r14
    pushq %r15
    pushq %rbp
    /* Locals followed by 4096 pairs of return PC and guest stack pointer,
       cached indirect target at 65728, prev_pc at 65736, init_budget at 65744
       (16B aligned). Contract: args and CODE are immutable and non-aliasing
       with writable guest memory and result during tape_run_x86_64. */
    subq $65768,%rsp
    movq %rdi,%r12
    movq %rdx,%r13
    movq 24(%r12),%rbp
    movq %rbp,65744(%rsp)
    movq $0,65736(%rsp)
    xorq %rax,%rax
    movq %r13,%rdi
    movl $5,%ecx
    rep stosq
    movq 0(%r12),%rax
    andq $0xfffffffffffffeff,%rax
    cmpq $4,%rax
    je .Lrun_mode_ok
    cmpq $5,%rax
    jne .Lrun_container
.Lrun_mode_ok:
    movq 8(%r12),%r14
    testq %r14,%r14
    jz .Lrun_container
    movq 56(%r12),%rdx
    cmpq $208,%rdx
    jb .Lrun_container
    movq %r14,%rax
    addq %rdx,%rax
    jc .Lrun_container
    movabsq $0x4e49424550415455,%rax
    cmpq %rax,0(%r14)
    jne .Lrun_container
    cmpl $0x00030001,8(%r14)
    jne .Lrun_container
    cmpl $1,12(%r14)
    jne .Lrun_container
    cmpl $6,20(%r14)
    jne .Lrun_container
    cmpl $64,24(%r14)
    jne .Lrun_container
    cmpl $0x45444f43,64(%r14)
    jne .Lrun_container
    movq 68(%r14),%rax
    cmpq $208,%rax
    jb .Lrun_container
    testb $7,%al
    jnz .Lrun_container
    subq %rax,%rdx
    jb .Lrun_container
    movq 76(%r14),%rsi
    cmpq %rsi,%rdx
    jb .Lrun_container
    movl 16(%r14),%ebx
    movq 0(%r12),%r8
    andq $0xff,%r8
    cmpq $5,%r8
    jne .Lrun_entry_ok
    movq 32(%r12),%rbx
.Lrun_entry_ok:
    cmpq %rsi,%rbx
    jae .Lrun_container
    addq %rax,%r14
    leaq (%r14,%rsi),%r15
    testq $0x100,0(%r12)
    jnz .Lrun_bitmap_cached
    movq %r14,%rdi
    movq 80(%r12),%rdx
    movq 88(%r12),%rcx
    call tape_bitmap_x86_64
    testl %eax,%eax
    jnz .Lrun_container
    jmp .Lrun_bitmap_ready
.Lrun_bitmap_cached:
    movq 80(%r12),%rdx
    testq %rdx,%rdx
    jz .Lrun_container
    movq %rsi,%r8
    addq $7,%r8
    shrq $3,%r8
    cmpq %r8,88(%r12)
    jb .Lrun_container
.Lrun_bitmap_ready:
    movq 80(%r12),%rax
    movq %rbx,%rdx
    shrq $3,%rdx
    movzbl (%rax,%rdx),%eax
    movl %ebx,%ecx
    andl $7,%ecx
    btl %ecx,%eax
    jnc .Lrun_container
    addq %r14,%rbx
    leaq 48(%rsp),%rdi
    xorl %eax,%eax
    movl $16,%ecx
    rep stosq
    movq $0,176(%rsp)
    movq $-1,65728(%rsp)
    movq 8(%r12),%rdx
    movq 100(%rdx),%rax
    addq $7,%rax
    jc .Lrun_container
    andq $-8,%rax
    cmpq $8,124(%rdx)
    jne .Lrun_container
    movq 116(%rdx),%rcx
    movq 56(%r12),%r8
    subq $8,%r8
    cmpq %r8,%rcx
    ja .Lrun_container
    addq (%rdx,%rcx),%rax
    jc .Lrun_container
    movq 72(%r12),%rdx
    movq 16(%r12),%rcx
    cmpq %rax,%rcx
    jb .Lrun_container
    addq %rdx,%rax
    jc .Lrun_container
    movq %rax,184(%rsp)
    addq %rdx,%rcx
    jc .Lrun_container
    movq 0(%r12),%r8
    andq $0xff,%r8
    cmpq $5,%r8
    je .Lrun_call_args
    movq 32(%r12),%r8
    cmpq $4095,%r8
    ja .Lrun_container
    movq 40(%r12),%r9
    testq %r9,%r9
    jnz .Lrun_argv_check
    testq %r8,%r8
    jnz .Lrun_container
    jmp .Lrun_stack_top
.Lrun_call_args:
    movq 40(%r12),%r9
    testq %r9,%r9
    jz .Lrun_stack_top
    movq 0(%r9),%r8
    movq %r8,48(%rsp)
    movq 8(%r9),%r8
    movq %r8,56(%rsp)
    movq 16(%r9),%r8
    movq %r8,64(%rsp)
    movq 24(%r9),%r8
    movq %r8,72(%rsp)
    movq 32(%r9),%r8
    movq %r8,80(%rsp)
    movq 40(%r9),%r8
    movq %r8,88(%rsp)
    jmp .Lrun_stack_top
.Lrun_argv_check:
    testq $7,%r9
    jnz .Lrun_container
    cmpq %rax,%r9
    jb .Lrun_container
    subq %r9,%rcx
    jc .Lrun_container
    leaq 8(,%r8,8),%r8
    cmpq %r8,%rcx
    jb .Lrun_container
    movq %r9,%rcx
.Lrun_stack_top:
    movq %rcx,104(%rsp)
.Lrun_next:
    movq %rbx,65736(%rsp)
    testq %rbp,%rbp
    jz .Lrun_budget
    cmpq %r15,%rbx
    jae .Lrun_code
    movzbl (%rbx),%eax
    /* A1 fast path: op 2..20 (3-reg ALU/shift/div/cmp, fixed 3 bytes). */
    leal -2(%rax),%ecx
    cmpl $18,%ecx
    jbe .Lfast_3reg
    /* A1 fast path: op 1 (mov, fixed 2 bytes). */
    cmpl $1,%eax
    je .Lfast_mov
    /* A1 fast path: op 0 (imm with 1-byte non-neg SLEB, 4 bytes). */
    testl %eax,%eax
    jz .Lfast_imm
    /* A1 fast path: op 21..22 (load64/store64 with 1-byte SLEB, 4 bytes). */
    leal -21(%rax),%ecx
    cmpl $1,%ecx
    jbe .Lfast_mem64
    /* A1 fast path: op 23..24 (loadn/storen with 1-byte SLEB + 1-byte width, 6 bytes). */
    leal -23(%rax),%ecx
    cmpl $1,%ecx
    jbe .Lfast_memn
    /* A1 fast path: op 28 (jumpz with 1/2-byte ULEB, 4/5 bytes). */
    cmpl $28,%eax
    je .Lfast_jumpz
    /* A1 fast path: op 27 (jump with 1/2-byte ULEB, 3/4 bytes). */
    cmpl $27,%eax
    je .Lfast_jump
    /* A1 fast path: op 29 (call with 1/2-byte ULEB, 3/4 bytes). */
    cmpl $29,%eax
    je .Lfast_call
    /* A1 fast path: op 38 (frame with 1-byte SLEB, 3 bytes). */
    cmpl $38,%eax
    je .Lfast_frame
    /* A1 fast path: op 37 (ret, 1 byte) and op 47 (nop, 1 byte). */
    cmpl $37,%eax
    je .Lfast_ret
    cmpl $47,%eax
    je .Lfast_nop
.Lslow_decode:
    movq %rbx,%rdi
    movq %r15,%rsi
    movq %rsp,%rdx
    call tape_decode_x86_64
    testq %rax,%rax
    jz .Lrun_opcode
    movq %rax,%rbx
    decq %rbp
    movzbl 0(%rsp),%eax
    movzbl 4(%rsp),%ecx
    movl %ecx,%edx
    andl $15,%ecx
    shrl $4,%edx
    cmpl $48,%eax
    jae .Lrun_opcode
    leaq .Lrun_jtab(%rip),%r8
    movslq (%r8,%rax,4),%r9
    addq %r8,%r9
    jmp *%r9
.Lfast_imm:
    cmpb $0,2(%rbx)
    jne .Lslow_decode
    movzbl 3(%rbx),%eax
    testb $0xc0,%al
    jnz .Lslow_decode
    movzbl 1(%rbx),%ecx
    andl $15,%ecx
    addq $4,%rbx
    decq %rbp
    movq %rax,48(%rsp,%rcx,8)
    jmp .Lrun_next
.Lfast_mov:
    movzbl 1(%rbx),%ecx
    addq $2,%rbx
    decq %rbp
    movl %ecx,%edx
    andl $15,%ecx
    shrl $4,%edx
    movq 48(%rsp,%rdx,8),%rax
    movq %rax,48(%rsp,%rcx,8)
    jmp .Lrun_next
.Lfast_3reg:
    movzbl 1(%rbx),%ecx
    movzbl 2(%rbx),%r10d
    addq $3,%rbx
    decq %rbp
    movl %ecx,%edx
    andl $15,%ecx
    shrl $4,%edx
    andl $15,%r10d
    leaq .Lrun_jtab(%rip),%r8
    movslq (%r8,%rax,4),%r9
    addq %r8,%r9
    jmp *%r9
.Lfast_mem64:
    cmpb $0,2(%rbx)
    jne .Lslow_decode
    movzbl 3(%rbx),%r8d
    testb $0x80,%r8b
    jnz .Lslow_decode
    shlb $1,%r8b
    sarb $1,%r8b
    movsbq %r8b,%r8
    movl %eax,%r10d
    movq $8,%r9
    movzbl 1(%rbx),%ecx
    addq $4,%rbx
    decq %rbp
    movl %ecx,%edx
    andl $15,%ecx
    shrl $4,%edx
    movq 48(%rsp,%rcx,8),%rdi
    cmpl $21,%r10d
    jne .Lrun_mem_offset_ready
    movq 48(%rsp,%rdx,8),%rdi
    jmp .Lrun_mem_offset_ready
.Lfast_memn:
    cmpb $0,2(%rbx)
    jne .Lslow_decode
    movzbl 3(%rbx),%r8d
    testb $0x80,%r8b
    jnz .Lslow_decode
    cmpb $1,4(%rbx)
    ja .Lslow_decode
    movzbl 5(%rbx),%r9d
    testl %r9d,%r9d
    jz .Lslow_decode
    cmpl $8,%r9d
    ja .Lslow_decode
    leal -1(%r9),%r11d
    testl %r9d,%r11d
    jnz .Lslow_decode
    shlb $1,%r8b
    sarb $1,%r8b
    movsbq %r8b,%r8
    movl %eax,%r10d
    movzbl 1(%rbx),%ecx
    addq $6,%rbx
    decq %rbp
    movl %ecx,%edx
    andl $15,%ecx
    shrl $4,%edx
    movq 48(%rsp,%rcx,8),%rdi
    cmpl $23,%r10d
    jne .Lrun_mem_offset_ready
    movq 48(%rsp,%rdx,8),%rdi
    jmp .Lrun_mem_offset_ready
.Lfast_jump:
    cmpb $1,1(%rbx)
    jne .Lslow_decode
    movzbl 2(%rbx),%eax
    testb $0x80,%al
    jnz .Lfast_jump_2b
    addq $3,%rbx
    decq %rbp
    xorl %r11d,%r11d
    jmp .Lrun_checked_target
.Lfast_jump_2b:
    movzbl 3(%rbx),%ecx
    testl %ecx,%ecx
    jz .Lslow_decode
    testb $0x80,%cl
    jnz .Lslow_decode
    andl $0x7f,%eax
    shll $7,%ecx
    orl %ecx,%eax
    addq $4,%rbx
    decq %rbp
    xorl %r11d,%r11d
    jmp .Lrun_checked_target
.Lfast_jumpz:
    cmpb $1,2(%rbx)
    jne .Lslow_decode
    movzbl 3(%rbx),%eax
    testb $0x80,%al
    jnz .Lfast_jumpz_2b
    movzbl 1(%rbx),%ecx
    andl $15,%ecx
    addq $4,%rbx
    decq %rbp
    cmpq $0,48(%rsp,%rcx,8)
    jne .Lrun_next
    xorl %r11d,%r11d
    jmp .Lrun_checked_target
.Lfast_jumpz_2b:
    movzbl 4(%rbx),%edx
    testl %edx,%edx
    jz .Lslow_decode
    testb $0x80,%dl
    jnz .Lslow_decode
    movzbl 1(%rbx),%ecx
    andl $15,%ecx
    addq $5,%rbx
    decq %rbp
    cmpq $0,48(%rsp,%rcx,8)
    jne .Lrun_next
    andl $0x7f,%eax
    shll $7,%edx
    orl %edx,%eax
    xorl %r11d,%r11d
    jmp .Lrun_checked_target
.Lfast_call:
    cmpb $1,1(%rbx)
    jne .Lslow_decode
    movzbl 2(%rbx),%eax
    testb $0x80,%al
    jnz .Lfast_call_2b
    addq $3,%rbx
    decq %rbp
    movl $1,%r11d
    jmp .Lrun_checked_target
.Lfast_call_2b:
    movzbl 3(%rbx),%ecx
    testl %ecx,%ecx
    jz .Lslow_decode
    testb $0x80,%cl
    jnz .Lslow_decode
    andl $0x7f,%eax
    shll $7,%ecx
    orl %ecx,%eax
    addq $4,%rbx
    decq %rbp
    movl $1,%r11d
    jmp .Lrun_checked_target
.Lfast_frame:
    cmpb $0,1(%rbx)
    jne .Lslow_decode
    movzbl 2(%rbx),%eax
    testb $0x80,%al
    jnz .Lslow_decode
    shlb $1,%al
    sarb $1,%al
    movsbq %al,%rax
    addq $3,%rbx
    decq %rbp
    jmp .Lrun_frame_have_delta
.Lfast_ret:
    incq %rbx
    decq %rbp
    jmp .Lrun_ret
.Lfast_nop:
    incq %rbx
    decq %rbp
    jmp .Lrun_next
.Lrun_argc:
    movq 32(%r12),%rax
    jmp .Lrun_store
.Lrun_argv:
    movq 48(%rsp,%rdx,8),%r8
    xorl %eax,%eax
    cmpq 32(%r12),%r8
    jae .Lrun_store
    movq 40(%r12),%rax
    movq (%rax,%r8,8),%rax
    jmp .Lrun_store
.Lrun_callm:
    movl %eax,%r10d
    movl $8,%r9d
    jmp .Lrun_mem_base
.Lrun_mem:
    movl %eax,%r10d
    movq $8,%r9
    cmpl $23,%eax
    jb .Lrun_mem_width
    movq 16(%rsp),%r9
.Lrun_mem_width:
    cmpl $26,%eax
    je .Lrun_mem_base
    cmpq $1,%r9
    je .Lrun_mem_base
    cmpq $2,%r9
    je .Lrun_mem_base
    cmpq $4,%r9
    je .Lrun_mem_base
    cmpq $8,%r9
    jne .Lrun_opcode
.Lrun_mem_base:
    movq 48(%rsp,%rcx,8),%rdi
    cmpl $21,%eax
    je .Lrun_mem_load_base
    cmpl $23,%eax
    jne .Lrun_mem_offset
.Lrun_mem_load_base:
    movq 48(%rsp,%rdx,8),%rdi
.Lrun_mem_offset:
    movq 8(%rsp),%r8
.Lrun_mem_offset_ready:
    testq %r8,%r8
    js .Lrun_mem_negative
    addq %r8,%rdi
    jc .Lrun_memory
    jmp .Lrun_mem_bounds
.Lrun_mem_negative:
    addq %r8,%rdi
    jnc .Lrun_memory
.Lrun_mem_bounds:
    movq 72(%r12),%r8
    testq %r8,%r8
    jz .Lrun_memory
    movq %rdi,%rsi
    subq %r8,%rsi
    jb .Lrun_mem_mapped
    movq 16(%r12),%r8
    subq %r9,%r8
    jb .Lrun_mem_mapped
    cmpq %r8,%rsi
    jbe .Lrun_mem_access
.Lrun_mem_mapped:
#ifdef TAPE_KERNEL_L0
    /* The L0 dispatcher exposes only the linear arena, not guest mmap. */
    jmp .Lrun_memory
#else
    movl $1,%r8d
    cmpl $21,%r10d
    je .Lrun_mem_check_map
    cmpl $23,%r10d
    je .Lrun_mem_check_map
    cmpl $31,%r10d
    je .Lrun_mem_check_map
    movl $2,%r8d
.Lrun_mem_check_map:
    call hoststub_lnx_x86_64_map_access
    testq %rax,%rax
    jnz .Lrun_memory
#endif
.Lrun_mem_access:
    cmpl $31,%r10d
    je .Lrun_callm_target
    cmpl $26,%r10d
    je .Lrun_mem_zero
    cmpl $21,%r10d
    je .Lrun_mem_load
    cmpl $23,%r10d
    je .Lrun_mem_load
    movq 48(%rsp,%rdx,8),%rax
    cmpq $8,%r9
    je .Lrun_mem_st8
    cmpq $4,%r9
    je .Lrun_mem_st4
    cmpq $2,%r9
    je .Lrun_mem_st2
    movb %al,(%rdi)
    jmp .Lrun_next
.Lrun_mem_st2:
    movw %ax,(%rdi)
    jmp .Lrun_next
.Lrun_mem_st4:
    movl %eax,(%rdi)
    jmp .Lrun_next
.Lrun_mem_st8:
    movq %rax,(%rdi)
    jmp .Lrun_next
.Lrun_mem_load:
    cmpq $8,%r9
    je .Lrun_mem_ld8
    cmpq $4,%r9
    je .Lrun_mem_ld4
    cmpq $2,%r9
    je .Lrun_mem_ld2
    movsbq (%rdi),%rax
    jmp .Lrun_store
.Lrun_mem_ld2:
    movswq (%rdi),%rax
    jmp .Lrun_store
.Lrun_mem_ld4:
    movslq (%rdi),%rax
    jmp .Lrun_store
.Lrun_mem_ld8:
    movq (%rdi),%rax
    jmp .Lrun_store
.Lrun_mem_zero:
    movq %r9,%rcx
    xorl %eax,%eax
    rep stosb
    jmp .Lrun_next
.Lrun_jumpz:
    cmpq $0,48(%rsp,%rcx,8)
    jne .Lrun_next
.Lrun_jump:
    xorl %r11d,%r11d
    jmp .Lrun_branch_target
.Lrun_call:
    movl $1,%r11d
.Lrun_branch_target:
    testb $1,3(%rsp)
    jz .Lrun_code
    movq 8(%rsp),%rax
    jmp .Lrun_checked_target
.Lrun_callr:
    movl $3,%r11d
    movq 48(%rsp,%rcx,8),%rax
    jmp .Lrun_checked_target
.Lrun_callm_target:
    movl $3,%r11d
    movq (%rdi),%rax
.Lrun_checked_target:
    movq %r15,%rdx
    subq %r14,%rdx
    cmpq %rdx,%rax
    jae .Lrun_code
    movq %rax,%rdx
    shrq $3,%rdx
    movq 80(%r12),%r8
    movzbl (%r8,%rdx),%r8d
    movl %eax,%ecx
    andl $7,%ecx
    btl %ecx,%r8d
    jnc .Lrun_code
    cmpl $2,%r11d
    je .Lrun_lea_code_done
    cmpl $3,%r11d
    jne .Lrun_target_ready
    cmpq 65728(%rsp),%rax
    je .Lrun_target_ready
    /* An indirect target also needs a declared CODE relocation. */
    movq 8(%r12),%r8
    movq 164(%r8),%rdx
    movq 172(%r8),%rcx
    testb $15,%cl
    jnz .Lrun_code
    movq 56(%r12),%rsi
    subq %rdx,%rsi
    jb .Lrun_code
    cmpq %rsi,%rcx
    ja .Lrun_code
    addq %r8,%rdx
.Lrun_callr_relo:
    testq %rcx,%rcx
    jz .Lrun_code
    cmpb $0,8(%rdx)
    jne .Lrun_callr_next
    movslq 12(%rdx),%rsi
    cmpq %rax,%rsi
    jne .Lrun_callr_next
    movq %rax,65728(%rsp)
    jmp .Lrun_target_ready
.Lrun_callr_next:
    addq $16,%rdx
    subq $16,%rcx
    jmp .Lrun_callr_relo
.Lrun_target_ready:
    testl %r11d,%r11d
    jz .Lrun_branch_take
    movq 176(%rsp),%rcx
    cmpq $4096,%rcx
    jae .Lrun_stack
    movq 104(%rsp),%r8
    subq $8,%r8
    jc .Lrun_stack
    cmpq 184(%rsp),%r8
    jb .Lrun_stack
    movq %r8,104(%rsp)
    shlq $4,%rcx
    movq %rbx,192(%rsp,%rcx)
    movq %r8,200(%rsp,%rcx)
    incq 176(%rsp)
.Lrun_branch_take:
    leaq (%r14,%rax),%rbx
    jmp .Lrun_next
.Lrun_ret:
    movq 176(%rsp),%rcx
    testq %rcx,%rcx
    jnz .Lrun_ret_pop
    cmpq $5,0(%r12)
    jne .Lrun_stack
    movq 48(%rsp),%rax
    movq %rax,8(%r13)
    movq $0,24(%r13)
    jmp .Lrun_return
.Lrun_ret_pop:
    decq %rcx
    movq %rcx,176(%rsp)
    shlq $4,%rcx
    movq 104(%rsp),%r8
    cmpq 200(%rsp,%rcx),%r8
    jne .Lrun_stack
    addq $8,104(%rsp)
    movq 192(%rsp,%rcx),%rbx
    jmp .Lrun_next
.Lrun_frame:
    movq 8(%rsp),%rax
.Lrun_frame_have_delta:
    movq 104(%rsp),%rcx
    testq %rax,%rax
    js .Lrun_frame_release
    subq %rax,%rcx
    jb .Lrun_stack
    cmpq 184(%rsp),%rcx
    jb .Lrun_stack
    jmp .Lrun_frame_set
.Lrun_frame_release:
    subq %rax,%rcx
    jnc .Lrun_stack
    movq 72(%r12),%rax
    addq 16(%r12),%rax
    cmpq $4,0(%r12)
    jne .Lrun_frame_bound
    cmpq $0,40(%r12)
    cmovneq 40(%r12),%rax
.Lrun_frame_bound:
    cmpq %rax,%rcx
    ja .Lrun_stack
.Lrun_frame_set:
    movq %rcx,104(%rsp)
    jmp .Lrun_next
.Lrun_stack:
    movl $5,%edx
    jmp .Lrun_fault
.Lrun_imm:
    movq 8(%rsp),%rax
    jmp .Lrun_store
.Lrun_mov:
    movq 48(%rsp,%rdx,8),%rax
.Lrun_store:
    movq %rax,48(%rsp,%rcx,8)
    jmp .Lrun_next
.Lop_add:
    movq 48(%rsp,%rdx,8),%rax
    addq 48(%rsp,%r10,8),%rax
    movq %rax,48(%rsp,%rcx,8)
    jmp .Lrun_next
.Lop_sub:
    movq 48(%rsp,%rdx,8),%rax
    subq 48(%rsp,%r10,8),%rax
    movq %rax,48(%rsp,%rcx,8)
    jmp .Lrun_next
.Lop_mul:
    movq 48(%rsp,%rdx,8),%rax
    imulq 48(%rsp,%r10,8),%rax
    movq %rax,48(%rsp,%rcx,8)
    jmp .Lrun_next
.Lop_xor:
    movq 48(%rsp,%rdx,8),%rax
    xorq 48(%rsp,%r10,8),%rax
    movq %rax,48(%rsp,%rcx,8)
    jmp .Lrun_next
.Lop_and:
    movq 48(%rsp,%rdx,8),%rax
    andq 48(%rsp,%r10,8),%rax
    movq %rax,48(%rsp,%rcx,8)
    jmp .Lrun_next
.Lop_or:
    movq 48(%rsp,%rdx,8),%rax
    orq 48(%rsp,%r10,8),%rax
    movq %rax,48(%rsp,%rcx,8)
    jmp .Lrun_next
.Lop_shl:
    movq 48(%rsp,%rdx,8),%rax
    movl %ecx,%r8d
    movq 48(%rsp,%r10,8),%rcx
    shlq %cl,%rax
    movq %rax,48(%rsp,%r8,8)
    jmp .Lrun_next
.Lop_sar:
    movq 48(%rsp,%rdx,8),%rax
    movl %ecx,%r8d
    movq 48(%rsp,%r10,8),%rcx
    sarq %cl,%rax
    movq %rax,48(%rsp,%r8,8)
    jmp .Lrun_next
.Lop_shr:
    movq 48(%rsp,%rdx,8),%rax
    movl %ecx,%r8d
    movq 48(%rsp,%r10,8),%rcx
    shrq %cl,%rax
    movq %rax,48(%rsp,%r8,8)
    jmp .Lrun_next
.Lrun_divide:
    movq 48(%rsp,%r10,8),%r9
    movl %eax,%r10d
    movq 48(%rsp,%rdx,8),%rax
    testq %r9,%r9
    jz .Lrun_opcode
    cmpl $13,%r10d
    jae .Lrun_divide_unsigned
    cmpq $-1,%r9
    jne .Lrun_divide_signed
    movabsq $0x8000000000000000,%r8
    cmpq %r8,%rax
    je .Lrun_opcode
.Lrun_divide_signed:
    cqto
    idivq %r9
    jmp .Lrun_divide_result
.Lrun_divide_unsigned:
    xorl %edx,%edx
    divq %r9
.Lrun_divide_result:
    testl $1,%r10d
    cmovzq %rdx,%rax
    jmp .Lrun_store
.Lop_slt:
    movq 48(%rsp,%rdx,8),%r8
    xorl %eax,%eax
    cmpq 48(%rsp,%r10,8),%r8
    setl %al
    movq %rax,48(%rsp,%rcx,8)
    jmp .Lrun_next
.Lop_sle:
    movq 48(%rsp,%rdx,8),%r8
    xorl %eax,%eax
    cmpq 48(%rsp,%r10,8),%r8
    setle %al
    movq %rax,48(%rsp,%rcx,8)
    jmp .Lrun_next
.Lop_ult:
    movq 48(%rsp,%rdx,8),%r8
    xorl %eax,%eax
    cmpq 48(%rsp,%r10,8),%r8
    setb %al
    movq %rax,48(%rsp,%rcx,8)
    jmp .Lrun_next
.Lop_ule:
    movq 48(%rsp,%rdx,8),%r8
    xorl %eax,%eax
    cmpq 48(%rsp,%r10,8),%r8
    setbe %al
    movq %rax,48(%rsp,%rcx,8)
    jmp .Lrun_next
.Lop_eq:
    movq 48(%rsp,%rdx,8),%r8
    xorl %eax,%eax
    cmpq 48(%rsp,%r10,8),%r8
    sete %al
    movq %rax,48(%rsp,%rcx,8)
    jmp .Lrun_next
.Lop_ne:
    movq 48(%rsp,%rdx,8),%r8
    xorl %eax,%eax
    cmpq 48(%rsp,%r10,8),%r8
    setne %al
    movq %rax,48(%rsp,%rcx,8)
    jmp .Lrun_next
.Lrun_lea:
    movq 8(%rsp),%rax
    testb $1,3(%rsp)
    jz .Lrun_lea_code
    cmpq 16(%r12),%rax
    ja .Lrun_memory
    movq 72(%r12),%rdx
    testq %rdx,%rdx
    jz .Lrun_memory
    addq %rdx,%rax
    jc .Lrun_memory
    jmp .Lrun_store
.Lrun_lea_code:
    movl $2,%r11d
    jmp .Lrun_checked_target
.Lrun_lea_code_done:
    movzbl 4(%rsp),%ecx
    andl $15,%ecx
    jmp .Lrun_store
.Lrun_sys:
    testb $1,3(%rsp)
    jz .Lrun_host
    movq 8(%rsp),%rdi
    cmpq $37,%rdi
    je .Lrun_token_scan
    cmpq $15,%rdi
    ja .Lrun_host
    cmpq $7,%rdi
    je .Lrun_host
    testq %rdi,%rdi
    jz .Lrun_exit
    cmpq $11,%rdi
    jae .Lrun_mem_builtin
    cmpq $3,%rdi
    jne .Lrun_sys_dispatch
    cmpl $44,%eax
    jne .Lrun_host
.Lrun_sys_dispatch:
    movq 64(%r12),%r11
    testq %r11,%r11
    jz .Lrun_host
    movq 48(%rsp,%rcx,8),%rsi
    movq 48(%rsp,%rdx,8),%rdx
    movzbl 5(%rsp),%ecx
    movl %ecx,%r10d
    andl $15,%ecx
    movq 48(%rsp,%rcx,8),%rcx
    xorl %r8d,%r8d
    xorl %r9d,%r9d
    cmpl $44,%eax
    jne .Lrun_sys_short
    shrl $4,%r10d
    movq 48(%rsp,%r10,8),%r8
    movzbl 6(%rsp),%r10d
    movl %r10d,%eax
    andl $15,%eax
    movq 48(%rsp,%rax,8),%r9
    shrl $4,%r10d
    movq 48(%rsp,%r10,8),%rax
    cmpq $3,%rdi
    jne .Lrun_sys_call
    /* Linux tape uses MAP_SHARED/PRIVATE and MAP_ANONYMOUS. Do not
       accept fixed mappings or flags outside this tape dialect subset. */
    testq $-36,%r8
    jnz .Lrun_sys_einval
    movl %r8d,%r10d
    andl $3,%r8d
    shrl $3,%r10d
    orl %r10d,%r8d
    jmp .Lrun_sys_call
.Lrun_sys_short:
    cmpq $8,%rdi
    je .Lrun_fstat
    xorl %eax,%eax
.Lrun_sys_call:
    subq $16,%rsp
    movq %rax,(%rsp)
    call *%r11
    addq $16,%rsp
.Lrun_sys_result:
    movq %rax,48(%rsp)
    jmp .Lrun_next
.Lrun_sys_einval:
    movq $-22,%rax
    jmp .Lrun_sys_result
.pushsection .rodata
.Lstat_kind:
    .zero 98
    .byte 6,2,4,0,8
    .zero 5
    .byte 10
    .zero 3
    .byte 1,0,0,12
    .zero 140
.popsection
.Lrun_fstat:
    /* Project the Linux x86_64 fields consumed by sys.fs from hs_stat64.
       Fields not supplied by the frozen ABI are not part of this projection. */
    movq %rdx,%rdi
    movq %rdx,%rax
    subq 72(%r12),%rax
    jb .Lrun_fstat_mapped
    movq 16(%r12),%r9
    subq $144,%r9
    jb .Lrun_fstat_mapped
    cmpq %r9,%rax
    jbe .Lrun_fstat_call
.Lrun_fstat_mapped:
#ifdef TAPE_KERNEL_L0
    movq $-14,%rax
    jmp .Lrun_sys_result
#else
    subq $16,%rsp
    movq %rsi,(%rsp)
    movq %r11,8(%rsp)
    movl $144,%r9d
    movl $2,%r8d
    call hoststub_lnx_x86_64_map_access
    movq (%rsp),%rsi
    movq 8(%rsp),%r11
    addq $16,%rsp
    testq %rax,%rax
    jnz .Lrun_sys_result
#endif
.Lrun_fstat_call:
    subq $80,%rsp
    movq %rdi,8(%rsp)
    movq %rdi,%rdx
    movl $8,%edi
    movq $0,(%rsp)
    call *%r11
    testq %rax,%rax
    jnz .Lrun_fstat_done
    movq 8(%rsp),%rdi
    movq %rdi,%rsi
    leaq 16(%rsp),%rdi
    movl $8,%ecx
    rep movsq
    movq 8(%rsp),%rdi
    xorl %eax,%eax
    movl $18,%ecx
    rep stosq
    movq 8(%rsp),%rdi
    movq 16(%rsp),%rax
    movq %rax,48(%rdi)
    movq 24(%rsp),%rax
    movq %rax,8(%rdi)
    movq 32(%rsp),%rax
    movq %rax,0(%rdi)
    movl 56(%rsp),%eax
    movzbl 60(%rsp),%ecx
    leaq .Lstat_kind(%rip),%rdx
    movzbl (%rdx,%rcx),%ecx
    shll $12,%ecx
    orl %ecx,%eax
    movl %eax,24(%rdi)
    movq 64(%rsp),%rax
    movq %rax,28(%rdi)
    movq 72(%rsp),%rax
    movq %rax,40(%rdi)
    movl $1000000000,%ecx
    movq 40(%rsp),%rax
    cqto
    idivq %rcx
    testq %rdx,%rdx
    jns .Lrun_fstat_mtime
    decq %rax
    addq %rcx,%rdx
.Lrun_fstat_mtime:
    movq %rax,88(%rdi)
    movq %rdx,96(%rdi)
    movq 48(%rsp),%rax
    cqto
    idivq %rcx
    testq %rdx,%rdx
    jns .Lrun_fstat_ctime
    decq %rax
    addq %rcx,%rdx
.Lrun_fstat_ctime:
    movq %rax,104(%rdi)
    movq %rdx,112(%rdi)
    xorl %eax,%eax
.Lrun_fstat_done:
    addq $80,%rsp
    jmp .Lrun_sys_result
.Lrun_token_scan:
    movq 48(%rsp,%rcx,8),%rsi
    movq 48(%rsp,%rdx,8),%r9
    movzbl 5(%rsp),%ecx
    andl $15,%ecx
    movq 48(%rsp,%rcx,8),%r8
    cmpq $256,%r9
    ja .Lrun_memory
    movq 72(%r12),%rdx
    testq %rdx,%rdx
    jz .Lrun_memory
    movq %rsi,%rcx
    subq %rdx,%rcx
    movq 16(%r12),%rdx
    subq %r9,%rdx
    jb .Lrun_memory
    cmpq %rdx,%rcx
    ja .Lrun_memory
    xorl %ecx,%ecx
    leaq .Ltoken_id_bytes(%rip),%rdi
    movl %r8d,%eax
    shrq $32,%r8
    jnz .Lrun_operand_mode
.Lrun_token_loop:
    cmpq %r9,%rcx
    je .Lrun_token_done
    movzbl (%rsi,%rcx),%edx
    cmpb $0,(%rdi,%rdx)
    je .Lrun_token_done
    imull $33,%eax,%eax
    addl %edx,%eax
    incq %rcx
    jmp .Lrun_token_loop
.Lrun_token_done:
    shlq $32,%rcx
    orq %rcx,%rax
    jmp .Lrun_sys_result
.Lrun_operand_mode:
    cmpq $2,%r8
    ja .Lrun_host
    xorl %eax,%eax
.Lrun_operand_next:
    cmpq %r9,%rcx
    je .Lrun_token_done
    movzbl (%rsi,%rcx),%edx
    leaq 1(%rcx),%r10
    movzbl (%rdi,%rdx),%r11d
    testl %r11d,%r11d
    jz .Lrun_operand_sep
    cmpl $3,%r11d
    jne .Lrun_operand_tail
    cmpq $2,%r8
    jne .Lrun_token_done
    cmpl $114,%edx
    je .Lrun_operand_reg
    cmpl $116,%edx
    je .Lrun_operand_reg
    cmpl $118,%edx
    jne .Lrun_token_done
.Lrun_operand_reg:
    cmpq %r9,%r10
    je .Lrun_token_done
    movzbl (%rsi,%r10),%edx
    subl $48,%edx
    cmpl $9,%edx
    ja .Lrun_token_done
    incq %r10
.Lrun_operand_tail:
    cmpq %r9,%r10
    je .Lrun_token_done
    movzbl (%rsi,%r10),%edx
    cmpb $0,(%rdi,%rdx)
    je .Lrun_operand_advance
    incq %r10
    jmp .Lrun_operand_tail
.Lrun_operand_sep:
    cmpl $34,%edx
    je .Lrun_token_done
.Lrun_operand_advance:
    movq %r10,%rcx
    jmp .Lrun_operand_next
.pushsection .rodata
.Ltoken_id_bytes:
    .zero 36
    .byte 1
    .zero 9
    .byte 1
    .zero 1
    .fill 10,1,1
    .zero 7
    .fill 26,1,3
    .zero 4
    .byte 3
    .zero 1
    .fill 26,1,3
    .zero 133
.popsection
.Lrun_mem_builtin:
    movq 48(%rsp,%rcx,8),%rsi
    movq 48(%rsp,%rdx,8),%rdx
    movzbl 5(%rsp),%ecx
    andl $15,%ecx
    movq 48(%rsp,%rcx,8),%rcx
    subq $32,%rsp
    movq %rdi,0(%rsp)
    movq %rsi,8(%rsp)
    movq %rdx,16(%rsp)
    movq %rcx,24(%rsp)
    cmpq $11,%rdi
    je .Lmb_copy
    cmpq $12,%rdi
    je .Lmb_cmp
    cmpq $13,%rdi
    je .Lmb_chr
    cmpq $15,%rdi
    je .Lmb_sha256
    testq %rcx,%rcx
    jz .Lmb_ok_zero
    movq %rsi,%rdi
    movq %rcx,%r9
    movl $2,%r8d
    call .Lmb_check
    testq %rax,%rax
    jnz .Lmb_err
    movq 8(%rsp),%rdi
    movzbl 16(%rsp),%eax
    movq 24(%rsp),%rcx
    rep stosb
    jmp .Lmb_ok_zero
.Lmb_copy:
    testq %rcx,%rcx
    jz .Lmb_ok_zero
    movq %rsi,%rdi
    movq %rcx,%r9
    movl $2,%r8d
    call .Lmb_check
    testq %rax,%rax
    jnz .Lmb_err
    movq 16(%rsp),%rdi
    movq 24(%rsp),%r9
    movl $1,%r8d
    call .Lmb_check
    testq %rax,%rax
    jnz .Lmb_err
    movq 8(%rsp),%rdi
    movq 16(%rsp),%rsi
    movq 24(%rsp),%rcx
    cmpq %rsi,%rdi
    je .Lmb_ok_zero
    jb .Lmb_copy_fwd
    leaq -1(%rdi,%rcx),%rdi
    leaq -1(%rsi,%rcx),%rsi
    std
    rep movsb
    cld
    jmp .Lmb_ok_zero
.Lmb_copy_fwd:
    rep movsb
    jmp .Lmb_ok_zero
.Lmb_cmp:
    testq %rcx,%rcx
    jz .Lmb_ok_zero
    movq %rsi,%rdi
    movq %rcx,%r9
    movl $1,%r8d
    call .Lmb_check
    testq %rax,%rax
    jnz .Lmb_err
    movq 16(%rsp),%rdi
    movq 24(%rsp),%r9
    movl $1,%r8d
    call .Lmb_check
    testq %rax,%rax
    jnz .Lmb_err
    movq 8(%rsp),%rsi
    movq 16(%rsp),%rdi
    movq 24(%rsp),%rcx
    repe cmpsb
    je .Lmb_ok_zero
    movzbl -1(%rsi),%eax
    movzbl -1(%rdi),%ecx
    subq %rcx,%rax
    jmp .Lmb_done
.Lmb_chr:
    testq %rcx,%rcx
    jz .Lmb_err
    movq %rsi,%rdi
    movq %rcx,%r9
    movl $1,%r8d
    call .Lmb_check
    testq %rax,%rax
    jnz .Lmb_err
    movq 8(%rsp),%rdi
    movq %rdi,%rdx
    movzbl 16(%rsp),%eax
    movq 24(%rsp),%rcx
    repne scasb
    jne .Lmb_err
    subq %rdx,%rdi
    leaq -1(%rdi),%rax
    jmp .Lmb_done
.Lmb_sha256:
    movq 16(%rsp),%rax
    testq %rax,%rax
    js .Lmb_err
    movq 24(%rsp),%rdi
    movl $65,%r9d
    movl $2,%r8d
    call .Lmb_check
    testq %rax,%rax
    jnz .Lmb_err
    movq 16(%rsp),%r9
    testq %r9,%r9
    jz .Lmb_sha256_run
    movq 8(%rsp),%rdi
    movl $1,%r8d
    call .Lmb_check
    testq %rax,%rax
    jnz .Lmb_err
.Lmb_sha256_run:
    movq 8(%rsp),%rdi
    movq 16(%rsp),%rsi
    movq 24(%rsp),%rdx
    call .Lsha256_hex
    jmp .Lmb_ok_zero
.pushsection .rodata
.align 4
.Lsha256_k:
    .long 0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5
    .long 0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5
    .long 0xd807aa98,0x12835b01,0x243185be,0x550c7dc3
    .long 0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174
    .long 0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc
    .long 0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da
    .long 0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7
    .long 0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967
    .long 0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13
    .long 0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85
    .long 0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3
    .long 0xd192e819,0xd6990624,0xf40e3585,0x106aa070
    .long 0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5
    .long 0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3
    .long 0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208
    .long 0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2
.Lsha256_hx:
    .ascii "0123456789abcdef"
.popsection
.Lsha256_block:
    xorl %ecx,%ecx
.Lshab_w0:
    movl (%rdi,%rcx,4),%eax
    bswapl %eax
    movl %eax,8(%rsp,%rcx,4)
    incq %rcx
    cmpq $16,%rcx
    jb .Lshab_w0
.Lshab_w1:
    movl 8-60(%rsp,%rcx,4),%eax
    movl %eax,%edx
    movl %eax,%esi
    rorl $7,%eax
    rorl $18,%edx
    shrl $3,%esi
    xorl %edx,%eax
    xorl %esi,%eax
    movl 8-8(%rsp,%rcx,4),%edx
    movl %edx,%esi
    movl %edx,%r8d
    rorl $17,%edx
    rorl $19,%esi
    shrl $10,%r8d
    xorl %esi,%edx
    xorl %r8d,%edx
    addl 8-64(%rsp,%rcx,4),%eax
    addl 8-28(%rsp,%rcx,4),%eax
    addl %edx,%eax
    movl %eax,8(%rsp,%rcx,4)
    incq %rcx
    cmpq $64,%rcx
    jb .Lshab_w1
    movl 328(%rsp),%eax
    movl 332(%rsp),%ebx
    movl 336(%rsp),%edx
    movl 340(%rsp),%esi
    movl 344(%rsp),%edi
    movl 348(%rsp),%ebp
    movl 352(%rsp),%r8d
    movl 356(%rsp),%r9d
    xorl %ecx,%ecx
.Lshab_round:
    movl %edi,%r10d
    rorl $6,%r10d
    movl %edi,%r11d
    rorl $11,%r11d
    xorl %r11d,%r10d
    movl %edi,%r11d
    rorl $25,%r11d
    xorl %r11d,%r10d
    addl %r10d,%r9d
    movl %edi,%r10d
    andl %ebp,%r10d
    movl %edi,%r11d
    notl %r11d
    andl %r8d,%r11d
    xorl %r11d,%r10d
    addl %r10d,%r9d
    addl (%r15,%rcx,4),%r9d
    addl 8(%rsp,%rcx,4),%r9d
    movl %r9d,%r10d
    movl %r8d,%r9d
    movl %ebp,%r8d
    movl %edi,%ebp
    leal (%esi,%r10d),%edi
    movl %eax,%esi
    rorl $2,%esi
    movl %eax,%r11d
    rorl $13,%r11d
    xorl %r11d,%esi
    movl %eax,%r11d
    rorl $22,%r11d
    xorl %r11d,%esi
    addl %r10d,%esi
    movl %ebx,%r10d
    orl %edx,%r10d
    andl %eax,%r10d
    movl %ebx,%r11d
    andl %edx,%r11d
    orl %r11d,%r10d
    addl %r10d,%esi
    movl %esi,%r10d
    movl %edx,%esi
    movl %ebx,%edx
    movl %eax,%ebx
    movl %r10d,%eax
    incq %rcx
    cmpq $64,%rcx
    jb .Lshab_round
    addl %eax,328(%rsp)
    addl %ebx,332(%rsp)
    addl %edx,336(%rsp)
    addl %esi,340(%rsp)
    addl %edi,344(%rsp)
    addl %ebp,348(%rsp)
    addl %r8d,352(%rsp)
    addl %r9d,356(%rsp)
    ret
.Lsha256_hex:
    pushq %rbx
    pushq %rbp
    pushq %r12
    pushq %r13
    pushq %r14
    pushq %r15
    subq $360,%rsp
    movq %rdi,%r12
    movq %rsi,%r13
    leaq 0(,%rsi,8),%r14
    movq %rdx,352(%rsp)
    leaq .Lsha256_k(%rip),%r15
    movl $0x6a09e667,320(%rsp)
    movl $0xbb67ae85,324(%rsp)
    movl $0x3c6ef372,328(%rsp)
    movl $0xa54ff53a,332(%rsp)
    movl $0x510e527f,336(%rsp)
    movl $0x9b05688c,340(%rsp)
    movl $0x1f83d9ab,344(%rsp)
    movl $0x5be0cd19,348(%rsp)
.Lsha_full_loop:
    cmpq $64,%r13
    jb .Lsha_tail
    movq %r12,%rdi
    call .Lsha256_block
    addq $64,%r12
    subq $64,%r13
    jmp .Lsha_full_loop
.Lsha_tail:
    leaq 256(%rsp),%rdi
    movq %r12,%rsi
    movq %r13,%rcx
    rep movsb
    movb $0x80,(%rdi)
    incq %rdi
    incq %r13
    cmpq $56,%r13
    jbe .Lsha_pad_final
    movl $64,%ecx
    subl %r13d,%ecx
    xorl %eax,%eax
    rep stosb
    leaq 256(%rsp),%rdi
    call .Lsha256_block
    leaq 256(%rsp),%rdi
    xorl %r13d,%r13d
.Lsha_pad_final:
    movl $56,%ecx
    subl %r13d,%ecx
    xorl %eax,%eax
    rep stosb
    movq %r14,%rax
    bswapq %rax
    movq %rax,312(%rsp)
    leaq 256(%rsp),%rdi
    call .Lsha256_block
    movq 352(%rsp),%rdi
    leaq .Lsha256_hx(%rip),%rsi
    xorl %ecx,%ecx
.Lsha_hex_word:
    movl 320(%rsp,%rcx,4),%eax
    movl $8,%edx
.Lsha_hex_nib:
    roll $4,%eax
    movl %eax,%r8d
    andl $15,%r8d
    movzbl (%rsi,%r8),%r8d
    movb %r8b,(%rdi)
    incq %rdi
    decl %edx
    jnz .Lsha_hex_nib
    incq %rcx
    cmpq $8,%rcx
    jb .Lsha_hex_word
    movb $0,(%rdi)
    addq $360,%rsp
    popq %r15
    popq %r14
    popq %r13
    popq %r12
    popq %rbp
    popq %rbx
    ret
.Lmb_check:
    cmpq $0,72(%r12)
    je .Lmb_check_fail
    movq %rdi,%rax
    subq 72(%r12),%rax
    jb .Lmb_check_mapped
    movq 16(%r12),%r10
    subq %r9,%r10
    jb .Lmb_check_mapped
    cmpq %r10,%rax
    ja .Lmb_check_mapped
    xorl %eax,%eax
    ret
.Lmb_check_mapped:
#ifdef TAPE_KERNEL_L0
    jmp .Lmb_check_fail
#else
    subq $8,%rsp
    call hoststub_lnx_x86_64_map_access
    addq $8,%rsp
    ret
#endif
.Lmb_check_fail:
    movq $-14,%rax
    ret
.Lmb_ok_zero:
    xorl %eax,%eax
    jmp .Lmb_done
.Lmb_err:
    movq $-1,%rax
.Lmb_done:
    addq $32,%rsp
    jmp .Lrun_sys_result
.Lrun_memory:
    movl $2,%edx
    jmp .Lrun_fault
.Lrun_host:
    movl $6,%edx
    jmp .Lrun_fault
.Lrun_exit:
    movq 48(%rsp,%rcx,8),%rax
    movq %rax,8(%r13)
    movq $0,24(%r13)
    jmp .Lrun_return
.Lrun_container:
    movl $2,%eax
    movq $7,32(%r13)
    jmp .Lrun_status
.Lrun_code:
    movl $3,%edx
    jmp .Lrun_fault
.Lrun_opcode:
    movl $1,%edx
.Lrun_fault:
    movl $2,%eax
    movq %rdx,32(%r13)
    jmp .Lrun_status_pc
.Lrun_budget:
    movl $3,%eax
.Lrun_status_pc:
    movq 65736(%rsp),%rdx
    subq %r14,%rdx
    movq %rdx,24(%r13)
.Lrun_status:
    movq %rax,0(%r13)
.Lrun_return:
    movq 65744(%rsp),%rdx
    subq %rbp,%rdx
    movq %rdx,16(%r13)
    addq $65768,%rsp
    popq %rbp
    popq %r15
    popq %r14
    popq %r13
    popq %r12
    popq %rbx
    ret
.Lrun_noresult:
    movl $2,%eax
    ret
.size tape_run_x86_64,.-tape_run_x86_64

.section .rodata
/* A1 PIC relative jump table for opcodes 0..47 (zero relocations). */
.p2align 2
.Lrun_jtab:
    .long .Lrun_imm-.Lrun_jtab          /* 0: imm */
    .long .Lrun_mov-.Lrun_jtab          /* 1: mov */
    .long .Lop_add-.Lrun_jtab           /* 2: add */
    .long .Lop_sub-.Lrun_jtab           /* 3: sub */
    .long .Lop_mul-.Lrun_jtab           /* 4: mul */
    .long .Lop_xor-.Lrun_jtab           /* 5: xor */
    .long .Lop_and-.Lrun_jtab           /* 6: and */
    .long .Lop_or-.Lrun_jtab            /* 7: or */
    .long .Lop_shl-.Lrun_jtab           /* 8: shl */
    .long .Lop_sar-.Lrun_jtab           /* 9: sar */
    .long .Lop_shr-.Lrun_jtab           /* 10: shr */
    .long .Lrun_divide-.Lrun_jtab       /* 11: sdiv */
    .long .Lrun_divide-.Lrun_jtab       /* 12: srem */
    .long .Lrun_divide-.Lrun_jtab       /* 13: udiv */
    .long .Lrun_divide-.Lrun_jtab       /* 14: urem */
    .long .Lop_slt-.Lrun_jtab           /* 15: slt */
    .long .Lop_sle-.Lrun_jtab           /* 16: sle */
    .long .Lop_ult-.Lrun_jtab           /* 17: ult */
    .long .Lop_ule-.Lrun_jtab           /* 18: ule */
    .long .Lop_eq-.Lrun_jtab            /* 19: eq */
    .long .Lop_ne-.Lrun_jtab            /* 20: ne */
    .long .Lrun_mem-.Lrun_jtab          /* 21: load64 */
    .long .Lrun_mem-.Lrun_jtab          /* 22: store64 */
    .long .Lrun_mem-.Lrun_jtab          /* 23: loadn */
    .long .Lrun_mem-.Lrun_jtab          /* 24: storen */
    .long .Lrun_lea-.Lrun_jtab          /* 25: lea */
    .long .Lrun_mem-.Lrun_jtab          /* 26: zero */
    .long .Lrun_jump-.Lrun_jtab         /* 27: jump */
    .long .Lrun_jumpz-.Lrun_jtab        /* 28: jumpz */
    .long .Lrun_call-.Lrun_jtab         /* 29: call */
    .long .Lrun_callr-.Lrun_jtab        /* 30: callr */
    .long .Lrun_callm-.Lrun_jtab        /* 31: callm */
    .long .Lrun_opcode-.Lrun_jtab       /* 32 */
    .long .Lrun_opcode-.Lrun_jtab       /* 33 */
    .long .Lrun_opcode-.Lrun_jtab       /* 34 */
    .long .Lrun_opcode-.Lrun_jtab       /* 35 */
    .long .Lrun_opcode-.Lrun_jtab       /* 36 */
    .long .Lrun_ret-.Lrun_jtab          /* 37: ret */
    .long .Lrun_frame-.Lrun_jtab        /* 38: frame */
    .long .Lrun_opcode-.Lrun_jtab       /* 39 */
    .long .Lrun_opcode-.Lrun_jtab       /* 40 */
    .long .Lrun_opcode-.Lrun_jtab       /* 41 */
    .long .Lrun_exit-.Lrun_jtab         /* 42: exit */
    .long .Lrun_sys-.Lrun_jtab          /* 43: sys */
    .long .Lrun_sys-.Lrun_jtab          /* 44: sys6 */
    .long .Lrun_argc-.Lrun_jtab         /* 45: argc */
    .long .Lrun_argv-.Lrun_jtab         /* 46: argv */
    .long .Lrun_next-.Lrun_jtab         /* 47: nop */
/* High nibble: immediate operands. Low nibble: register operands.
   Order is the opcode order in exec/facts/tape-shape.tsv. */
.Lshape:
    .byte 0x11,0x02
    .fill 19,1,0x03
    .byte 0x12,0x12,0x22,0x22,0x11,0x21,0x10,0x11,0x10,0x01,0x11
    .byte 0x02,0x02,0x51,0x11,0x11,0x00,0x10,0x11,0x01,0x02,0x01
    .byte 0x13,0x16,0x01,0x02,0x00
    .fill 14,1,0x03
    .fill 10,1,0x02
#ifdef TAPE_KERNEL_L0
/* UNIKERN1 envelope. Tape VM v1 receives its sole host dispatcher in args[8];
   the envelope's service slot is reserved and remains zero. */
.globl _kernel_entry
.set _kernel_entry,tape_run_x86_64
.data
.balign 8
.globl _kernel_service
_kernel_service: .quad 0
#endif
.section .note.GNU-stack,"",@progbits
