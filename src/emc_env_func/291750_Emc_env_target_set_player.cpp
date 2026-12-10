#ifndef RECOVERED_EMC_ENV_TARGET_SET_PLAYER_CPP
#define RECOVERED_EMC_ENV_TARGET_SET_PLAYER_CPP

// Recovered from emc_env_func.cpp: Emc_env_target_set_player at 0x291750,
// 220 bytes.  State 1 of the controller (+0x63c) runs
// classLOCKON_MAN::target_search_around on the global 0x4e7080 instance with
// the model at +0x640, a null/position pointer derived from the model's +0xe0
// address plus the two-level 0x432c40 table entry (+0xa byte << 6) and 0x30,
// the 3.4028235e38f sight radius, group/obs_flag 1 and the +0x648 object's
// +0x71 part id.  When a target is found it ORs 1 into the u16 flags at
// +0x704 and +0x708 and stores the result at +0x69c.  The function returns 0
// on every path; states 0 and default share the return.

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
    char pad3[0x69c - 0x64c];
    classOBJ_MODEL *mp69c;
    char pad4[0x704 - 0x6a0];
    unsigned short m704;
    unsigned short m706;
    unsigned short m708;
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

int Emc_env_target_set_player(classEM_CONTROLLER *pCtrl)
{
    classOBJ_MODEL *pObj;
    EM_DATA *pEm;
    int parts_id;
    classOBJ_MODEL *pResult;

    switch (pCtrl->m63c) {
    case 0:
        break;
    case 1:
        pEm = pCtrl->mpEm;
        pObj = pCtrl->mpObj;
        parts_id = 0;
        if (pEm != 0)
            parts_id = pEm->m71;
        pResult = DAT_004e7080.target_search_around(
            pObj,
            (float *)(pObj->mE0 +
                      ((unsigned int)DAT_00432c40[pObj->m8][pObj->m9]->m0a
                       << 6) +
                      0x30),
            3.4028235e38f, 1, 1, parts_id);
        if (pResult != 0) {
            pCtrl->m704 |= 1;
            pCtrl->m708 |= 1;
            pCtrl->mp69c = pResult;
        }
        break;
    }
    return 0;
}

#endif
