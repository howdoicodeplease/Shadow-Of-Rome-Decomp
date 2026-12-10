// em00_demo  0x1991c0  (540 bytes)  from em00.cpp
// The combined demon leaf: em01_demo's weapon-blow prelude and em03_demo's case-3
// kill-count comparison, with the 0x20000aca / 0xaca motions.  Case 2 picks
// 0x20000aca when the signed global at 0x55f856 and (m450 == 1) select it.

class classMOTION {
public:
    virtual void v0();
    virtual int v1(int);
    virtual void v4(int, int);
};

class classWEAPON {
public:
    char pad0[0x397];
    signed char m397;
    char pad1[0x4e8 - 0x398];
    unsigned long mWep_equip_flag;
};

class classEMNPC_EX {
public:
    char pad0[0x16];
    unsigned char m16;
    char pad1[0x21c - 0x17];
    classMOTION *m21c;
    char pad2[0x450 - 0x220];
    unsigned char m450;
    char pad3[0x4ca - 0x451];
    signed char m4ca;
    char pad4[0x51c - 0x4cb];
    classWEAPON *mpWep;
};

extern "C" void Human_damage_set_prepare__FP13classEMNPC_EX(void *);
extern "C" void Human_motion_set__FP13classEMNPC_EXUiUiUi(void *, unsigned int,
                                                          unsigned int, unsigned int);
extern "C" void com_wep_ex_motion_set__14classCHARACTERFii(void *, int, int);
extern "C" void weapon_blow_set__14classCHARACTERFii(void *, int, int);
extern "C" int scene_kill_char_cnt_get__14classENEMY_MANFi(void *, int);
extern unsigned char DAT_0055f854;
extern signed char DAT_0055f856;
extern char DAT_004e7ce0;

void em00_demo(classEMNPC_EX *p)
{
    switch (p->m16) {
    case 0:
        Human_damage_set_prepare__FP13classEMNPC_EX(p);
        if (p->m4ca != 0) {
            classWEAPON *pWep_rh = p->mpWep;
            if (pWep_rh != 0 && pWep_rh->m397 == 2 &&
                (pWep_rh->mWep_equip_flag & 0x800000UL) != 0) {
                weapon_blow_set__14classCHARACTERFii(p, 0, 0);
                p->m4ca = 0;
            }
        }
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
                    p->m21c->v4((0x2000 << 16) | 0xaca, 64);
                }
                else {
                    p->m21c->v4(0xaca, 64);
                }
            }
            break;
        case 3:
            if (p->m450 == 2) {
                int a = scene_kill_char_cnt_get__14classENEMY_MANFi(&DAT_004e7ce0, 2);
                int b = scene_kill_char_cnt_get__14classENEMY_MANFi(&DAT_004e7ce0, 0);
                if (b < a) {
                    p->m21c->v4((0x2000 << 16) | 0xaca, 64);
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
