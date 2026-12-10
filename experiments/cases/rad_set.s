.set noreorder
probe:
    lw    $a0, 28($a0)
    sll   $v1, $a1, 2
    addu  $v1, $v1, $a1
    sll   $v1, $v1, 4
    beqz  $a0, .L1
    addu  $v1, $a0, $v1
    swc1  $f12, 16($v1)
    nop
.L1:
    jr    $ra
    nop
