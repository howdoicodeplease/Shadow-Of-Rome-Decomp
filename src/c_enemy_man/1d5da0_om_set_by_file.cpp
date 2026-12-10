// Recovered from c_enemy_man.cpp: om_set_by_file at 0x1d5da0, 532 bytes.
// om_set_by_file

#ifndef RECOVERED_OM_SET_BY_FILE_CPP
#define RECOVERED_OM_SET_BY_FILE_CPP

// Recovered from c_enemy_man.cpp: classENEMY_MAN::om_set_by_file at
// 0x1d5da0, 532 bytes. Places the objects listed in a position file. It
// takes the file's object list for the current stage variant, or the base
// one. For each placement that names a known object type, is not turned
// off and whose story flag (if any) is not yet set, it creates the object
// with the type's resource, then gives it the placement's id, the type's
// settings, the story flag, its link numbers (none when the type has no
// link), its position and facing, and an extra attribute when the type
// asks for one. Always returns 0.

#include "include/vu0.h"

class classPOS_INFO_MAN;
class classWORK_MAN;

struct OM_SET_INFO {
    unsigned char mId;             // +0x00
    unsigned char mGroup;          // +0x01
    unsigned char mType;           // +0x02
    unsigned char mKind;           // +0x03
    unsigned char mFree[4];        // +0x04
    short mLink0;                  // +0x08
    short mLink1;                  // +0x0a
    signed char mAttr;             // +0x0c
    unsigned char _pad_d[0x20 - 0xd];
};

struct OM_SET_TBL {
    int mNum;                      // +0x00
    unsigned char _pad_4[0xc];
    OM_SET_INFO mInfo[1];          // +0x10
};

struct SET_POS_INFO {
    unsigned char mNo;             // +0x00
    signed char mId;               // +0x01
    unsigned short mFlag_no;       // +0x02
    unsigned char _pad_4[3];
    signed char mOff;              // +0x07
    unsigned char _pad_8[2];
    short mDir_y;                  // +0x0a
    unsigned char _pad_c[4];
    sceVu0FVECTOR mPos;            // +0x10
};

struct POS_INFO_MAN_WORK {
    unsigned char _pad_0[8];
    int mNum;                      // +0x08
    SET_POS_INFO * mpPos_info;     // +0x0c
    OM_SET_TBL * mpSet_tbl;        // +0x10
};

class classOM {
public:
    unsigned char _pad_0[5];
    unsigned char mNo;             // +0x05
    unsigned char _pad_6[0x18 - 6];
    unsigned char mFree[4];        // +0x18
    unsigned char _pad_1c[0x390 - 0x1c];
    sceVu0FVECTOR mInit_pos;       // +0x390
    short mInit_dir[3];            // +0x3a0
    unsigned char _pad_3a6[0x696 - 0x3a6];
    unsigned char mLink0;          // +0x696
    unsigned char mLink1;          // +0x697
    unsigned char _pad_698[0x6b0 - 0x698];
    unsigned short mBreak_flag;    // +0x6b0
    unsigned char _pad_6b2[2];
    unsigned int mOm_attr;         // +0x6b4
};

class classENEMY_MAN {
public:
    int om_set_by_file(int file_id);
};

extern classPOS_INFO_MAN DAT_004b1d70 __attribute__((section(".sdata")));
extern unsigned char DAT_004be304;
extern unsigned int DAT_00552264[];
extern int DAT_004e69e0;

extern "C" POS_INFO_MAN_WORK * manager_adr_get(classPOS_INFO_MAN *, int, int, int);
extern "C" classOM * malloc(classWORK_MAN *, unsigned int, unsigned int, unsigned int, unsigned int);

// Tests a bit in a flag table.
static inline unsigned int FLAG_CHK(unsigned int * tbl, unsigned int no)
{
    unsigned int * p = &tbl[no >> 5];

    return *p & (1 << (no & 0x1f));
}

// The object type with the given id, or 0.
inline OM_SET_INFO * om_set_info_get(POS_INFO_MAN_WORK * pInfo_man, int id)
{
    OM_SET_TBL * pTbl = pInfo_man->mpSet_tbl;
    OM_SET_INFO * pSet_info;
    int i;

    if (!pTbl) {
        return 0;
    }
    pSet_info = pTbl->mInfo;
    for (i = 0; i < pTbl->mNum; i++, pSet_info++) {
        if (pSet_info->mId == id) {
            return pSet_info;
        }
    }
    return 0;
}

int classENEMY_MAN::om_set_by_file(int file_id)
{
    POS_INFO_MAN_WORK * pInfo_man;
    SET_POS_INFO * pPos_info;
    OM_SET_INFO * pSet_info;
    classOM * pOm;
    int i;

    pInfo_man = manager_adr_get(&DAT_004b1d70, 25, file_id, DAT_004be304 + 1);
    if (!pInfo_man) {
        pInfo_man = manager_adr_get(&DAT_004b1d70, 25, file_id, 0);
        if (!pInfo_man) {
            return 0;
        }
    }
    pPos_info = pInfo_man->mpPos_info;
    for (i = 0; i < pInfo_man->mNum; i++, pPos_info++) {
        pSet_info = om_set_info_get(pInfo_man, pPos_info->mId);
        if (pSet_info && !pPos_info->mOff) {
            if (!pPos_info->mFlag_no || !FLAG_CHK(DAT_00552264, pPos_info->mFlag_no)) {
                pOm = malloc((classWORK_MAN *)&DAT_004e69e0, 8, pSet_info->mGroup, pSet_info->mType, pSet_info->mKind);
                if (pOm) {
                    pOm->mNo = pPos_info->mNo;
                    pOm->mFree[0] = pSet_info->mFree[0];
                    pOm->mFree[1] = pSet_info->mFree[1];
                    pOm->mFree[2] = pSet_info->mFree[2];
                    pOm->mFree[3] = pSet_info->mFree[3];
                    pOm->mBreak_flag = pPos_info->mFlag_no;
                    if (pSet_info->mLink0 >= 0) {
                        pOm->mLink0 = pSet_info->mLink0;
                        pOm->mLink1 = pSet_info->mLink1;
                    } else {
                        pOm->mLink0 = 255;
                        pOm->mLink1 = 0;
                    }
                    sceVu0CopyVector(pOm->mInit_pos, pPos_info->mPos);
                    pOm->mInit_dir[0] = 0;
                    pOm->mInit_dir[1] = pPos_info->mDir_y;
                    pOm->mInit_dir[2] = 0;
                    if (pSet_info->mAttr) {
                        pOm->mOm_attr |= 0x80000;
                    }
                }
            }
        }
    }
    return 0;
}

#endif
