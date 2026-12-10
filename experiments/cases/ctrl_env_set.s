.set noreorder
probe:
    sb    $a1, 1596($a0)
    sw    $a2, 1600($a0)
    li    $a1, 1
    sb    $a1, 1597($a0)
    lb    $v1, 1596($a0)
    bne   $v1, $a1, .Lelse
    nop
    b     .Lend
    sb    $zero, 1599($a0)
.Lelse:
    sb    $a1, 1599($a0)
    nop
.Lend:
    jr    $ra
    nop
