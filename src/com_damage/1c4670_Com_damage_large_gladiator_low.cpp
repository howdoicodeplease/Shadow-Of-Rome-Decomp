// Recovered from com_damage.cpp: Com_damage_large_gladiator_low at 0x1c4670, 868 bytes.

#ifndef RECOVERED_COM_DAMAGE_LARGE_GLADIATOR_LOW_CPP
#define RECOVERED_COM_DAMAGE_LARGE_GLADIATOR_LOW_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classDMG_WORK {
public:
    char pad0[0x4e8];
    unsigned long long m4e8;
};
class classCHARACTER {
public:
    char pad0[1];
    unsigned char m1;
    char pad1[0x30 - 2];
    unsigned long long m30;
    unsigned long long m38;
    char pad2[0x21c - 0x40];
    classMOTION_SPLINE *mpMotion;
    char pad3[0x248 - 0x220];
    float m248;
    char pad4[0x382 - 0x24c];
    short m382;
    char pad5[0x46f - 0x384];
    unsigned char m46f;
    char pad6[0x4c9 - 0x470];
    unsigned char m4c9;
    char pad7[0x51c - 0x4ca];
    classDMG_WORK *m51c;
    char pad8[0x5e4 - 0x520];
    short m5e4;
    short m5e6;
    char pad9[0x665 - 0x5e8];
    signed char m665;
    char pad10[0x668 - 0x666];
    signed char m668;
    char pad11[0x66d - 0x669];
    signed char m66d;
    char pad12[0x670 - 0x66e];
    signed char m670;
    char pad13[0x72e - 0x671];
    signed char m72e;
};

extern "C" void Call_dmg_se(classCHARACTER *, unsigned int, unsigned char);
extern "C" unsigned int frame_no_get__18classMOTION_SPLINEFUi(
    classMOTION_SPLINE *, unsigned int);
extern "C" unsigned int Pl_guard_ck__FP11classPLAYER(void *);
extern "C" int guard_flag_get__14classCHARACTERFv(classCHARACTER *);
extern "C" int stand_damage_cancel_check__15classEMNPC_COREFv(classCHARACTER *);
extern "C" int arm_enable_check__15classEMNPC_COREFi(classCHARACTER *, int);
extern "C" int com_damage_stun_time_get__14classCHARACTERFi(
    classCHARACTER *, int);
extern "C" void com_damage_init__14classCHARACTERFiiiiSc(
    classCHARACTER *, int, int, int, int, signed char);
extern "C" void hit_stop_init__14classCHARACTERFUiUiUi(
    classCHARACTER *, unsigned int, unsigned int, unsigned int);
extern "C" void Pos_set__FP14classOBJ_MODELfff(
    classCHARACTER *, float, float, float);

int Com_damage_large_gladiator_low(classCHARACTER *pCom)
{
    int ret = 0;
    int variant = 0;
    switch (pCom->m668) {
    case 0:
        if (pCom->m1 != 0)
            variant = 3;
        if (pCom->m665 == 0) {
            pCom->mpMotion->frame_add_set(0x392 | (variant << 16), 64);
            pCom->m248 = -10.0f;
        }
        else {
            pCom->mpMotion->frame_add_set(0x393 | (variant << 16), 64);
            pCom->m248 = 10.0f;
        }
        if ((pCom->m38 & 0x20) == 0 && pCom->m5e6 >= pCom->m5e4) {
            pCom->m66d = 1;
            if (pCom->m1 == 0)
                pCom->m5e6 = 0;
        }
        Call_dmg_se(pCom, 0x0500090d, 0);
        pCom->m30 |= 1;
        pCom->m668++;
        break;
    case 1:
        hit_stop_init__14classCHARACTERFUiUiUi(pCom, pCom->m46f, 0, 0);
        pCom->m668++;
    case 2:
        if (pCom->m665 == 0) {
            pCom->m248 += 1.0f;
            if (pCom->m248 > 0.0f)
                pCom->m248 = 0.0f;
        }
        else {
            pCom->m248 -= 1.0f;
            if (pCom->m248 < 0.0f)
                pCom->m248 = 0.0f;
        }
        Pos_set__FP14classOBJ_MODELfff(pCom, 0.0f, 0.0f, pCom->m248);
        if (pCom->m1 == 0) {
            if (frame_no_get__18classMOTION_SPLINEFUi(pCom->mpMotion, 0) > 20) {
                if (Pl_guard_ck__FP11classPLAYER(pCom) != 0)
                    pCom->m4c9 = guard_flag_get__14classCHARACTERFv(pCom);
            }
        }
        else {
            switch (stand_damage_cancel_check__15classEMNPC_COREFv(pCom)) {
            case 1:
                ret = 1;
                break;
            case 2:
                if (arm_enable_check__15classEMNPC_COREFi(pCom, 0) != 0
                    || arm_enable_check__15classEMNPC_COREFi(pCom, 1) != 0) {
                    if (pCom->m51c == 0
                        || (pCom->m51c->m4e8 & 0x2000000000000ULL) == 0
                        || (arm_enable_check__15classEMNPC_COREFi(pCom, 0) != 0
                            && arm_enable_check__15classEMNPC_COREFi(pCom, 1) != 0)) {
                        pCom->m72e = 1;
                        pCom->m4c9 = guard_flag_get__14classCHARACTERFv(pCom);
                        if (pCom->m51c != 0
                            && (pCom->m51c->m4e8 & 3) == 3)
                            pCom->m4c9 = 49;
                    }
                }
                break;
            }
        }
        if (pCom->mpMotion->v1(0) != 0) {
            if (pCom->m66d != 0 && pCom->m382 >= 0)
                com_damage_init__14classCHARACTERFiiiiSc(
                    pCom, 11, 1,
                    com_damage_stun_time_get__14classCHARACTERFi(pCom, 0), 0,
                    pCom->m670);
            else
                ret = 1;
        }
        break;
    }
    pCom->m30 |= 2;
    return ret;
}

#endif
