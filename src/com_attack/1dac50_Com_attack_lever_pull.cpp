// Recovered from com_attack.cpp: Com_attack_lever_pull at 0x1dac50, 648 bytes.

#ifndef RECOVERED_COM_ATTACK_LEVER_PULL_CPP
#define RECOVERED_COM_ATTACK_LEVER_PULL_CPP

class classWEAPON;
class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_set(int frame, int blend);
    unsigned char _pad_4[48];
    unsigned int m34; // +0x34
    unsigned char _pad_38[408];
    unsigned char *m1d0; // +0x1d0
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[144];
    float mPos[4] __attribute__((aligned(16))); // +0x90
};

class classCHARACTER {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x01
    unsigned char _pad_2[30];
    unsigned long mCondition; // +0x20
    unsigned char _pad_28[104];
    float mPos[4] __attribute__((aligned(16))); // +0x90
    unsigned char _pad_a0[18];
    short mb2; // +0xb2
    unsigned char _pad_b4[360];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x448 - 0x220];
    unsigned long m448; // +0x448
    unsigned char _pad_450[0x484 - 0x450];
    classOBJ_MODEL *m484; // +0x484
    unsigned char _pad_488[6];
    unsigned char m48e; // +0x48e
    unsigned char _pad_48f[0x51c - 0x48f];
    classWEAPON *mpWeapon; // +0x51c
    classWEAPON *m520; // +0x520
    unsigned char _pad_524[0x622 - 0x524];
    short mCom_attack_timer; // +0x622
    signed char mCom_attack_rno0; // +0x624
    signed char mCom_attack_rno1; // +0x625
    unsigned char _pad_626[0x630 - 0x626];
    unsigned int m630; // +0x630
};

extern float DAT_004381d0[][4];

extern "C" short Dir_get(float, float, float, float);
extern "C" void hold_pos_move_core(classCHARACTER *, classOBJ_MODEL *, float *, int, int, int, int, unsigned char);
extern "C" unsigned char motion_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" int throw_param_set(classWEAPON *, int, classOBJ_MODEL *);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);

int Com_attack_lever_pull(classCHARACTER *pCom)
{
    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->mCondition |= 0x80000000UL;
        pCom->m48e = 1;
        if (pCom->m484 != 0) {
            pCom->mCom_attack_timer = Dir_get(pCom->mPos[0], pCom->mPos[2], pCom->m484->mPos[0], pCom->m484->mPos[2]);
            pCom->mb2 = pCom->mCom_attack_timer;
            hold_pos_move_core(pCom, pCom->m484, DAT_004381d0[pCom->m448 & 7], pCom->mCom_attack_timer + 0x800, 1, 1, 255, 1);
        }
        if (pCom->mGroup == 2 && motion_no_get(pCom->mpMotion_spline, 0) == 186 && pCom->mpMotion_spline->m1d0[0x2e8] > 0) {
            pCom->mCom_attack_rno0 = 2;
            break;
        }
        com_wep_ex_motion_set(pCom, 0, 0);
        pCom->mpMotion_spline->frame_set(2746, 64);
        pCom->mCom_attack_rno0++;
        pCom->mCom_attack_rno1 = 0;
        if (pCom->mpWeapon != 0)
            throw_param_set(pCom->mpWeapon, 3, 0);
        if (pCom->m520 != 0)
            throw_param_set(pCom->m520, 4, 0);
    case 1:
        if (pCom->mpMotion_spline->v1(0) != 0) {
            frame_add_set(pCom->mpMotion_spline, 0, 0);
            pCom->mCom_attack_rno0 = 2;
        }
        break;
    case 2:
        com_wep_ex_motion_set(pCom, 0, 0);
        if (motion_no_get(pCom->mpMotion_spline, 0) != 186 || pCom->mpMotion_spline->m1d0[0x2e8] != 1) {
            pCom->mpMotion_spline->frame_set(0x10000aba, 64);
        }
        pCom->mCom_attack_rno0++;
    case 3:
        if (pCom->mGroup == 0 && (pCom->m630 & 0x200000)) {
            pCom->m48e = 0;
            return 1;
        }
        break;
    }
    pCom->mCondition |= 0x20008000000000UL;
    return 0;
}

#endif
