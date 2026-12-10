// Recovered from c_pl_change.cpp: set_cloth_om at 0x30fe20, 276 bytes.
// ret set just before the break

#ifndef RECOVERED_SET_CLOTH_OM_CPP
#define RECOVERED_SET_CLOTH_OM_CPP

#include "include/vu0.h"

struct MDR_MAN_INFO;

class classMDR_MAN {
public:
    MDR_MAN_INFO * search(unsigned char group, unsigned char id, short type);
};

class classOM {
public:
    unsigned char _pad_0[24];
    unsigned char mRno0; // +0x18
    unsigned char mRno1; // +0x19
    unsigned char mRno2; // +0x1a
    unsigned char mRno3; // +0x1b
    unsigned char _pad_1c[884];
    sceVu0FVECTOR mPos; // +0x390
    short mRot_x; // +0x3a0
    short mRot_y; // +0x3a2
    short mRot_z; // +0x3a4
    unsigned char _pad_3a6[752];
    unsigned char mType; // +0x696
    unsigned char mFlag; // +0x697
    unsigned char _pad_698[24];
    short mTimer; // +0x6b0
};

class classWORK_MAN {
public:
    classOM * malloc(unsigned int group, unsigned int id, unsigned int type, unsigned int kind);
};

class classPLAYER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos; // +0x90
};

struct WEP_OM_CHG_LIST {
    unsigned char pl_id;
    unsigned char m1;
    unsigned char type;
    unsigned char om_id;
};

class classPL_CHANGE {
public:
    unsigned char _pad_0[4];
    unsigned char mOld_pl_id; // +0x4
    int set_cloth_om(classPLAYER * pPl);
};

extern WEP_OM_CHG_LIST DAT_00469eb0[];
extern classWORK_MAN DAT_004e69e0;
extern classMDR_MAN DAT_004b1bf8 __attribute__((section(".sdata")));

int classPL_CHANGE::set_cloth_om(classPLAYER * pPl)
{
    WEP_OM_CHG_LIST * pWocl;
    int ret;
    classOM * pOm;

    ret = 0;
    for (pWocl = DAT_00469eb0; pWocl->pl_id != 0xff; pWocl++) {
        if (pWocl->pl_id != mOld_pl_id) continue;
        if (pWocl->type == 0xff) break;
        if (pWocl->om_id == 0xff) break;
        if (DAT_004b1bf8.search(8, pWocl->om_id, 0) == 0) break;
        pOm = DAT_004e69e0.malloc(8, pWocl->om_id, 0, 0);
        if (pOm == 0) break;
        pOm->mRno0 = 0;
        pOm->mRno1 = 0;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
        pOm->mTimer = 0;
        pOm->mType = pWocl->type;
        pOm->mFlag = 1;
        sceVu0CopyVector(pOm->mPos, pPl->mPos);
        pOm->mRot_x = 0;
        pOm->mRot_y = 0;
        pOm->mRot_z = 0;
        ret = 1;
        break;
    }
    return ret;
}

#endif
