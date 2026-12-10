// Recovered from emc_env_func.cpp: Emc_env_sight_act_char_search at 0x2905e0, 416 bytes.
// small clean C

#ifndef RECOVERED_EMC_ENV_SIGHT_ACT_CHAR_SEARCH_CPP
#define RECOVERED_EMC_ENV_SIGHT_ACT_CHAR_SEARCH_CPP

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
    char pad1[0x86 - 0xa];
    unsigned char m86;
    char pad2[0xe0 - 0x87];
    unsigned int mE0;
    char pad3[0x452 - 0xe4];
    unsigned char m452;
};

class classEMNPC_CORE : public classOBJ_MODEL {
public:
    int neck_dir_calc(int no);
};

class classEM_CONTROLLER {
public:
    char pad0[0x63c];
    signed char mCtrl_env_type;
    char pad1[0x640 - 0x63d];
    classOBJ_MODEL *mpCtrl_env_class;
    char pad2[0x64c - 0x644];
    float mSight_dist;
    char pad3[0x654 - 0x650];
    short mSight_ang_x;
    short mSight_ang_y;
};

class classLOCKON_MAN {
public:
    classOBJ_MODEL *target_act_search_sight(classOBJ_MODEL *pObj, float *pos,
                                            float dist, short ang_y,
                                            short ang_x, int group, int act,
                                            int parts_id, int opt);
};

extern classLOCKON_MAN DAT_004e7080;
extern OBJ_SUB **DAT_00432c40[1];

classOBJ_MODEL *Emc_env_sight_act_char_search(classEM_CONTROLLER *pCtrl,
                                              int tg, int act)
{
    classOBJ_MODEL *pUnit;
    int tc;
    int jnt_no;

    pUnit = pCtrl->mpCtrl_env_class;
    tc = 0;
    switch (tg) {
    case 0:
        tc = 15;
        break;
    case 1:
        tc = 1;
        break;
    case 2:
        switch (pCtrl->mCtrl_env_type) {
        case 0:
            tc = pUnit->m86;
            break;
        case 1:
            tc = pUnit->m452;
            break;
        }
        break;
    case 3:
        switch (pCtrl->mCtrl_env_type) {
        case 0:
            tc = pUnit->m86 & ~1;
            break;
        case 1:
            tc = pUnit->m452 & ~1;
            break;
        }
        break;
    }
    switch (pCtrl->mCtrl_env_type) {
    case 0:
        break;
    case 1:
        jnt_no = DAT_00432c40[pUnit->m8][pUnit->m9]->m0a;
        return DAT_004e7080.target_act_search_sight(
            pUnit, (float *)(pUnit->mE0 + (jnt_no << 6) + 0x30),
            pCtrl->mSight_dist, pCtrl->mSight_ang_y, pCtrl->mSight_ang_x, tc,
            act, ((classEMNPC_CORE *)pUnit)->neck_dir_calc(-1), -1);
    }
    return 0;
}

#endif
