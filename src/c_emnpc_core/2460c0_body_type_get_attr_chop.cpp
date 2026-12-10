// Recovered from c_emnpc_core.cpp: body_type_get_attr_chop at 0x2460c0, 516 bytes.
// body_type_get_attr_chop

#ifndef RECOVERED_BODY_TYPE_GET_ATTR_CHOP_CPP
#define RECOVERED_BODY_TYPE_GET_ATTR_CHOP_CPP

// classEMNPC_CORE::body_type_get_attr_chop at 0x2460c0 (516 bytes, c_emnpc_core.cpp).

#include "include/vu0.h"

struct classCONFIGDATA {
    char pad0[3];
    unsigned char mAge_limit;  // +0x03
    char pad4[0x10 - 4];
    unsigned char m10;         // +0x10
};

extern classCONFIGDATA Configdata;

struct HIT_WORK {
    unsigned char _pad_0[0x78];
    unsigned long mAttr;       // +0x78
    unsigned char _pad_80[0x94 - 0x80];
    float mPos_y;              // +0x94
};

struct RES_PARTS {
    unsigned char _pad_0[0xd];
    unsigned char mJnt1;       // +0xd
    unsigned char mJnt0;       // +0xe
};

struct JOINT_MTX {
    float m[3][4];
    float mPos[4];             // +0x30
};

extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern RES_PARTS ** DAT_00432c40[];

class classEMNPC_CORE {
public:
    unsigned char _pad_0[8];
    unsigned char mRes_group;  // +0x8
    unsigned char mRes_id;     // +0x9
    unsigned char _pad_a[0xe0 - 0xa];
    JOINT_MTX * mpBase;        // +0xe0
    unsigned char _pad_e4[0x548 - 0xe4];
    int m548;                  // +0x548
    unsigned char _pad_54c[0x6e8 - 0x54c];
    unsigned int mParts_group_rest_flag; // +0x6e8
    unsigned char _pad_6ec[8];
    unsigned int mChop_mask_parts_group_flag; // +0x6f4
    unsigned char _pad_6f8[0x732 - 0x6f8];
    signed char mChop_prio_flag; // +0x732
    int body_type_get_attr_chop(HIT_WORK * pHit_wk, int ck_type);
};

int classEMNPC_CORE::body_type_get_attr_chop(HIT_WORK * pHit_wk, int ck_type)
{
    int type;
    int jnt0;
    int jnt1;
    RES_PARTS * parts;
    sceVu0FVECTOR vec0;
    unsigned long chop_mask;
    unsigned char upper;

    type = -1;
    if ((Configdata.mAge_limit & 2) && !Configdata.m10)
        return type;
    chop_mask = pHit_wk->mAttr & 0x70000000;
    if (ck_type == 0) {
        parts = DAT_00432c40[mRes_group][mRes_id];
        jnt0 = parts->mJnt0;
        jnt1 = parts->mJnt1;
        if (chop_mask == 0x40000000)
            sceVu0InterVector(vec0, mpBase[jnt0].mPos, mpBase[jnt1].mPos, 0.25f);
        else
            sceVu0InterVector(vec0, mpBase[jnt0].mPos, mpBase[jnt1].mPos, 0.75f);
        upper = vec0[1] < pHit_wk->mPos_y;
    } else {
        upper = RAND_STEP() & 1;
    }
    if (upper || (mChop_prio_flag & 1) || (mChop_mask_parts_group_flag & 8) || chop_mask == 0x10000000) {
        if (!(mChop_mask_parts_group_flag & 4) && (mParts_group_rest_flag & 4))
            return 0;
    }
    if (!(mChop_mask_parts_group_flag & 8) && (mParts_group_rest_flag & 8) && chop_mask == 0x40000000 && !m548)
        type = 3;
    return type;
}

#endif
