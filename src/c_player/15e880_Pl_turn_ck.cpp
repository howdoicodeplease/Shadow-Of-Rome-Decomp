// Pl_turn_ck  0x15e880  (160 bytes)  from c_player.cpp
// Pl_turn_ck.  Gates the turn animation and classifies the body angle: returns
// 0 when the turn flag at +0x5d8 is clear, when bit 0x10000 of the state word
// at +0x7ec is set, or when the forward speed at +0x6b0 is at most 2.0;
// otherwise returns 1 when the +0xb2 angle is within the first 768-unit
// window, 2 when it is within the second (offset by the +0x6bc angle and
// 2304), and 0 otherwise.
//
// The bit and float rejections must share one `ret0` label (the float test then
// compiles to `bc1t ret0` and the integer test to `bnez ret0`), while the
// turn-flag rejection keeps its own `b jr` with v0 already zero.  Expressing
// them as plain `return 0` statements duplicates the zero blocks.

class classPLAYER {
public:
    char pad0[0xb2];
    short mB2;
    char pad1[0x5d8 - 0xb4];
    unsigned char m5d8;
    char pad2[0x6b0 - 0x5d9];
    float m6b0;
    char pad3[0x6bc - 0x6b4];
    short m6bc;
    char pad4[0x7ec - 0x6be];
    unsigned int m7ec;
};

int Pl_turn_ck(classPLAYER *p)
{
    if (p->m5d8 == 0) {
        return 0;
    }
    if ((p->m7ec & 0x10000) != 0 || p->m6b0 <= 2.0f) {
        goto ret0;
    }
    int angle = p->mB2;
    if (((angle - 1024) & 0xfff) < 768) {
        return 1;
    }
    if (((angle - p->m6bc - 2304) & 0xfff) < 768) {
        return 2;
    }
ret0:
    return 0;
}
