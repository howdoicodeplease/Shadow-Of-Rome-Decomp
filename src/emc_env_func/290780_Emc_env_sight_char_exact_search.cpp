// Recovered from emc_env_func.cpp: Emc_env_sight_char_exact_search at 0x290780, 588 bytes.
// small clean C

#ifndef RECOVERED_EMC_ENV_SIGHT_CHAR_EXACT_SEARCH_CPP
#define RECOVERED_EMC_ENV_SIGHT_CHAR_EXACT_SEARCH_CPP

class classLOCKON_MAN;

struct OBJ_SUB {
    char pad0[0xa];
    unsigned char m0a;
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

class classEM_SHARING {
public:
    char pad0[0x71];
    signed char m71;
    char pad1[0x78 - 0x72];
    signed char m78;
    void sight_search_check_bit_set();
    void sight_search_entry(float *pos, classOBJ_MODEL *pObj, float dist,
                            short ang_y, short ang_x, int neck);
    void sight_search(float *pos, float dist, short ang_y, short ang_x,
                      int neck);
    classOBJ_MODEL *sight_search_end();
    int sight_search_check_num_get();
};

class classEM_CONTROLLER {
public:
    char pad0[0x63c];
    signed char m63c;
    char pad1[0x640 - 0x63d];
    classOBJ_MODEL *mpObj;
    char pad2[0x648 - 0x644];
    classEM_SHARING *mpSharing;
    float mSight_dist;
    char pad3[0x654 - 0x650];
    short mSight_ang_x;
    short mSight_ang_y;
};

class classLOCKON_MAN {
public:
    classOBJ_MODEL *target_search_sight(classOBJ_MODEL *pObj, float *pos,
                                        float dist, short ang_y, short ang_x,
                                        int group, int parts_id, int neck);
};

extern classLOCKON_MAN DAT_004e7080;
extern OBJ_SUB **DAT_00432c40[1];

classOBJ_MODEL *Emc_env_sight_char_exact_search(classEM_CONTROLLER *pCtrl,
                                                int parts_num)
{
    classEM_SHARING *pSharing;
    classEM_SHARING *pShare;
    classOBJ_MODEL *pObj;
    classOBJ_MODEL *pTarget;
    int parts_id;
    unsigned int idx;

    pSharing = pCtrl->mpSharing;
    pShare = pCtrl->mpSharing;
    switch (pCtrl->m63c) {
    case 0:
        break;
    case 1:
        pObj = pCtrl->mpObj;
        parts_id = 0;
        if (pSharing != 0)
            parts_id = pSharing->m71;
        idx = DAT_00432c40[pObj->m8][pObj->m9]->m0a;
        if (pShare != 0) {
            switch (pSharing->m78) {
            case 0:
                pTarget = DAT_004e7080.target_search_sight(
                    pObj, (float *)(pObj->mE0 + (idx << 6)) + 12,
                    pCtrl->mSight_dist, pCtrl->mSight_ang_y,
                    pCtrl->mSight_ang_x, pObj->m452 & 0x3f, parts_id,
                    ((classEMNPC_CORE *)pObj)->neck_dir_calc(-1));
                if (pTarget == 0)
                    break;
                if (parts_num < 2)
                    return pTarget;
                pSharing->sight_search_check_bit_set();
                pSharing->sight_search_entry(
                    (float *)(pObj->mE0 + (idx << 6)) + 12, pTarget,
                    pCtrl->mSight_dist, pCtrl->mSight_ang_y,
                    pCtrl->mSight_ang_x,
                    ((classEMNPC_CORE *)pObj)->neck_dir_calc(-1));
                break;
            case 1:
                pSharing->sight_search(
                    (float *)(pObj->mE0 + (idx << 6)) + 12,
                    pCtrl->mSight_dist, pCtrl->mSight_ang_y,
                    pCtrl->mSight_ang_x,
                    ((classEMNPC_CORE *)pObj)->neck_dir_calc(-1));
                break;
            case 2:
                pTarget = pSharing->sight_search_end();
                if (pSharing->sight_search_check_num_get() < parts_num)
                    pTarget = 0;
                return pTarget;
            }
        } else {
            return DAT_004e7080.target_search_sight(
                pObj, (float *)(pObj->mE0 + (idx << 6)) + 12,
                pCtrl->mSight_dist, pCtrl->mSight_ang_y, pCtrl->mSight_ang_x,
                pObj->m452 & 0x3f, parts_id,
                ((classEMNPC_CORE *)pObj)->neck_dir_calc(-1));
        }
        break;
    }
    return 0;
}

#endif
