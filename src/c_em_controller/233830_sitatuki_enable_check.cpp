// Recovered from c_em_controller.cpp: sitatuki_enable_check at 0x233830, 516 bytes.
// Fable clean C

#ifndef RECOVERED_SITATUKI_ENABLE_CHECK_CPP
#define RECOVERED_SITATUKI_ENABLE_CHECK_CPP

// Draft for classEM_CONTROLLER::sitatuki_enable_check at 0x233830, 516 bytes.

class classMOTION_SPLINE;

class classWORK_CORE {
public:
    unsigned char m0;
    unsigned char mDown;            // +0x1
    unsigned char _pad_2[0x2e];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0x1e4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x228];
    unsigned long mSitatuki;        // +0x448
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x63c];
    signed char mEnable;            // +0x63c
    unsigned char _pad_63d[3];
    classWORK_CORE *mpEm;           // +0x640
    unsigned char _pad_644[0x58];
    classWORK_CORE *mpTarget1;      // +0x69c
    unsigned char _pad_6a0[0xc];
    classWORK_CORE *mpTarget4;      // +0x6ac
    classWORK_CORE *mpTarget8;      // +0x6b0

    int sitatuki_enable_check(int target);
};

extern unsigned long DAT_00434570[];
extern unsigned int DAT_004e7ce4;
extern unsigned short DAT_004e7ce8;

extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" float Emc_env_target_dist_calc(classEM_CONTROLLER *, classWORK_CORE *, int);
extern "C" int Emc_env_target_wep_id_get(classWORK_CORE *, int);

int classEM_CONTROLLER::sitatuki_enable_check(int target)
{
    classWORK_CORE *pEm;
    classWORK_CORE *pChr = 0;
    int wep_id;
    float enable_dist;

    wep_id = Emc_env_target_wep_id_get(mpEm, 0);
    if (!mEnable) {
        return 0;
    }
    pEm = mpEm;
    switch (target) {
    case 1:
        pChr = mpTarget1;
        break;
    case 4:
        pChr = mpTarget4;
        break;
    case 8:
        pChr = mpTarget8;
        break;
    }
    if (pChr) {
        enable_dist = 300.0f;
        switch (pEm->mSitatuki & 7) {
        case 0:
            enable_dist = 100.0f;
            break;
        case 1:
            enable_dist = 300.0f;
            break;
        case 2:
            switch (wep_id) {
            case 3:
            case 4:
            case 176:
            case 42:
                wep_id = -1;
                break;
            }
            break;
        case 3:
            enable_dist = 100.0f;
            break;
        }
        if ((wep_id == -1 || (DAT_00434570[wep_id] & 0x4000000))
            && (pChr->mDown || !((DAT_004e7ce4 | DAT_004e7ce8) & 2))
            && (pChr->mCondition2 & 8) && !(pChr->mCondition2 & 0x400000000)
            && (seq_get(pChr->mpMotion, 0) & 0x80000)
            && Emc_env_target_dist_calc(this, pChr, 0) < enable_dist) {
            return 1;
        }
    }
    return 0;
}

#endif
