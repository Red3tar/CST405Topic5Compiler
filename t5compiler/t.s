# ============ Generated MIPS ============
.data
__nl: .asciiz "\n"

.text
.globl main

# ==== function grade ====
fn_grade:
    addi $sp, $sp, -16        # build activation record
    sw   $ra, 12($sp)        # save return address
    sw   $a0, 0($sp)        # parameter s
fn_grade__epilogue:
    lw   $ra, 12($sp)        # restore return address
    addi $sp, $sp, 16        # discard activation record
    jr   $ra                 # return to caller

# ==== function main ====
main:
    addi $sp, $sp, -16        # build activation record
    sw   $ra, 12($sp)        # save return address
    # int x  ->  0($sp)
    li   $t0, 2
    move $t1, $t0            # x = 2
    li   $t2, 77
    move $t1, $t2            # x = 77
    li   $t3, 4
    move $t1, $t3            # x = 4
    li   $t4, 3
    move $a0, $t4            # argument 3
    # write back live values (caller-saved registers before call)
    # spill: x -> memory
    sw   $t1, 0($sp)        # x
    jal  fn_grade
    move $t0, $v0            # t0 = return value
    move $a0, $t0            # print t0
    li   $v0, 1
    syscall
    la   $a0, __nl
    li   $v0, 4
    syscall
    li   $t1, 8
    move $a0, $t1            # argument 8
    # write back live values (caller-saved registers before call)
    # spill: t0 -> memory
    sw   $t0, 4($sp)        # t0
    jal  fn_grade
    move $t0, $v0            # t0 = return value
    move $a0, $t0            # print t0
    li   $v0, 1
    syscall
    la   $a0, __nl
    li   $v0, 4
    syscall
    li   $t1, 0
    move $v0, $t1            # return 0
    # write back live values (before return)
    # spill: t0 -> memory
    sw   $t0, 4($sp)        # t0
    j    main__epilogue
main__epilogue:
    lw   $ra, 12($sp)        # restore return address
    addi $sp, $sp, 16        # discard activation record
    li   $v0, 10             # syscall 10 = exit
    syscall
