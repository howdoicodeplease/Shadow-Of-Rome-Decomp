// Recovered from c_emnpc_core.cpp: chop_type_get at 0x245b60, 1376 bytes.
// fable2 clean C

// Recovered from classEMNPC_CORE::chop_type_get at 0x245b60, 1376 bytes.
// Picks which body part a cutting hit severs: an arm, the body or the head,
// from the hit's attack kind and direction and the parts still attached.

#ifndef RECOVERED_CHOP_TYPE_GET_CPP
#define RECOVERED_CHOP_TYPE_GET_CPP

#include "include/vu0.h"

struct HIT_WORK {
    unsigned char _pad_0[0x78];
    unsigned long damage_attr;      // +0x78
    unsigned char _pad_80;
    unsigned char mDir_type;        // +0x81
    unsigned char _pad_82[0x90 - 0x82];
    float mPos[4];                  // +0x90
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mRot_y;                   // +0xb2
    unsigned char _pad_b4[0xe0 - 0xb4];
    int me0;                        // +0xe0
    unsigned char _pad_e4[0x478 - 0xe4];
    classEMNPC_CORE *mpDamage_parent; // +0x478
    unsigned char _pad_47c[0x6e8 - 0x47c];
    unsigned int mParts_group_rest_flag; // +0x6e8
    unsigned char _pad_6ec[0x710 - 0x6ec];
    unsigned int mCtrl_attr;        // +0x710
    unsigned char _pad_714[0x760 - 0x714];
    unsigned int mFracture_flag;    // +0x760
    int chop_type_get(HIT_WORK *pHit_wk, int limit_flag, int s_type, int d_type);
};

extern unsigned char DAT_00551403;
extern unsigned char DAT_00551410;

extern "C" int arm_type_get_attr_chop(classEMNPC_CORE *, HIT_WORK *, int);
extern "C" int body_type_get_attr_chop(classEMNPC_CORE *, HIT_WORK *, int);
extern "C" short Dir_get(float, float, float, float);
extern "C" int Dir_diff_get(short, short);
extern "C" int Dir_base_get(int, short);

static inline int fracture_ck(classEMNPC_CORE *pEm, int bit)
{
    if (DAT_00551403 & 4)
        return bit;
    return pEm->mFracture_flag & bit;
}

static inline int arm_chop_type_get(classEMNPC_CORE *pEm, int flag)
{
    int type;

    type = -1;
    if (pEm->mpDamage_parent && Dir_base_get(pEm->me0, pEm->mpDamage_parent->mRot_y) == 0)
        flag ^= 1;
    if (!flag) {
        if ((pEm->mParts_group_rest_flag & 1) && !fracture_ck(pEm, 1))
            type = 6;
    }
    else {
        if ((pEm->mParts_group_rest_flag & 2) && !fracture_ck(pEm, 2))
            type = 7;
    }
    return type;
}

int classEMNPC_CORE::chop_type_get(HIT_WORK *pHit_wk, int limit_flag, int s_type, int d_type)
{
    int type;
    short dir;

    type = -1;
    if (!(mCtrl_attr & 0x100000))
        return type;
    {
        switch (pHit_wk->damage_attr & 0x70000000) {
        case 0x10000000:
        case 0x40000000:
            switch (pHit_wk->mDir_type) {
            case 1:
            case 7:
                if (limit_flag || d_type)
                    type = arm_type_get_attr_chop(this, pHit_wk, 0);
                else
                    type = body_type_get_attr_chop(this, pHit_wk, 1);
                break;
            case 4:
                if (limit_flag)
                    type = arm_type_get_attr_chop(this, pHit_wk, 0);
                else if (!s_type)
                    type = body_type_get_attr_chop(this, pHit_wk, 0);
                else {
                    type = arm_type_get_attr_chop(this, pHit_wk, 0);
                    if (type == -1)
                        type = body_type_get_attr_chop(this, pHit_wk, 0);
                }
                break;
            case 3:
            case 9:
                if (limit_flag || d_type)
                    type = arm_type_get_attr_chop(this, pHit_wk, 1);
                else
                    type = body_type_get_attr_chop(this, pHit_wk, 1);
                break;
            case 6:
                if (limit_flag)
                    type = arm_type_get_attr_chop(this, pHit_wk, 1);
                else if (!s_type)
                    type = body_type_get_attr_chop(this, pHit_wk, 0);
                else {
                    type = arm_type_get_attr_chop(this, pHit_wk, 1);
                    if (type == -1)
                        type = body_type_get_attr_chop(this, pHit_wk, 0);
                }
                break;
            default:
                dir = Dir_get(mPos[0], mPos[2], pHit_wk->mPos[0], pHit_wk->mPos[2]);
                type = arm_type_get_attr_chop(this, pHit_wk, Dir_diff_get(mRot_y, dir) >= 0);
                break;
            }
            break;
        case 0x20000000:
            switch (pHit_wk->mDir_type) {
            case 4:
                type = arm_chop_type_get(this, 0);
                break;
            case 6:
                type = arm_chop_type_get(this, 1);
                break;
            default:
                if (limit_flag) {
                    dir = Dir_get(mPos[0], mPos[2], pHit_wk->mPos[0], pHit_wk->mPos[2]);
                    type = arm_chop_type_get(this, Dir_diff_get(mRot_y, dir) >= 0);
                }
                else if (!fracture_ck(this, 16))
                    type = 10;
                break;
            }
            break;
        case 0x30000000:
            if ((!(DAT_00551403 & 2) || DAT_00551410) && !limit_flag) {
                type = 4;
                break;
            }
        default:
            return -1;
        }
    }
    return type;
}

#endif
