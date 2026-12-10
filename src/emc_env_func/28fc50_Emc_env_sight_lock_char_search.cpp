#ifndef RECOVERED_EMC_ENV_SIGHT_LOCK_CHAR_SEARCH_CPP
#define RECOVERED_EMC_ENV_SIGHT_LOCK_CHAR_SEARCH_CPP

// Recovered from emc_env_func.cpp: Emc_env_sight_lock_char_search at
// 0x28fc50, 236 bytes.  State 1 of the controller (+0x63c) runs
// classLOCKON_MAN::lock_char_search_sight on the global 0x4e7080 instance:
// the model at +0x640, the +0xe0 base plus the two-level 0x432c40 table entry
// (+0xa byte << 6) plus 0x30, sight radius +0x64c, sight angles +0x656/+0x654,
// group = model +0x452 & 0x3f, lock_group = the incoming group, parts_id =
// neck_dir_calc(model, -1) and sight_dir = -1 (passed on the stack).  States
// 0/default return 0.
//
// The table byte must be loaded into an `unsigned int idx` local before the
// neck_dir_calc call (it stays in s3 across the call), and the position must
// be a float-pointer local `pos = (float *)(mE0 + (idx << 6))` with the call
// argument written `pos + 12`; then MWCC emits retail's `andi` before the jal
// and puts `addiu a2,v1,0x30` in the delay slot.  Inlining the +0x30 leaves
// the two words swapped.

class classOBJ_MODEL;
class classLOCKON_MAN;
class classEMNPC_CORE;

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

class classEMNPC_CORE {
public:
    int neck_dir_calc(int neck_no);
};

class classEM_CONTROLLER {
public:
    char pad0[0x63c];
    signed char m63c;
    char pad1[0x640 - 0x63d];
    classOBJ_MODEL *mpObj;
    char pad2[0x64c - 0x644];
    float m64c;
    char pad3[0x654 - 0x650];
    short m654;
    short m656;
};

class classLOCKON_MAN {
public:
    classOBJ_MODEL *lock_char_search_sight(classOBJ_MODEL *pObj,
                                           float *null_pos, float sight_rad,
                                           short sight_ang, short sight_ang_x,
                                           int group, int lock_group,
                                           int parts_id, int sight_dir);
};

extern classLOCKON_MAN DAT_004e7080;
extern OBJ_SUB **DAT_00432c40[1];

classOBJ_MODEL *Emc_env_sight_lock_char_search(classEM_CONTROLLER *pCtrl,
                                               int group)
{
    classOBJ_MODEL *pObj;
    unsigned int idx;
    int parts_id;
    int grp;
    float *pos;

    switch (pCtrl->m63c) {
    case 0:
        break;
    case 1:
        pObj = pCtrl->mpObj;
        idx = DAT_00432c40[pObj->m8][pObj->m9]->m0a;
        parts_id = ((classEMNPC_CORE *)pObj)->neck_dir_calc(-1);
        grp = pObj->m452 & 0x3f;
        pos = (float *)(pObj->mE0 + (idx << 6));
        return DAT_004e7080.lock_char_search_sight(
            pObj, pos + 12, pCtrl->m64c, pCtrl->m656, pCtrl->m654, grp,
            group, parts_id, -1);
    }
    return 0;
}

#endif
