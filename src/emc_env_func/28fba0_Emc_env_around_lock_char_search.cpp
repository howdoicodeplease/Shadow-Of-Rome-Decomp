#ifndef RECOVERED_EMC_ENV_AROUND_LOCK_CHAR_SEARCH_CPP
#define RECOVERED_EMC_ENV_AROUND_LOCK_CHAR_SEARCH_CPP

// Recovered from emc_env_func.cpp: Emc_env_around_lock_char_search at
// 0x28fba0, 172 bytes.  State 1 of the controller (+0x63c) calls
// lock_char_search_around with the global LOCKON_MAN at 0x4e7080, the model at
// +0x640, a null/position pointer derived from the model's +0xe0 address plus
// the two-level 0x432c40 table entry (+0xa byte <<6) and 0x30, sight radius in
// f12, group = model +0x452 & 0x3f, lock_group = the incoming group, and the
// +0x648 object's +0x71 part id (the seventh argument in t1).  States 0 and
// default fall through to the shared return 0.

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

extern classLOCKON_MAN DAT_004e7080;
extern OBJ_SUB **DAT_00432c40[1];

extern "C" classOBJ_MODEL *lock_char_search_around(
    classLOCKON_MAN *pLock, classOBJ_MODEL *pObj, float *null_pos,
    float sight_rad, int group, int lock_group, int parts_id);

classOBJ_MODEL *Emc_env_around_lock_char_search(classEM_CONTROLLER *pCtrl,
                                                int group, float rad)
{
    classOBJ_MODEL *pObj;
    EM_DATA *pEm;
    int parts_id;

    switch (pCtrl->m63c) {
    case 0:
        break;
    case 1:
        pEm = pCtrl->mpEm;
        pObj = pCtrl->mpObj;
        parts_id = 0;
        if (pEm != 0)
            parts_id = pEm->m71;
        return lock_char_search_around(
            &DAT_004e7080, pObj,
            (float *)(pObj->mE0 +
                      ((unsigned int)DAT_00432c40[pObj->m8][pObj->m9]->m0a
                       << 6) +
                      0x30),
            rad, pObj->m452 & 0x3f, group, parts_id);
    }
    return 0;
}

#endif
