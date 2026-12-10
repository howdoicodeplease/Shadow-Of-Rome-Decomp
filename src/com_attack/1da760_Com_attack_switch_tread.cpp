// Recovered from com_attack.cpp: Com_attack_switch_tread at 0x1da760, 584 bytes.
// group3 clean C

#ifndef RECOVERED_COM_ATTACK_SWITCH_TREAD_CPP
#define RECOVERED_COM_ATTACK_SWITCH_TREAD_CPP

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
    unsigned char _pad_0[27];
    unsigned char m1b; // +0x1b
    unsigned char _pad_1c[144 - 28];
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

extern float DAT_00438220[][4];

extern "C" short Dir_get(float, float, float, float);
extern "C" void hold_pos_move_core(classCHARACTER *, classOBJ_MODEL *, float *, int, int, int, int, unsigned char);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" unsigned int seq_off(classMOTION_SPLINE *, unsigned int, unsigned int);

int Com_attack_switch_tread(classCHARACTER *pCom)
{
    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->mCondition |= 0x80000000UL;
        if (pCom->m484 != 0) {
            pCom->mCom_attack_timer = Dir_get(pCom->mPos[0], pCom->mPos[2], pCom->m484->mPos[0], pCom->m484->mPos[2]);
            pCom->mb2 = pCom->mCom_attack_timer;
            hold_pos_move_core(pCom, pCom->m484, DAT_00438220[pCom->m448 & 7], pCom->mCom_attack_timer + 0x800, 1, 1, 255, 1);
        }
        com_wep_ex_motion_set(pCom, 0, 0);
        switch (pCom->m448 & 7) {
        case 2:
            com_wep_ex_motion_set(pCom, 4, 16);
            pCom->mpMotion_spline->frame_set(2815, 64);
            break;
        default:
            pCom->mpMotion_spline->frame_set(2622, 64);
            break;
        }
        pCom->mCom_attack_rno0++;
    case 1:
        if (seq_get(pCom->mpMotion_spline, 0) & 0x80000000) {
            pCom->mCom_attack_rno0++;
        }
        break;
    case 2:
        if (!(seq_get(pCom->mpMotion_spline, 0) & 0x80000000)) {
            pCom->m484->m1b = 1;
            if ((pCom->m448 & 7) != 2) {
                pCom->mpMotion_spline->frame_set(1343, 64);
            }
            pCom->mCom_attack_rno0++;
        }
        break;
    case 3:
        if (pCom->mpMotion_spline->v1(0) != 0) {
            return 1;
        }
        break;
    }
    seq_off(pCom->mpMotion_spline, 0x80000000, 0);
    pCom->mCondition |= 0x20000000000000UL;
    return 0;
}

#endif
