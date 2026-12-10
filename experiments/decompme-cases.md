# Matching experiments for decomp.me (ps2 / mwcps2-2.4-001213)

The retail `.comment` reads `MW MIPS C Compiler (2.4.1.01)`. Locally that build
is FLEXlm-blocked (the binary runs `-help`, every compile fails with
`License check failed: Cannot find license file ... license.dat`). decomp.me
hosts the same build with the licence provided by its infrastructure.

**Target syntax:** decomp.me assembles the target with GNU `as`. Registers need
`$` (`$v1`, `$a0`, `$f12`, `$zero`) and branch targets must be labels, not
absolute addresses, or you get "branch address range overflow".

Test `mwcps2-2.4-001213` first, then `mwcps2-3.0.1b119-040914` and
`mwcps2-3.0.3-020716`. Flags: `-O3`, then `-O4`. Note that the `.comment`
number comes from the linker, not the compiler, so it does not pin the build.

## Case 1 - if/else with the padding gap (`pl_protect_timer_ctrl`, 0x233800)

Target:

```asm
    lb    $v1, 2986($a0)
    blez  $v1, .L1
    nop
    addiu $v1, $v1, -1
    b     .L2
    sb    $v1, 2986($a0)
.L1:
    sb    $zero, 2986($a0)
    nop
.L2:
    jr    $ra
    nop
```

Source:

```cpp
struct classEM_CONTROLLER {
    unsigned char pad[2986];
    signed char mTimer;
};

void probe(classEM_CONTROLLER* p0)
{
    if (p0->mTimer > 0)
        p0->mTimer = p0->mTimer - 1;
    else
        p0->mTimer = 0;
}
```

Look for: whether 2.4 emits the `nop` before `jr` and keeps the `sb`
displacement form.

## Case 2 - compound guard (`view_camera_clear`, 0x1d1840)

Target:

```asm
    beqz  $a1, .L1
    nop
    lw    $v1, 916($a0)
    bne   $v1, $a1, .L2
    nop
    nop
.L1:
    sw    $zero, 916($a0)
    nop
.L2:
    jr    $ra
    nop
```

Source:

```cpp
struct classEMNPC_CORE { };

struct classENEMY_MAN {
    unsigned char pad[916];
    classEMNPC_CORE* mpView_camera_work;
};

void probe(classENEMY_MAN* self, classEMNPC_CORE* p0)
{
    if (p0 == 0 || self->mpView_camera_work == p0)
        self->mpView_camera_work = 0;
}
```

## Case 3 - indexed pointer member (`rad_set`, 0x1583b0)

Target:

```asm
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
```

Source:

```cpp
struct ADJ_SCR_FORM_WORK {
    unsigned char pad[16];
    float rad;
};

struct classADJ_SCR {
    unsigned char pad[28];
    ADJ_SCR_FORM_WORK* mpForm_work;
};

void probe(classADJ_SCR* self, float p0, int p1)
{
    ADJ_SCR_FORM_WORK* work = self->mpForm_work;
    if (work != 0)
        work[p1].rad = p0;
}
```

## Reading the result

- **All three match** with some build `X`: that build is the retail compiler.
  Re-derive the corpus with
  `derive_stores.py ... --compiler <X>` and most of the twelve partials and
  much of the 169-range `if`/`else` tier should verify with no source changes.
- **Some match, some do not**: the compiler is right and the remaining
  differences are source-shape issues, which is worth knowing separately.
- **None match, but the diffs shrink**: 2.4 is closer than 3.0-011126, and the
  diff pane tells us which property (padding, scheduling, allocation) changed.
- **None match and diffs are as before**: the compiler is not the variable, and
  the remaining cases need a different explanation.

If you paste me a diff pane (or just say which compiler matched), I can act on it
directly: a matching build means a one-command re-derivation of all 359 sources.
