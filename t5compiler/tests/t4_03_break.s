# ============ Generated MIPS ============
.data
__nl: .asciiz "\n"

.text
.globl main

# ==== function main ====
main:
    addi $sp, $sp, -16        # build activation record
    sw   $ra, 12($sp)        # save return address
    # int i  ->  0($sp)
    li   $t0, 0
    move $t1, $t0            # i = 0
    # write back live values (control-flow join)
    # spill: i -> memory
    sw   $t1, 0($sp)        # i
L0:
    lw   $t0, 0($sp)        # i
    li   $t1, 100
    slt  $t2, $t0, $t1       # t0 = i slt 100
    # if !t0 goto L1
    # write back live values (before conditional branch)
    # spill: t0 -> memory
    sw   $t2, 4($sp)        # t0
    beq  $t2, $zero, L1
    lw   $t0, 0($sp)        # i
    li   $t1, 7
    add  $t2, $t0, $t1       # t0 = i add 7
    move $t0, $t2            # i = t0
    # write back live values (before branch)
    # spill: i -> memory
    sw   $t0, 0($sp)        # i
    # spill: t0 -> memory
    sw   $t2, 4($sp)        # t0
    j    L1
L1:
    lw   $t0, 0($sp)        # i
    li   $t1, 14
    add  $t2, $t0, $t1       # t0 = i add 14
    move $a0, $t2            # print t0
    li   $v0, 1
    syscall
    la   $a0, __nl
    li   $v0, 4
    syscall
    li   $t3, 0
    move $t0, $t3            # i = 0
    move $t0, $t3            # i = 0
    # write back live values (control-flow join)
    # spill: i -> memory
    sw   $t0, 0($sp)        # i
    # spill: t0 -> memory
    sw   $t2, 4($sp)        # t0
L2:
    lw   $t0, 0($sp)        # i
    li   $t1, 100
    slt  $t2, $t0, $t1       # t0 = i slt 100
    # if !t0 goto L4
    # write back live values (before conditional branch)
    # spill: t0 -> memory
    sw   $t2, 4($sp)        # t0
    beq  $t2, $zero, L4
    j    L4
L3:
    lw   $t0, 0($sp)        # i
    li   $t1, 1
    add  $t2, $t0, $t1       # t0 = i add 1
    move $t0, $t2            # i = t0
    # write back live values (before branch)
    # spill: i -> memory
    sw   $t0, 0($sp)        # i
    # spill: t0 -> memory
    sw   $t2, 4($sp)        # t0
    j    L2
L4:
    lw   $t0, 0($sp)        # i
    li   $t1, 4
    add  $t2, $t0, $t1       # t0 = i add 4
    move $a0, $t2            # print t0
    li   $v0, 1
    syscall
    la   $a0, __nl
    li   $v0, 4
    syscall
    li   $t3, 0
    move $v0, $t3            # return 0
    # write back live values (before return)
    # spill: t0 -> memory
    sw   $t2, 4($sp)        # t0
    j    main__epilogue
main__epilogue:
    lw   $ra, 12($sp)        # restore return address
    addi $sp, $sp, 16        # discard activation record
    li   $v0, 10             # syscall 10 = exit
    syscall
