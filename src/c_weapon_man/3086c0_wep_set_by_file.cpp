// Recovered from c_weapon_man.cpp: wep_set_by_file at 0x3086c0, 596 bytes.

#ifndef RECOVERED_WEP_SET_BY_FILE_CPP
#define RECOVERED_WEP_SET_BY_FILE_CPP

// Recovered from c_weapon_man.cpp: classWEAPON_MAN::wep_set_by_file at 0x3086c0, 596 bytes.
// Places the weapons listed in a position file. The file's weapon placement
// list is looked up for the current variant (falling back to variant 0); each
// placement whose weapon id is in the file's weapon table, is enabled, and
// whose pickup flag is not yet set gets a weapon object at the given point
// and facing. With low-violence settings, weapon types marked as restricted
// are skipped. Each placed weapon takes the table's state byte and sets its
// pickup flag. Always returns 0.

#include "include/vu0.h"

class classOBJ_MODEL;

struct POS_INFO_MAN_WORK;

struct SET_POS_INFO {
    unsigned char mFlag_no;         // +0x0
    signed char mId;                // +0x1
    unsigned char _pad_2[5];
    signed char mDisable;           // +0x7
    unsigned char _pad_8[2];
    short mDir;                     // +0xa
    unsigned char _pad_c[4];
    sceVu0FVECTOR mPos;             // +0x10
};

struct WEP_SET_INFO {
    unsigned char mId;              // +0x0
    unsigned char mWep_type;        // +0x1
    unsigned char mState;           // +0x2
    unsigned char mAttr;            // +0x3
    unsigned char _pad_4[0x1c];
};

struct WEP_SET_HEAD {
    int mNum;                       // +0x0
    unsigned char _pad_4[0xc];
    WEP_SET_INFO mInfo[1];          // +0x10
};

struct POS_INFO_MAN_WORK {
    signed char mKind;
    signed char mType;
    signed char mNo;
    signed char _pad;
    POS_INFO_MAN_WORK * mpNext;
    int mPos_num;                   // +0x8
    SET_POS_INFO * mpPos_info;      // +0xc
    WEP_SET_HEAD * mpSet_info;      // +0x10
};

class classPOS_INFO_MAN {
public:
    POS_INFO_MAN_WORK * manager_adr_get(int kind, int type, int no);
};

class classWEAPON {
public:
    unsigned char _pad_0[0x10];
    unsigned char mState;           // +0x10
    unsigned char _pad_11[7];
    unsigned char mRno0;            // +0x18
    unsigned char _pad_19[0x3a7];
    sceVu0FVECTOR mPos;             // +0x3c0
    short mRot_x;                   // +0x3d0
    short mRot_y;                   // +0x3d2
    short mRot_z;                   // +0x3d4
};

class classWORK_MAN {
public:
    classOBJ_MODEL * malloc(unsigned int kind, unsigned int type, unsigned int no, unsigned int attr);
};

class classWEAPON_MAN {
public:
    int wep_set_by_file(int file_id);
};

extern classPOS_INFO_MAN DAT_004b1d70 __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;
extern unsigned long DAT_00434570[];
extern unsigned int DAT_005522a4[];
extern unsigned char DAT_004be304;
extern unsigned short DAT_004be2e8;
extern unsigned char DAT_00551403;
extern unsigned char DAT_00551410;

static inline unsigned int wep_flag_check(unsigned int no)
{
    unsigned int *p = &DAT_005522a4[no >> 5];
    return *p & (1 << (no & 31));
}

static inline WEP_SET_INFO * wep_set_info_search(POS_INFO_MAN_WORK * pInfo_man, int id)
{
    WEP_SET_INFO * pSet_info;
    int i;

    if (pInfo_man->mpSet_info == 0) {
        return 0;
    }
    pSet_info = pInfo_man->mpSet_info->mInfo;
    for (i = 0; i < pInfo_man->mpSet_info->mNum; i++, pSet_info++) {
        if (pSet_info->mId == id) {
            return pSet_info;
        }
    }
    return 0;
}

static inline classWEAPON * wep_put(unsigned int type, unsigned int attr, float * pos, int dir)
{
    classWEAPON * pWep = (classWEAPON *)DAT_004e69e0.malloc(4, type, 0, attr);

    if (pWep != 0) {
        sceVu0CopyVector(pWep->mPos, pos);
        pWep->mRot_x = 0;
        pWep->mRot_y = dir;
        pWep->mRot_z = 0;
        pWep->mRno0 = 0;
    }
    return pWep;
}

int classWEAPON_MAN::wep_set_by_file(int file_id)
{
    POS_INFO_MAN_WORK * pInfo_man;
    SET_POS_INFO * pPos_info;
    WEP_SET_INFO * pSet_info;
    classWEAPON * pWep;
    int i;
    int flag_no;

    pInfo_man = DAT_004b1d70.manager_adr_get(26, file_id, DAT_004be304 + 1);
    if (pInfo_man == 0) {
        pInfo_man = DAT_004b1d70.manager_adr_get(26, file_id, 0);
        if (pInfo_man == 0) {
            return 0;
        }
    }
    pPos_info = pInfo_man->mpPos_info;
    for (i = 0; i < pInfo_man->mPos_num; i++, pPos_info++) {
        pSet_info = wep_set_info_search(pInfo_man, pPos_info->mId);
        if (pSet_info == 0) {
            continue;
        }
        if (pPos_info->mDisable != 0) {
            continue;
        }
        flag_no = (((DAT_004be2e8 & 0xf) << 8) | pPos_info->mFlag_no) & 0xfff;
        if (wep_flag_check(flag_no)) {
            continue;
        }
        if ((DAT_00551403 & 0x5e) == 0x5e || DAT_00551410 != 0) {
            if (DAT_00434570[pSet_info->mWep_type] & 0x0400000000000000UL) {
                continue;
            }
        }
        pWep = wep_put(pSet_info->mWep_type, pSet_info->mAttr, pPos_info->mPos, pPos_info->mDir);
        if (pWep != 0) {
            pWep->mState = pSet_info->mState;
            DAT_005522a4[(unsigned int)flag_no >> 5] |= 1 << (flag_no & 31);
        }
    }
    return 0;
}

#endif
