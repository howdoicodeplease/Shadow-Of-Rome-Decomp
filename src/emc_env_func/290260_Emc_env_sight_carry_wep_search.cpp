#ifndef RECOVERED_EMC_ENV_SIGHT_CARRY_WEP_SEARCH_CPP
#define RECOVERED_EMC_ENV_SIGHT_CARRY_WEP_SEARCH_CPP

// Recovered from emc_env_func.cpp: Emc_env_sight_carry_wep_search at
// 0x290260, 236 bytes.  State 1 calls em_useful_weapon_search(model, rad, 20);
// a null result returns 0.  Otherwise it runs em_sight_check(model, pos,
// model+0xb2 dir, sub+0x90, rad, angles +0x656/+0x654, type 0, near_chkoff 0)
// and returns 0 when that returns 0, else the sub pointer.  The two failures
// are break guards with a single final return 0.  State 0/default return 0.

class classOBJ_MODEL;

struct OBJ_SUB {
    char pad0[0xa];
    unsigned char m0a;
};

class classEMNPC_CORE {
public:
    char pad0[0x8];
    unsigned char m8;
    unsigned char m9;
    char pad1[0xb2 - 0xa];
    short mB2;
    char pad2[0xe0 - 0xb4];
    unsigned int mE0;

    classOBJ_MODEL *em_useful_weapon_search(float dist, int term_flag);
    int em_sight_check(float *my_pos, int my_dir, float *tg_pos,
                       float sight_dist, int sight_ang, int sight_ang_x,
                       int type, unsigned char near_chkoff);
};

class classEM_CONTROLLER {
public:
    char pad0[0x63c];
    signed char m63c;
    char pad1[0x640 - 0x63d];
    classEMNPC_CORE *mpObj;
    char pad2[0x64c - 0x644];
    float m64c;
    char pad3[0x654 - 0x650];
    short m654;
    short m656;
};

extern OBJ_SUB **DAT_00432c40[1];

classOBJ_MODEL *Emc_env_sight_carry_wep_search(classEM_CONTROLLER *pCtrl)
{
    classEMNPC_CORE *pObj;
    classOBJ_MODEL *pSub;
    unsigned int idx;

    switch (pCtrl->m63c) {
    case 0:
        break;
    case 1:
        pObj = pCtrl->mpObj;
        idx = DAT_00432c40[pObj->m8][pObj->m9]->m0a;
        pSub = pObj->em_useful_weapon_search(pCtrl->m64c, 20);
        if (pSub == 0)
            break;
        if (pObj->em_sight_check(
                (float *)(pObj->mE0 + (idx << 6) + 0x30), pObj->mB2,
                (float *)((char *)pSub + 0x90), pCtrl->m64c, pCtrl->m656,
                pCtrl->m654, 0, 0) == 0)
            break;
        return pSub;
    }
    return 0;
}

#endif
