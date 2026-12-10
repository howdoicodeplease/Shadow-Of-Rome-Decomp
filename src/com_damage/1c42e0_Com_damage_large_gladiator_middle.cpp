// Recovered from com_damage.cpp: Com_damage_large_gladiator_middle at 0x1c42e0, 908 bytes.

#ifndef RECOVERED_COM_DAMAGE_LARGE_GLADIATOR_MIDDLE_CPP
#define RECOVERED_COM_DAMAGE_LARGE_GLADIATOR_MIDDLE_CPP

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
    char pad2[0xb2 - 0x40];
    short mB2;
    char pad3[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad4[0x382 - 0x220];
    short m382;
    char pad5[0x460 - 0x384];
    unsigned long long m460;
    unsigned short m468;
    char pad7[0x46e - 0x46a];
    unsigned char m46e;
    unsigned char m46f;
    char pad8[0x4c9 - 0x470];
    unsigned char m4c9;
    char pad9[0x51c - 0x4ca];
    classDMG_WORK *m51c;
    char pad10[0x5e4 - 0x520];
    short m5e4;
    short m5e6;
    char pad11[0x665 - 0x5e8];
    signed char m665;
    char pad12[0x668 - 0x666];
    signed char m668;
    char pad13[0x66d - 0x669];
    signed char m66d;
    char pad14[0x670 - 0x66e];
    signed char m670;
    char pad15[0x72e - 0x671];
    signed char m72e;
};

extern unsigned short DAT_004b0b48[] __attribute__((section(".sdata")));
extern "C" void Call_dmg_se(classCHARACTER *, unsigned int, unsigned char);
extern "C" void se_call__FUiUiPfUiScUc(
    unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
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

int Com_damage_large_gladiator_middle(classCHARACTER *pCom)
{
    int ret = 0;
    int variant = 0;
    switch (pCom->m668) {
    case 0:
        if (pCom->m1 != 0)
            variant = 3;
        pCom->mpMotion->frame_add_set(
            0x370 | (variant << 16) | (pCom->m665 << 28), 64);
        if (pCom->m46e == 4)
            pCom->mB2 = (pCom->m468
                         + DAT_004b0b48[pCom->m665] + 0xc00) & 0xfff;
        else if (pCom->m46e == 6)
            pCom->mB2 = (pCom->m468
                         + DAT_004b0b48[pCom->m665] + 0x400) & 0xfff;
        else
            pCom->mB2 = (pCom->m468 + DAT_004b0b48[pCom->m665]) & 0xfff;
        if ((pCom->m38 & 0x20) == 0 && pCom->m5e6 >= pCom->m5e4) {
            pCom->m66d = 1;
            if (pCom->m1 == 0)
                pCom->m5e6 = 0;
        }
        Call_dmg_se(pCom, 0x0500090d, 0);
        if ((pCom->m460 & 2) != 0)
            se_call__FUiUiPfUiScUc(
                0x1490b00, (unsigned int)pCom,
                (float *)((char *)pCom + 0x90), 0, 0, 0);
        pCom->m30 |= 1;
        pCom->m668++;
        break;
    case 1:
        hit_stop_init__14classCHARACTERFUiUiUi(
            pCom, pCom->m46f, 0, pCom->m665);
        pCom->m668++;
    case 2:
        if (pCom->m1 == 0) {
            if (frame_no_get__18classMOTION_SPLINEFUi(pCom->mpMotion, 0) > 25) {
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
