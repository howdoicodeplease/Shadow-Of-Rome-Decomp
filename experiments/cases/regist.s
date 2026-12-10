.set noreorder
probe:
    lw    $v0, 152($a0)
    ori   $v0, $v0, 8
    sw    $v0, 152($a0)
    lw    $v0, 152($a0)
    andi  $v0, $v0, 16
    beqz  $v0, .Lelse
    nop
    lw    $v0, 168($a0)
    b     .Lend
    andi  $v0, $v0, 3
.Lelse:
    lw    $v0, 168($a0)
.Lend:
    jr    $ra
    nop
