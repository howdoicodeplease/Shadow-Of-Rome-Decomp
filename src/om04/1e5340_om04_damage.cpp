// om04_damage  0x1e5340  (152 bytes)  from om04.cpp
// om04_damage.  Two-state hit reaction: state 0 seeds a 20-tick countdown, sets
// the 0x4cd byte and latches the current +0xb2 angle into the +0x784 slot;
// state 1 decrements the countdown and swings the angle by (count & 3) * 8, or
// at zero restores the latched angle and clears the four state bytes.
//
// The countdown reload in the swing expression must be a *32-bit* read of
// +0x270 (`*(unsigned int *)((char *)p + 0x270)`), not the short local:
// retail uses `lw a1,624(a0)` and `andi`, while the short form emits a
// dsll32/dsra32 sign-extension pair first.

class classOM {
public:
    char pad0[0x14];
    unsigned char m14;
    unsigned char m15;
    unsigned char m16;
    unsigned char m17;
    char pad1[0xb2 - 0x18];
    short mB2;
    char pad2[0x270 - 0xb4];
    short m270;
    char pad3[0x4cd - 0x272];
    unsigned char m4cd;
};

void om04_damage(classOM *p)
{
    unsigned char state = p->m17;
    short *q = (short *)((char *)p + 0x780);
    switch (state) {
    case 0:
        p->m17 = state + 1;
        p->m270 = 20;
        p->m4cd = 20;
        q[2] = p->mB2;
        break;
    case 1:
        {
            short c = p->m270;
            if (c > 0) {
                c--;
                p->m270 = c;
                p->mB2 = q[2]
                         - (*(unsigned int *)((char *)p + 0x270) & 3) * 8;
            }
            else {
                p->m270 = 0;
                p->mB2 = q[2];
                p->m14 = 1;
                p->m15 = 1;
                p->m16 = 0;
                p->m17 = 0;
            }
        }
        break;
    }
}
