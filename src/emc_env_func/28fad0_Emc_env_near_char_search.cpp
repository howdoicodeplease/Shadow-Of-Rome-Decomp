#ifndef RECOVERED_EMC_ENV_NEAR_CHAR_SEARCH_CPP
#define RECOVERED_EMC_ENV_NEAR_CHAR_SEARCH_CPP

// Recovered from emc_env_func.cpp: Emc_env_near_char_search at 0x28fad0,
// 204 bytes.  State 1 of the controller (+0x63c) runs
// classLOCKON_MAN::target_search_around on the global 0x4e7080 instance with
// the model at +0x640, the +0xe0 base plus the two-level 0x432c40 table entry
// (+0xa byte << 6) plus 0x30, sight radius 0.0f, obs_flag 0 and the +0x648
// object's +0x71 part id.  The group argument is either the model's +0x452
// byte (grp == -1) or 1 << grp.  The function returns the search result, or 0
// for state 0/default.
//
// The position must be built as a float-pointer local `pos` ending at the
// table offset, with the call argument written `pos + 12`; then MWCC keeps
// `addu v1,v1,a0` in the group-test delay slot and emits `addiu a2,v1,0x30`
// after the group branch.  Folding the +0x30 into the position expression
// fills the branch delay with the addiu and is nine words off.

class classOBJ_MODEL;
class classLOCKON_MAN;

struct OBJ_SUB {
    char pad0[0xa];
    unsigned char m0a;
};

struct EM_DATA {
    char pad0[0x71];
    signed char m71;
};

class classOBJ_MODEL {
public:
    char pad0[0x8];
    unsigned char m8;
    unsigned char m9;
    char pad1[0xe0 - 0xa];
    unsigned int mE0;
    char pad2[0x452 - 0xe4];
    unsigned char m452;
};

class classEM_CONTROLLER {
public:
    char pad0[0x63c];
    signed char m63c;
    char pad1[0x640 - 0x63d];
    classOBJ_MODEL *mpObj;
    char pad2[0x648 - 0x644];
    EM_DATA *mpEm;
};

class classLOCKON_MAN {
public:
    classOBJ_MODEL *target_search_around(classOBJ_MODEL *pObj,
                                          float *null_pos, float sight_rad,
                                          int group, int obs_flag,
                                          int parts_id);
};

extern classLOCKON_MAN DAT_004e7080;
extern OBJ_SUB **DAT_00432c40[1];

classOBJ_MODEL *Emc_env_near_char_search(classEM_CONTROLLER *pCtrl, int grp)
{
    classOBJ_MODEL *pObj;
    EM_DATA *pEm;
    int parts_id;
    float *pos;

    switch (pCtrl->m63c) {
    case 0:
        break;
    case 1:
        pEm = pCtrl->mpEm;
        pObj = pCtrl->mpObj;
        parts_id = 0;
        if (pEm != 0)
            parts_id = pEm->m71;
        pos = (float *)(pObj->mE0 +
                        ((unsigned int)DAT_00432c40[pObj->m8][pObj->m9]->m0a
                         << 6));
        if (grp == -1)
            grp = pObj->m452;
        else
            grp = 1 << grp;
        return DAT_004e7080.target_search_around(pObj, pos + 12, 0.0f, grp,
                                                  0, parts_id);
    }
    return 0;
}

#endif
