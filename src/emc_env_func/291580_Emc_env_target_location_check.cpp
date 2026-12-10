// Recovered from emc_env_func.cpp: Emc_env_target_location_check at 0x291580, 220 bytes.
// big10 clean C

// Recovered from emc_env_func.cpp: Emc_env_target_location_check at 0x291580.
// For a character target, returns bit 0 when the character is farther than
// n_dist from the target and bit 1 when the target lies within 1024 of the
// character's facing direction. Returns 0 without a target.

#ifndef RECOVERED_EMC_ENV_TARGET_LOCATION_CHECK_CPP
#define RECOVERED_EMC_ENV_TARGET_LOCATION_CHECK_CPP

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                  // +0x90
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir;                     // +0xb2
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x63c];
    signed char mTarget_type;       // +0x63c
    unsigned char _pad_63d[3];
    classEMNPC_CORE *mpTarget;      // +0x640
};

float Vu0_distance(float *, float *);
short Dir_get(float, float, float, float);
short Dir_ck(short, short, short);

int Emc_env_target_location_check(classEM_CONTROLLER *pCtrl, classCHARACTER *pChr, float n_dist)
{
    classEMNPC_CORE *pEm;
    int loc;
    int dir;

    switch (pCtrl->mTarget_type) {
    case 0:
        break;
    case 1:
        pEm = pCtrl->mpTarget;
        loc = 0;
        if (pEm == 0) {
            return 0;
        }
        if (Vu0_distance(pEm->mPos, pChr->mPos) > n_dist) {
            loc |= 1;
        }
        dir = Dir_get(pChr->mPos[0], pChr->mPos[2], pEm->mPos[0], pEm->mPos[2]);
        if (Dir_ck(pChr->mDir, dir, 1024)) {
            loc |= 2;
        }
        return loc;
    }
    return 0;
}

#endif
