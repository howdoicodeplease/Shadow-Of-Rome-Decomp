// Em07_die  0x2e8d60  (344 bytes)  from em07.cpp
// Five-state NPC die.  Loads/stores to mTimer0 pack it into the high half of the
// 64-bit argument to classMODEL_BASE::set_parts_all_semi as
// `((unsigned long)mTimer0 << 32) | 0x64`; the timer is then decremented with
// the store in the branch delay slot and emnpc_quit runs when it was zero.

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
    char pad3[0x270 - 0x220];
    short mTimer0;
    char pad4[0x71e - 0x272];
    unsigned char m71e;
};

extern "C" void Human_motion_set__FP13classEMNPC_EXUiUiUi(void *, unsigned int,
                                                          unsigned int, unsigned int);
extern "C" void frame_add_set__18classMOTION_SPLINEFiUi(void *, int, unsigned int);
extern "C" void kill_set__14classENEMY_MANFP15classEMNPC_CORE(void *, void *);
extern "C" void set_parts_all_semi__15classMODEL_BASEFUlUi(void *, unsigned long,
                                                           unsigned int);
extern "C" void emnpc_quit__15classEMNPC_COREFv(void *);
extern char DAT_004e7ce0;

void Em07_die(classEMNPC_EX *p)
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
        }
    case 3:
        p->mTimer0 = 0x80;
        p->m16 = 4;
    case 4:
        p->mCondition2 |= 8UL << 32;
        set_parts_all_semi__15classMODEL_BASEFUlUi(
            (char *)p + 0x50, ((unsigned long)p->mTimer0 << 32) | 0x64, 32);
        {
            short t = p->mTimer0;
            p->mTimer0 = t - 1;
            if (t == 0) {
                emnpc_quit__15classEMNPC_COREFv(p);
            }
        }
        break;
    }
}
