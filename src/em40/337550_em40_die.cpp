// em40_die  0x337550  (536 bytes)  from em40.cpp
// Four-state NPC die.  State 0 dispatches on 0x71e: 4 jumps to state 1, 3 picks
// motion 0x1fff0a7f/0x1fff0a80 by whether motion_no_get(0) low byte is 0x7f,
// and the default arm runs Dir_base_get(mpWmat, m468), com_damage_init(p, 0x41,
// r ^ 1, 0, 10, 0) and frame_add_set before entering state 1; state 1 gates the
// same motion choice on com_damage_move; state 2 clears to 3 and queues the kill
// and blood unless 0x71e is 4, falling into state 3's dead_start.
//
// Both motion choices must be `switch (byte) { case 0x7f: ... default: ... }`;
// the if/else form if-converts and loses 32 bytes.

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
    char pad1b[0x21c - 0x38];
    classMOTION *m21c;
    char pad2[0x468 - 0x220];
    unsigned short m468;
    char pad3[0x71e - 0x46a];
    unsigned char m71e;
};

extern "C" unsigned int motion_no_get__18classMOTION_SPLINEFUi(void *, unsigned int);
extern "C" int Dir_base_get__FPA4_fi(void *, int);
extern "C" void com_damage_init__14classCHARACTERFiiiiSc(void *, int, int, int,
                                                         int, signed char);
extern "C" int com_damage_move__14classCHARACTERFv(void *);
extern "C" void frame_add_set__18classMOTION_SPLINEFiUi(void *, int, unsigned int);
extern "C" void kill_set__14classENEMY_MANFP15classEMNPC_CORE(void *, void *);
extern "C" void Set_SOR_Dead_blood__FP14classCHARACTERUc(void *, unsigned char);
extern "C" void dead_start__15classEMNPC_COREFv(void *);
extern char DAT_004e7ce0;

void em40_die(classEMNPC_EX *p)
{
    p->mCondition2 |= 4UL << 32;
    switch (p->m16) {
    case 0:
        switch (p->m71e) {
        case 3:
            switch ((unsigned char)motion_no_get__18classMOTION_SPLINEFUi(p->m21c, 0)) {
            case 0x7f:
                p->m21c->v4((0x1fff << 16) | 0xa7f, 0x40000);
                break;
            default:
                p->m21c->v4((0x1fff << 16) | 0xa80, 0x40000);
                break;
            }
            p->m16 = 2;
            break;
        case 4:
            p->m16 = 1;
            break;
        default:
            {
                int r = Dir_base_get__FPA4_fi(*(void **)((char *)p + 0xe0), p->m468);
                com_damage_init__14classCHARACTERFiiiiSc(p, 0x41, r ^ 1, 0, 10, 0);
            }
            frame_add_set__18classMOTION_SPLINEFiUi(p->m21c, 0, 0);
            p->m16 = 1;
            break;
        }
        break;
    case 1:
        if (com_damage_move__14classCHARACTERFv(p) != 0) {
            switch ((unsigned char)motion_no_get__18classMOTION_SPLINEFUi(p->m21c, 0)) {
            case 0x7f:
                p->m21c->v4((0x1fff << 16) | 0xa7f, 0x40000);
                break;
            default:
                p->m21c->v4((0x1fff << 16) | 0xa80, 0x40000);
                break;
            }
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
        dead_start__15classEMNPC_COREFv(p);
        break;
    }
}
