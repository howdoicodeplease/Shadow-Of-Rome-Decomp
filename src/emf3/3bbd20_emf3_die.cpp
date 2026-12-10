// emf3_die  0x3bbd20  (344 bytes)  from emf3.cpp
// Five-state NPC die with a nested two-state counter in state 1.  State 0 sets
// m16 = 1 (via 3 when 0x71e is 3) and clears the state-1 counter; state 1 runs
// weapon motion 4/0x6f, motion 0x1e76 and the 0x4cd byte, then waits on the
// virtual; state 3 (and its empty state-2 predecessor) queues the kill/blood
// unless 0x71e is 4 and starts the dead animation in state 4.
//
// The empty `case 2: break;` is required: without it MWCC omits retail's
// `beq m16,2,epilogue` test and every later offset shifts.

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
    unsigned char m17;
    char pad1[0x30 - 0x18];
    unsigned long mCondition2;
    char pad2[0x21c - 0x38];
    classMOTION *m21c;
    char pad3[0x4cd - 0x220];
    signed char m4cd;
    char pad4[0x71e - 0x4ce];
    unsigned char m71e;
};

extern "C" void com_wep_ex_motion_set__14classCHARACTERFii(void *, int, int);
extern "C" void frame_add_set__18classMOTION_SPLINEFiUi(void *, int, unsigned int);
extern "C" void kill_set__14classENEMY_MANFP15classEMNPC_CORE(void *, void *);
extern "C" void Set_SOR_Dead_blood__FP14classCHARACTERUc(void *, unsigned char);
extern "C" void dead_start__15classEMNPC_COREFv(void *);
extern char DAT_004e7ce0;

void emf3_die(classEMNPC_EX *p)
{
    p->mCondition2 |= 4UL << 32;
    switch (p->m16) {
    case 0:
        if (p->m71e == 3) {
            p->m16 = 3;
        }
        p->m16 = 1;
        p->m17 = 0;
    case 1:
        switch (p->m17) {
        case 0:
            com_wep_ex_motion_set__14classCHARACTERFii(p, 4, 0x6f);
            p->m21c->v4(0x1e76, 64);
            p->m4cd = 6;
            p->m17 = p->m17 + 1;
        case 1:
            if (p->m21c->v1(0) != 0) {
                frame_add_set__18classMOTION_SPLINEFiUi(p->m21c, 0, 0);
                p->m16 = 3;
            }
            break;
        }
        break;
    case 2:
        break;
    case 3:
        p->m16 = 4;
        if (p->m71e != 4) {
            kill_set__14classENEMY_MANFP15classEMNPC_CORE(&DAT_004e7ce0, p);
            Set_SOR_Dead_blood__FP14classCHARACTERUc(p, 0);
        }
    case 4:
        dead_start__15classEMNPC_COREFv(p);
        break;
    }
}
