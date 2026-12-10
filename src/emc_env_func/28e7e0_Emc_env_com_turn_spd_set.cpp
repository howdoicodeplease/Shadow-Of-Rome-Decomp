// Recovered from emc_env_func.cpp: Emc_env_com_turn_spd_set at 0x28e7e0, 168 bytes.
// Fable clean C

#ifndef RECOVERED_EMC_ENV_COM_TURN_SPD_SET_CPP
#define RECOVERED_EMC_ENV_COM_TURN_SPD_SET_CPP

// Emc_env_com_turn_spd_set  0x28e7e0  (168 bytes)  from emc_env_func.cpp
// Picks the controller's slow or fast turn speed for the task, and resolves
// a random direction request (2) into 0 or 1.

extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

struct EMC_TASK_PARAM {
    char pad0[0x25];
    signed char spd_type;
    short rot_spd;
    unsigned char dir;
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[1636];
    short mRot_spd_slow; // +0x664
    short mRot_spd_fast; // +0x666
    unsigned char _pad_668[0xb54 - 0x668];
    EMC_TASK_PARAM *pParam; // +0xb54
};

enum { DIR_L, DIR_R, DIR_RND };

static inline unsigned int rand_get(void)
{
    return RAND_STEP();
}

int Emc_env_com_turn_spd_set(classEM_CONTROLLER *pCtrl)
{
    EMC_TASK_PARAM *pParam = pCtrl->pParam;

    switch (pParam->spd_type) {
    case 0:
        break;
    case 1:
        pParam->rot_spd = pCtrl->mRot_spd_slow;
        break;
    case 2:
        pParam->rot_spd = pCtrl->mRot_spd_fast;
        break;
    }
    switch (pParam->dir) {
    case DIR_RND:
        pParam->dir = (rand_get() & 1) ? DIR_R : DIR_L;
        break;
    }
    return 1;
}

#endif
