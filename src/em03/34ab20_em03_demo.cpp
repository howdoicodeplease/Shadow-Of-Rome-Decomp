// em03_demo  0x34ab20  (348 bytes)  from em03.cpp
// Demon-state leaf: state 0 prepares the damage work, then dispatches on the low
// seven bits of the global byte at 0x55f854.  Case 2 issues the default motion.
// Case 3, only when m450 == 2, compares two enemy-manager kill counts (id 2 vs
// id 0) and picks motion 0xa24 when the second is smaller, 0xaca when the signed
// global at 0x55f856 is positive, and otherwise the default motion; the
// m450 != 2 path shares that same default call.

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
    char pad1[0x21c - 0x17];
    classMOTION *m21c;
    char pad2[0x450 - 0x220];
    unsigned char m450;
};

extern "C" void Human_damage_set_prepare__FP13classEMNPC_EX(void *);
extern "C" void Human_motion_set__FP13classEMNPC_EXUiUiUi(void *, unsigned int,
                                                          unsigned int, unsigned int);
extern "C" int scene_kill_char_cnt_get__14classENEMY_MANFi(void *, int);
extern unsigned char DAT_0055f854;
extern signed char DAT_0055f856;
extern char DAT_004e7ce0;

void em03_demo(classEMNPC_EX *p)
{
    switch (p->m16) {
    case 0:
        Human_damage_set_prepare__FP13classEMNPC_EX(p);
        switch (DAT_0055f854 & 0x7f) {
        case 2:
            Human_motion_set__FP13classEMNPC_EXUiUiUi(p, 10, 10, 80);
            break;
        case 3:
            if (p->m450 == 2) {
                int a = scene_kill_char_cnt_get__14classENEMY_MANFi(&DAT_004e7ce0, 2);
                int b = scene_kill_char_cnt_get__14classENEMY_MANFi(&DAT_004e7ce0, 0);
                if (b < a) {
                    p->m21c->v4(0xa24, 64);
                    break;
                }
                if (DAT_0055f856 > 0) {
                    p->m21c->v4(0xaca, 64);
                    break;
                }
            }
            Human_motion_set__FP13classEMNPC_EXUiUiUi(p, 10, 10, 80);
            break;
        default:
            Human_motion_set__FP13classEMNPC_EXUiUiUi(p, 10, 10, 80);
            break;
        }
        p->m16 = p->m16 + 1;
        break;
    }
}
