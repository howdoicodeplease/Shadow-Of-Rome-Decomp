// ctrl10_move  0x334930  (188 bytes)  from ctrl10.cpp
// ctrl10_move.  Three-state task: state 0 seeds state 1 and clears the two
// bytes at +0x16/+0x17, then falls through into state 1's ctrl10_move_main;
// state 2 walks the three pointer slots at +0x3b0, marks each live target with
// state 2, clears bit 1 of its u16 at +6 and bit 1 of its byte at +0, zeroes the
// slot, then calls ctrl_free.
//
// The slot walk needs an explicit `classCTRL **slot = (classCTRL **)((char *)p
// + 0x3b0)` incremented alongside `i` (`i < 3; i++, slot++`).  Plain
// `p->m3b0[i]` indexing swaps the base/index registers (base in a2, counter in
// a3) and is 14 words off.

class classCTRL {
public:
    unsigned char m0;
    char pad0[5];
    unsigned short m6;
    char pad1[0x15 - 8];
    unsigned char m15;
    unsigned char m16;
    unsigned char m17;
    char pad2[0x3b0 - 0x18];
    classCTRL *m3b0[3];

    void ctrl_free();
};

extern "C" void ctrl10_move_main__FP9classCTRL(classCTRL *);

void ctrl10_move(classCTRL *p)
{
    switch (p->m15) {
    case 0:
        p->m15 = 1;
        p->m16 = 0;
        p->m17 = 0;
        /* fall through */
    case 1:
        ctrl10_move_main__FP9classCTRL(p);
        break;
    case 2:
        {
            classCTRL **slot = (classCTRL **)((char *)p + 0x3b0);
            int i;
            for (i = 0; i < 3; i++, slot++) {
                classCTRL *q = *slot;
                if (q != 0) {
                    if (q != 0) {
                        q->m15 = 2;
                        *(unsigned short *)((char *)q + 6) &= ~2;
                        *(unsigned char *)q &= ~2;
                    }
                    *slot = 0;
                }
            }
            p->ctrl_free();
        }
        break;
    }
}
