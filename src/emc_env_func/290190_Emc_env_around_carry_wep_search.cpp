#ifndef RECOVERED_EMC_ENV_AROUND_CARRY_WEP_SEARCH_CPP
#define RECOVERED_EMC_ENV_AROUND_CARRY_WEP_SEARCH_CPP

// Recovered from emc_env_func.cpp: Emc_env_around_carry_wep_search at
// 0x290190, 208 bytes.  State 1 of the controller (+0x63c) runs
// classEMNPC_CORE::em_useful_weapon_search on the model with the incoming
// radius and term_flag 20.  A null result returns 0.  Otherwise it calls
// Obstruct_check(model, (float *)(sub + 0x90), mE0 + 0x432c40-table(+0xa) << 6
// + 0x30, 261); a nonzero result returns 0, else the sub pointer is returned.
//
// Both failures must be plain `break`s out of the switch with a single final
// `return 0`, and the success path `return pSub`.  Writing the failures as
// `return 0` directly creates two separate zero paths and costs 16-27 words.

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
    char pad1[0xe0 - 0xa];
    unsigned int mE0;

    classOBJ_MODEL *em_useful_weapon_search(float dist, int term_flag);
};

class classEM_CONTROLLER {
public:
    char pad0[0x63c];
    signed char m63c;
    char pad1[0x640 - 0x63d];
    classEMNPC_CORE *mpObj;
};

extern OBJ_SUB **DAT_00432c40[1];
extern "C" int Obstruct_check__FP14classWORK_COREPfPfUi(
    void *, float *, float *, unsigned int);

classOBJ_MODEL *Emc_env_around_carry_wep_search(classEM_CONTROLLER *pCtrl,
                                                float rad)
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
        pSub = pObj->em_useful_weapon_search(rad, 20);
        if (pSub == 0)
            break;
        if (Obstruct_check__FP14classWORK_COREPfPfUi(
                pObj, (float *)((char *)pSub + 0x90),
                (float *)(pObj->mE0 + (idx << 6) + 0x30), 261) != 0)
            break;
        return pSub;
    }
    return 0;
}

#endif
