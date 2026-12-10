#ifndef RECOVERED_EMC_ENV_INDICATOR_CHAR_SEARCH_CPP
#define RECOVERED_EMC_ENV_INDICATOR_CHAR_SEARCH_CPP

// Recovered from emc_env_func.cpp: Emc_env_indicator_char_search at
// 0x2909d0, 260 bytes.  State 1 of the controller (+0x63c) runs
// classLOCKON_MAN::target_search_indicator on the 0x4e7080 instance with the
// model at +0x640, the +0xe0 + 0x432c40-table(+0xa << 6) + 0x30 position,
// id/type, group from the +0x452 byte or 1 << grp, parts_id from the +0x648
// object's +0x71 byte, search_opt/search_arg and the flag
// (controller +0xba8 | +0xba9) on the stack.  State 0/default return 0.
//
// The group selector is a three-arm switch with the special values -1 and
// 128.  Listing `case -1` before `case 128` is required: 3.0b38 then emits
// retail's `li v1,128` early, the `beq .../-1` pair and the m452 arm before
// the 15 arm; the opposite order swaps the constants/arms (four words).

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
    classOBJ_MODEL *target_search_indicator(classOBJ_MODEL *pObj, float *pos,
                                             int id, int type, int group,
                                             int parts_id, int search_opt,
                                             unsigned long search_arg,
                                             int pl_ex_flag);
};

extern classLOCKON_MAN DAT_004e7080;
extern OBJ_SUB **DAT_00432c40[1];

classOBJ_MODEL *Emc_env_indicator_char_search(classEM_CONTROLLER *pCtrl,
                                              int id, int type, int grp,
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
        return DAT_004e7080.target_search_indicator(
            pObj, (float *)(pObj->mE0 + (idx << 6) + 0x30), id, type,
            group & 0x3f, parts_id, search_opt, search_arg,
            pCtrl->mba8 | pCtrl->mba9);
    }
    return 0;
}

#endif
