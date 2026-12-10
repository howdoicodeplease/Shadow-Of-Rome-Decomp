// Em05_die_052  0x2f29f0  (296 bytes)  from em05.cpp
// Four-state NPC die: pin bit 34 of the condition word; state 0 either jumps to
// state 2 when 0x71e is 3 or issues Human_motion_set with the byte type 20/21
// (4 -> 21) and falls through into state 1; state 2 clears to 3, queues the kill
// and blood unless 0x71e is 4, then falls into state 3 which sets bit 0x1000 of
// the global 0x552230 and starts the dead animation.
//
// The type argument must carry an explicit `(unsigned char)` cast so MWCC emits
// retail's `andi a1,v0,0xff`, and state 0 must not `break` (it falls through).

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
    char pad3[0x71e - 0x220];
    unsigned char m71e;
};

extern "C" void Human_motion_set__FP13classEMNPC_EXUiUiUi(void *, unsigned int,
                                                          unsigned int, unsigned int);
extern "C" void frame_add_set__18classMOTION_SPLINEFiUi(void *, int, unsigned int);
extern "C" void kill_set__14classENEMY_MANFP15classEMNPC_CORE(void *, void *);
extern "C" void Set_SOR_Dead_blood__FP14classCHARACTERUc(void *, unsigned char);
extern "C" void dead_start__15classEMNPC_COREFv(void *);
extern char DAT_004e7ce0;

void Em05_die_052(classEMNPC_EX *p)
{
    p->mCondition2 |= 4UL << 32;
    switch (p->m16) {
    case 0:
        if (p->m71e == 3) {
            p->m16 = 2;
            break;
        }
        Human_motion_set__FP13classEMNPC_EXUiUiUi(
            p, (unsigned char)((p->m71e == 4) ? 21 : 20), 10, 64);
        p->m16 = 1;
    case 1:
        if (p->m21c->v1(0) != 0) {
            frame_add_set__18classMOTION_SPLINEFiUi(p->m21c, 0, 0);
            p->m16 = 2;
        }
        break;
    case 2:
        p->m16 = 3;
        if (p->m71e != 4) {
            kill_set__14classENEMY_MANFP15classEMNPC_CORE(&DAT_004e7ce0, p);
            Set_SOR_Dead_blood__FP14classCHARACTERUc(p, 0);
        }
    case 3:
        *(unsigned int *)0x552230 |= 0x1000;
        dead_start__15classEMNPC_COREFv(p);
        break;
    }
}
