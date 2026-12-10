#ifndef RECOVERED_EMC_ENV_AROUND_CHAR_SEARCH_CPP
#define RECOVERED_EMC_ENV_AROUND_CHAR_SEARCH_CPP

// Recovered from emc_env_func.cpp: Emc_env_around_char_search at
// 0x290ae0, 356 bytes.  State 1 builds the model position and group (128 -> 15,
// -1 -> model m452, else 1 << grp) and picks target_search_around_ex_br when the
// global byte at 0x55f855 is 1 or 4, otherwise target_search_around_ex.  Both
// calls take the model, position, rad, group&0x3f, obs 0, parts_id,
// search_opt/search_arg and the controller +0xba8|+0xba9 flag.  The mode test
// needs the boolean form `(x == 1) != 0 || (x == 4) != 0` (xori/sltiu pairs),
// and the br path must be an explicit goto so the ex arm stays inline and br
// lands after it.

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
    char pad3[0xba8 - 0x64c];
    signed char mba8;
    signed char mba9;
};

class classLOCKON_MAN {
public:
    classOBJ_MODEL *target_search_around_ex(
        classOBJ_MODEL *pObj, float *null_pos, float sight_rad, int group,
        int obs_flag, int parts_id, int search_opt,
        unsigned long search_arg, int pl_ex_flag);
    classOBJ_MODEL *target_search_around_ex_br(
        classOBJ_MODEL *pObj, float *null_pos, float sight_rad, int group,
        int obs_flag, int parts_id, int search_opt,
        unsigned long search_arg, int pl_ex_flag);
};

extern classLOCKON_MAN DAT_004e7080;
extern OBJ_SUB **DAT_00432c40[1];
extern signed char DAT_0055f855 __attribute__((section(".data")));

classOBJ_MODEL *Emc_env_around_char_search(classEM_CONTROLLER *pCtrl,
                                           float rad, int grp,
                                           int search_opt,
                                           unsigned long search_arg)
{
    classOBJ_MODEL *pObj;
    EM_DATA *pEm;
    int parts_id;
    int group;
    unsigned int idx;

    switch (pCtrl->m63c) {
    case 0:
        break;
    case 1:
        pEm = pCtrl->mpEm;
        pObj = pCtrl->mpObj;
        parts_id = 0;
        if (pEm != 0)
            parts_id = pEm->m71;
        idx = DAT_00432c40[pObj->m8][pObj->m9]->m0a;
        switch (grp) {
        case -1:
            group = pObj->m452;
            break;
        case 128:
            group = 15;
            break;
        default:
            group = 1 << grp;
            break;
        }
        if ((DAT_0055f855 == 1) != 0 || (DAT_0055f855 == 4) != 0)
            goto br_path;
        return DAT_004e7080.target_search_around_ex(
            pObj, (float *)(pObj->mE0 + (idx << 6) + 0x30), rad,
            group & 0x3f, 0, parts_id, search_opt, search_arg,
            pCtrl->mba8 | pCtrl->mba9);
br_path:
        return DAT_004e7080.target_search_around_ex_br(
            pObj, (float *)(pObj->mE0 + (idx << 6) + 0x30), rad,
            group & 0x3f, 0, parts_id, search_opt, search_arg,
            pCtrl->mba8 | pCtrl->mba9);
    }
    return 0;
}

#endif
