// em22_mode_chg_ck  0x35e890  (184 bytes)  from em22.cpp
// em22_mode_chg_ck.  Advances the em22 mode byte at +0x73a from 0 to 1 when the
// +0x11 byte is set and the +0x382 angle is below 2/3 of the +0x380 angle, then
// from 1 to 2 when it is below 1/3.  Mode 2 is terminal and the function always
// returns 0.
//
// Both divisions are signed and expand to the 0x55555556 multiply-high
// sequence (the 2x case first shifts the angle left by one).  The switch cases
// are listed 0, 1, 2 so the reverse dispatcher emits retail's 2, 1, 0 chain.
// Free function taking classEMNPC_EX *.

class classEMNPC_EX {
public:
    char pad0[0x11];
    unsigned char m11;
    char pad1[0x380 - 0x12];
    short m380;
    short m382;
    char pad2[0x73a - 0x384];
    unsigned char m73a;
};

int em22_mode_chg_ck(classEMNPC_EX *p)
{
    switch (p->m73a) {
    case 0:
        if (p->m11 != 0 && p->m382 < (p->m380 * 2) / 3) {
            p->m73a = 1;
        }
        break;
    case 1:
        if (p->m382 < p->m380 / 3) {
            p->m73a = 2;
        }
        break;
    case 2:
        break;
    }
    return 0;
}
