// Wp25_prog  0x26e770  (184 bytes)  from c_weapon.cpp
// Wp25_prog.  Clears the +0x382 short when the mode byte at +0x397 is 0 and the
// short is 1, then classifies the ratio of the +0x380 angle to the +0x382
// angle: state 0 when (a*2)/3 < b, state 1 when a/3 < b, state 3 when b <= 1,
// otherwise state 2.
//
// The last test must be written `b > 1` (not `b >= 2` or `b < 2`): that is what
// makes MWCC emit retail's `slti at,t0,2` + `bnez at` with the 2/3 constants in
// v1/a3.  The two divisions are signed and expand to the 0x55555556
// multiply-high sequence.

class classWEAPON {
public:
    char pad0[4];
    unsigned char m4;
    char pad1[0x380 - 5];
    short m380;
    short m382;
    char pad2[0x397 - 0x384];
    signed char m397;
};

void Wp25_prog(classWEAPON *p)
{
    if (p->m397 == 0 && p->m382 == 1) {
        p->m382 = 0;
    }
    int a = p->m380;
    int b = p->m382;
    if ((a * 2) / 3 < b) {
        p->m4 = 0;
        return;
    }
    if (a / 3 < b) {
        p->m4 = 1;
        return;
    }
    if (b > 1) {
        p->m4 = 2;
        return;
    }
    p->m4 = 3;
}
