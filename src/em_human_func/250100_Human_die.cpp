// Human_die  0x250100  (328 bytes)  from em_human_func.cpp
// Human death leaf, the Em05_die sibling: state 0 sets m16 = 2 when 0x71e is 3
// or issues Human_motion_set with the byte type 20/21, then state 1 waits on the
// virtual; state 2 queues the kill and picks Set_SOR_Dead_blood(1) or (0) from
// bit 1 of the 64-bit word at 0x448; state 3 (and the fallthrough) pins
// `16UL << 32` in mCondition2.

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
    char pad3[0x448 - 0x220];
    unsigned long m448;
    char pad4[0x71e - 0x450];
    unsigned char m71e;
};

extern "C" void Human_motion_set__FP13classEMNPC_EXUiUiUi(void *, unsigned int,
                                                          unsigned int, unsigned int);
extern "C" void frame_add_set__18classMOTION_SPLINEFiUi(void *, int, unsigned int);
extern "C" void kill_set__14classENEMY_MANFP15classEMNPC_CORE(void *, void *);
extern "C" void Set_SOR_Dead_blood__FP14classCHARACTERUc(void *, unsigned char);
extern char DAT_004e7ce0;

void Human_die(classEMNPC_EX *p)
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
            if ((p->m448 & 2) != 0) {
                Set_SOR_Dead_blood__FP14classCHARACTERUc(p, 1);
            }
            else {
                Set_SOR_Dead_blood__FP14classCHARACTERUc(p, 0);
            }
        }
    case 3:
        p->mCondition2 |= 16UL << 32;
        break;
    }
}
