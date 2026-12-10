// Recovered from em01.cpp: Em01_emc_preset_func at 0x1ab6a0, 716 bytes.
// group2 clean C: Emc_env_battle_code_calc template; one-case switch for the beq-to-then layout

// Em01_emc_preset_func at 0x1ab6a0, 716 bytes.

#ifndef RECOVERED_EM01_EMC_PRESET_FUNC_CPP
#define RECOVERED_EM01_EMC_PRESET_FUNC_CPP

class classMOTION_SPLINE;
class classWORK_CORE;

class classCHARACTER {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char _pad_3[0x2d];
    unsigned long m30;
    unsigned char _pad_38[0x58];
    float mPos[4]; // +0x90
    unsigned char _pad_a0[0x17c];
    classMOTION_SPLINE *mpMotion; // +0x21c
    unsigned char _pad_220[0x2c3];
    unsigned char m4e3;
    unsigned char _pad_4e4[4];
    unsigned long m4e8;
    unsigned char _pad_4f0[0x2c];
    classCHARACTER *m51c;
    classCHARACTER *m520;
};

class classEM_CONTROLLER;

class classEM_CTRLCODE {
public:
    unsigned char _pad_0[0x5d4];
    int mEmc_result_reg; // +0x5d4
    unsigned char _pad_5d8[0x68];
    classCHARACTER *mpEm; // +0x640
    unsigned char _pad_644[0x58];
    classCHARACTER *mpTarget; // +0x69c
};

extern int DAT_004e7ce4;
extern unsigned short DAT_004e7ce8;
extern unsigned int DAT_004ec270;

#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

extern "C" float Emc_env_target_wep_distance_get(classCHARACTER *, int);
extern "C" float Emc_env_my_wep_distance_get(classEM_CONTROLLER *, int);
extern "C" int target_location_check(classEM_CONTROLLER *, classCHARACTER *, float);
extern "C" int Pos_screen_in_check(float *);
extern "C" int target_condition_check(classEM_CONTROLLER *, classCHARACTER *);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" float Vu0_distance(float *, float *);

int Em01_emc_preset_func(classEM_CTRLCODE *pEmc, int id, int, int, int, int)
{
    classEM_CONTROLLER *pCtrl;
    classCHARACTER *pEm;
    int loc;
    int cond;
    int code;
    int flag;
    classCHARACTER *pChr;
    float my_dist;
    float tg_dist;

    pCtrl = (classEM_CONTROLLER *)pEmc;
    pEm = pEmc->mpEm;
    switch (id) {
    case 0:
        pChr = pEmc->mpTarget;
        code = 0;
        if (pChr) {
            my_dist = Emc_env_target_wep_distance_get(pEm, 0);
            tg_dist = Emc_env_target_wep_distance_get(pChr, 0);
            if (my_dist == tg_dist)
                code = 0x1000;
            if (my_dist < tg_dist)
                code = 0x2000;
            loc = target_location_check(pCtrl, pChr, Emc_env_my_wep_distance_get(pCtrl, 0));
            if (loc & 1)
                code |= 0x100;
            if (Pos_screen_in_check(pEm->mPos) == 0)
                code |= 0x10;
            cond = target_condition_check(pCtrl, pChr);
            if (cond == 7 || cond == 8)
                cond = 0;
            code |= cond & 0xf;
        }
        pEmc->mEmc_result_reg = code;
        return 1;
    case 128:
        pChr = pEmc->mpTarget;
        if (pChr && pChr->m1 == 0)
            DAT_004e7ce4 |= 1;
        if (pEm->m51c) {
            switch (pEm->m4e3) {
            case 2:
                flag = code = 1;
                break;
            default:
                code = 0;
                flag = 1;
                break;
            }
            if (pChr && (pEm->m51c->m4e8 & 0x4000000)
                && (pChr->m1 != 0 || !((DAT_004e7ce4 | DAT_004e7ce8) & 2))
                && (pChr->m30 & 8)
                && (seq_get(pChr->mpMotion, 0) & 0x80000)
                && Vu0_distance(pEm->mPos, pChr->mPos) < 300.0f) {
                code = 5;
                flag = 1;
            }
        } else if (RAND_STEP() & 1) {
            code = 2;
            flag = 1;
        } else if (pEm->m520 && pEm->m520->m2 != 12) {
            code = 4;
            flag = 1;
        } else {
            code = 3;
            flag = 1;
        }
        if (flag)
            pEmc->mEmc_result_reg = code;
        return flag;
    }
    return 0;
}

#endif
