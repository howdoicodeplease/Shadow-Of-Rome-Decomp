// em02_demo  0x256830  (316 bytes)  from em02.cpp
// Demon-state leaf: state 0 prepares the damage work, then dispatches on the
// low seven bits of the global byte at 0x55f854.  Case 2 picks a weapon motion
// from bit-7 of the global at 0x55f856 combined with (m450 == 1) and reports
// 0x10000aca or 0xaca; case 3 and default issue Human_motion_set(p, 10, 10, 80).
//
// The flag must be written as `(DAT <= 0)` / `(DAT > 0)`, not `!(DAT > 0)`:
// C++ `!` yields bool and MWCC inserts an extra `andi s1,v0,0xff`, while the
// complementary comparison gives retail's `slt s1,zero,v0` / `xori s1,s1,1`.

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
extern "C" void com_wep_ex_motion_set__14classCHARACTERFii(void *, int, int);
extern "C" void Human_motion_set__FP13classEMNPC_EXUiUiUi(void *, unsigned int,
                                                          unsigned int, unsigned int);
extern unsigned char DAT_0055f854;
extern signed char DAT_0055f856;

void em02_demo(classEMNPC_EX *p)
{
    switch (p->m16) {
    case 0:
        Human_damage_set_prepare__FP13classEMNPC_EX(p);
        switch (DAT_0055f854 & 0x7f) {
        case 2:
            {
                int flag;
                if (p->m450 == 1) {
                    flag = (DAT_0055f856 <= 0);
                }
                else {
                    flag = (DAT_0055f856 > 0);
                }
                com_wep_ex_motion_set__14classCHARACTERFii(p, 0, 0);
                if (flag) {
                    p->m21c->v4((0x1000 << 16) | 0xaca, 64);
                }
                else {
                    p->m21c->v4(0xaca, 64);
                }
            }
            break;
        case 3:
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
