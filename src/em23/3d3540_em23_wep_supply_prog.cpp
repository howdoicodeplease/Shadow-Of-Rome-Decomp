// em23_wep_supply_prog  0x3d3540  (132 bytes)  from em23.cpp
// Opens the weapon-supply resource (mode 2, id 35), caches the pointer at
// handle+4 + 0x9a0 in the gp-relative slot at 0x4b1fe4, then consumes one
// supply step: both counters at +0x26/+0x27 must be set; the first is
// cleared, the second decremented, and 1 returned.
//
// The gp slot must be declared as a *pointer* in .sdata
// (`extern unsigned char *DAT_004b1fe4 __attribute__((section(".sdata")));`)
// and built with `--gp 0x4b8a70`.  Declaring it as a byte array and casting
// `*(void **)&DAT_004b1fe4` gives the same instructions but swaps the base
// and the q+0x26 pointer registers (v1/a0); the pointer type reproduces
// retail's `lw v1,-27276(gp); ... addiu a0,v1,0x26; ... sb zero,0(a0)`.

extern unsigned char *DAT_004b1fe4 __attribute__((section(".sdata")));
extern unsigned char DAT_004e69e0[];

extern "C" void *FUN_0016e080(void *, int, int, int, int);

int em23_wep_supply_prog()
{
    void *pWml = FUN_0016e080(DAT_004e69e0, 2, 35, 0, 0);
    if (pWml == 0) {
        goto ret0;
    }
    DAT_004b1fe4 = (unsigned char *)(*(int *)((char *)pWml + 4) + 0x9a0);
    unsigned char *q = DAT_004b1fe4;
    unsigned char *s = q + 0x26;
    if (q[0x26] == 0) {
        goto ret0;
    }
    if (q[0x27] == 0) {
        goto ret0;
    }
    *s = 0;
    q = DAT_004b1fe4;
    q[0x27] = q[0x27] - 1;
    return 1;
ret0:
    return 0;
}
