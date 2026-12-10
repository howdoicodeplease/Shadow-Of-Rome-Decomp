.set noreorder
probe:
    lbu   $v1, 20($a0)
    addiu $v0, $gp, -31856
    sll   $v1, $v1, 2
    addu  $v0, $v0, $v1
    lw    $v0, 0($v0)
    jr    $v0
    nop
