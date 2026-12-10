// Recovered from emc_env_func.cpp: Emc_env_obstruct_check at 0x292310, 900 bytes.
// group3 clean C

#ifndef RECOVERED_EMC_ENV_OBSTRUCT_CHECK_CPP
#define RECOVERED_EMC_ENV_OBSTRUCT_CHECK_CPP

#include "include/vu0.h"

struct EM_RES_INFO {
    unsigned char _pad_0[0xa];
    unsigned char head_jnt;         // +0xa
};

extern EM_RES_INFO **DAT_00432c40[];

class classWORK_CORE {
public:
    unsigned char mFlag;            // +0x0
    unsigned char mGroup;           // +0x1
    unsigned char _pad_2[6];
    unsigned char mRes_group;       // +0x8
    unsigned char mRes_id;          // +0x9
    unsigned char _pad_a[0x90 - 0xa];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0xe0 - 0xa0];
    sceVu0FMATRIX *mpMtx;           // +0xe0
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x63c];
    signed char mMode;              // +0x63c
    unsigned char _pad_63d[3];
    classWORK_CORE *mpEm;           // +0x640
    unsigned char _pad_644[0x69c - 0x644];
    classWORK_CORE *mpTarget0;      // +0x69c
    unsigned char _pad_6a0[4];
    classWORK_CORE *mpTarget1;      // +0x6a4
    unsigned char _pad_6a8[4];
    classWORK_CORE *mpTarget2;      // +0x6ac
    classWORK_CORE *mpTarget3;      // +0x6b0
    unsigned char _pad_6b4[0x6c0 - 0x6b4];
    float mPos0[4];                 // +0x6c0
    float mPos1[4];                 // +0x6d0
};

int Obstruct_check(classWORK_CORE *, float *, float *, unsigned int);


int Emc_env_obstruct_check(classEM_CONTROLLER *pCtrl, int target)
{
    classWORK_CORE *pEm;
    classWORK_CORE *pTgt;
    int jnt;

    switch (pCtrl->mMode) {
    case 0:
        break;
    case 1:
        pEm = pCtrl->mpEm;
        jnt = DAT_00432c40[pEm->mRes_group][pEm->mRes_id]->head_jnt;
        if (target & 1) {
            pTgt = pCtrl->mpTarget0;
            if (pTgt) {
                switch (pTgt->mGroup) {
                case 0:
                case 1:
                case 2:
                    return Obstruct_check(pEm, pTgt->mpMtx[DAT_00432c40[pTgt->mRes_group][pTgt->mRes_id]->head_jnt][3],
                                          pEm->mpMtx[jnt][3], 0x105);
                default:
                    return Obstruct_check(pEm, pTgt->mPos, pEm->mpMtx[jnt][3], 0x105);
                }
            }
            else
                return 0;
        }
        if (target & 2) {
            pTgt = pCtrl->mpTarget1;
            if (pTgt)
                return Obstruct_check(pEm, pTgt->mPos, pEm->mpMtx[jnt][3], 0x105);
            else
                return 0;
        }
        if (target & 4) {
            pTgt = pCtrl->mpTarget2;
            if (pTgt) {
                switch (pTgt->mGroup) {
                case 0:
                case 1:
                case 2:
                    return Obstruct_check(pEm, pTgt->mpMtx[DAT_00432c40[pTgt->mRes_group][pTgt->mRes_id]->head_jnt][3],
                                          pEm->mpMtx[jnt][3], 0x105);
                default:
                    return Obstruct_check(pEm, pTgt->mPos, pEm->mpMtx[jnt][3], 0x105);
                }
            }
            else
                return 0;
        }
        if (target & 8) {
            pTgt = pCtrl->mpTarget3;
            if (pTgt) {
                switch (pTgt->mGroup) {
                case 0:
                case 1:
                case 2:
                    return Obstruct_check(pEm, pTgt->mpMtx[DAT_00432c40[pTgt->mRes_group][pTgt->mRes_id]->head_jnt][3],
                                          pEm->mpMtx[jnt][3], 0x105);
                default:
                    return Obstruct_check(pEm, pTgt->mPos, pEm->mpMtx[jnt][3], 0x105);
                }
            }
            else
                return 0;
        }
        if (target & 0x10)
            return Obstruct_check(pEm, pCtrl->mPos0, pEm->mpMtx[jnt][3], 0x105);
        if (target & 0x20)
            return Obstruct_check(pEm, pCtrl->mPos1, pEm->mpMtx[jnt][3], 0x105);
        break;
    }
    return 0;
}

#endif
