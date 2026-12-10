// Recovered from emc_env_func.cpp: Emc_env_sight_char_search at 0x290c50, 488 bytes.
// small clean C

#ifndef RECOVERED_EMC_ENV_SIGHT_CHAR_SEARCH_CPP
#define RECOVERED_EMC_ENV_SIGHT_CHAR_SEARCH_CPP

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

class classEMNPC_CORE : public classOBJ_MODEL {
public:
    int neck_dir_calc(int no);
};

class classEM_CONTROLLER {
public:
    char pad0[0x63c];
    signed char m63c;
    char pad1[0x640 - 0x63d];
    classOBJ_MODEL *mpObj;
    char pad2[0x648 - 0x644];
    EM_DATA *mpEm;
    float mSight_dist;
    char pad3[0x654 - 0x650];
    short mSight_ang_x;
    short mSight_ang_y;
    char pad4[0xba8 - 0x658];
    signed char mba8;
    signed char mba9;
};

class classLOCKON_MAN {
public:
    classOBJ_MODEL *target_search_sight_ex(
        classOBJ_MODEL *pObj, float *pos, float dist, short ang_y,
        short ang_x, int group, int parts_id, int search_opt,
        unsigned long search_arg, int neck, int pl_ex_flag);
    classOBJ_MODEL *target_search_sight_ex_br(
        classOBJ_MODEL *pObj, float *pos, float dist, short ang_y,
        short ang_x, int group, int parts_id, int search_opt,
        unsigned long search_arg, int neck, int pl_ex_flag);
};

extern classLOCKON_MAN DAT_004e7080;
extern OBJ_SUB **DAT_00432c40[1];
extern signed char DAT_0055f855 __attribute__((section(".data")));

classOBJ_MODEL *Emc_env_sight_char_search(classEM_CONTROLLER *pCtrl, int grp,
                                          int search_opt,
                                          unsigned long search_arg)
{
    int group;
    classOBJ_MODEL *pObj;
    EM_DATA *pEm;
    int parts_id;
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
        return DAT_004e7080.target_search_sight_ex(
            pObj, (float *)(pObj->mE0 + (idx << 6) + 0x30), pCtrl->mSight_dist,
            pCtrl->mSight_ang_y, pCtrl->mSight_ang_x, group & 0x3f, parts_id,
            search_opt, search_arg, ((classEMNPC_CORE *)pObj)->neck_dir_calc(-1),
            pCtrl->mba8 | pCtrl->mba9);
br_path:
        return DAT_004e7080.target_search_sight_ex_br(
            pObj, (float *)(pObj->mE0 + (idx << 6) + 0x30), pCtrl->mSight_dist,
            pCtrl->mSight_ang_y, pCtrl->mSight_ang_x, group & 0x3f, parts_id,
            search_opt, search_arg, ((classEMNPC_CORE *)pObj)->neck_dir_calc(-1),
            pCtrl->mba8 | pCtrl->mba9);
    }
    return 0;
}

#endif
