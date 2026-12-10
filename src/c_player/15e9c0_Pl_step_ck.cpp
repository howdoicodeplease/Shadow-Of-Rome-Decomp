// Pl_step_ck  0x15e9c0  (152 bytes)  from c_player.cpp
// Pl_step_ck.  Accepts a step when either the action id at +0x15 is 28, or the
// 0xc0 bits of the 64-bit flags word at +0x448 are clear; then requires bit
// 0x10000 of the state word at +0x7ec, forbids its 0x00c00000 bits, the signed
// byte at +0x4ca and state 3 at +0x4cc, and finally returns 1 only when the
// speed at +0x6b0 exceeds 2.0.
//
// Every rejection after the first shares one `ret0` label, which is what makes
// the float test compile to `bc1t ret0` with `li v0,1` in its delay slot.  The
// mask is 0x00c00000 (`lui v0,0xc0`), not 0xc0000000.

class classPLAYER {
public:
    char pad0[0x15];
    unsigned char m15;
    char pad1[0x448 - 0x16];
    unsigned long m448;
    unsigned char pad2[0x4ca - 0x450];
    signed char m4ca;
    char pad3[0x4cc - 0x4cb];
    signed char m4cc;
    char pad4[0x6b0 - 0x4cd];
    float m6b0;
    char pad5[0x7ec - 0x6b4];
    unsigned int m7ec;
};

int Pl_step_ck(classPLAYER *p)
{
    if (p->m15 != 28) {
        if ((p->m448 & 0xc0) != 0) {
            return 0;
        }
    }
    if ((p->m7ec & 0x10000) == 0) {
        goto ret0;
    }
    if ((p->m7ec & 0x00c00000) != 0) {
        goto ret0;
    }
    if (p->m4ca != 0) {
        goto ret0;
    }
    if (p->m4cc == 3) {
        goto ret0;
    }
    if (p->m6b0 > 2.0f) {
        return 1;
    }
ret0:
    return 0;
}
