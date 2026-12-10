// emf5_die  0x39f660  (288 bytes)  from emf5.cpp
// Three-state NPC death: pin bit 34 of the 64-bit condition word, state 0 sets
// the global 0x4ea168 bit 0x4000000, clears the 0x4cd flag, runs motion 0xa76
// and reports damage SE 0x700090d; state 1 waits on virtual slot 1, resets the
// spline frame, queues the kill and blood; state 2 starts the dead animation.
// The kill_set target must be an extern symbol so the address materialises as
// `lui a0; addiu a0,0x7ce0` (a literal gives `lui v0; ori a0`), and the top OR
// needs `4UL << 32` (a plain `4 << 32` is zero in 32-bit int).

class classMOTION {
public:
    virtual void v0();
    virtual int v1(int);
    virtual void v4(int, int);
};

class classEMNPC_EX {
public:
    char pad0[0x16];
    unsigned char m16;
    char pad1[0x30 - 0x17];
    unsigned long mCondition2;
    char pad2[0x21c - 0x38];
    classMOTION *m21c;
    char pad3[0x4cd - 0x220];
    signed char m4cd;
};

extern "C" void Call_dmg_se__FP14classCHARACTERUiUc(void *, unsigned int, unsigned char);
extern "C" void frame_add_set__18classMOTION_SPLINEFiUi(void *, int, unsigned int);
extern "C" void kill_set__14classENEMY_MANFP15classEMNPC_CORE(void *, void *);
extern "C" void Set_SOR_Dead_blood__FP14classCHARACTERUc(void *, unsigned char);
extern "C" void dead_start__15classEMNPC_COREFv(void *);
extern char DAT_004e7ce0;

void emf5_die(classEMNPC_EX *p)
{
    p->mCondition2 |= 4UL << 32;
    switch (p->m16) {
    case 0:
        *(unsigned int *)0x4ea168 |= 0x4000000;
        *(signed char *)((char *)p + 0x4cd) = -1;
        p->m21c->v4(0xa76, 64);
        Call_dmg_se__FP14classCHARACTERUiUc(p, (0x700 << 16) | 0x90d, 0);
        p->m16 = p->m16 + 1;
        break;
    case 1:
        if (p->m21c->v1(0) != 0) {
            frame_add_set__18classMOTION_SPLINEFiUi(p->m21c, 0, 0);
            kill_set__14classENEMY_MANFP15classEMNPC_CORE(&DAT_004e7ce0, p);
            Set_SOR_Dead_blood__FP14classCHARACTERUc(p, 0);
            p->m16 = p->m16 + 1;
        }
        break;
    case 2:
        dead_start__15classEMNPC_COREFv(p);
        break;
    }
}
