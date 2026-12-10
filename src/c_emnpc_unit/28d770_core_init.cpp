// Recovered from c_emnpc_unit.cpp: core_init at 0x28d770, 616 bytes.
// unit NPC setup

// Recovered from c_emnpc_unit.cpp: core_init at 0x28d770, 616 bytes.
// Sets up a unit NPC: resets its position and direction to the initial ones,
// rolls its life from the enemy (group 66) or NPC parameter table for the
// current difficulty, picks its map colour, registers its shared model work,
// scales the life of ids 17 and 18 by difficulty, and starts its controller
// code. A unit placed in the player's area becomes a full model at once.

#ifndef RECOVERED_CORE_INIT_CPP
#define RECOVERED_CORE_INIT_CPP

#include "include/vu0.h"

extern unsigned int DAT_004ec270;

class classOBJ_MODEL;
class classWORK_CORE;

class classEM_SHARING {
public:
    unsigned char _pad_0[0x10];
    void init(classOBJ_MODEL *pMod);
};

class classEM_SHARING_MAN {
public:
    void *entry(classEM_SHARING *pShare);
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x640];
    void controller_init(void);
    void ctrl_env_set(int type, classWORK_CORE *pWork);
    void code_init(unsigned int code);
    void init_pos_set(float *pos, int dir, int area);
};

struct EM_PARAM_TBL {
    unsigned char _pad_0[0x10];
    short *pLife[4];                // +0x10
};

class classEMNPC_UNIT;
class classENEMY_MAN {
public:
    void unit_change_model(classEMNPC_UNIT *);
};

extern EM_PARAM_TBL *DAT_0043b970[];
extern EM_PARAM_TBL *DAT_00441a10[];
extern classEM_SHARING_MAN DAT_00558540;
extern unsigned char DAT_004b1acc[];
extern unsigned char DAT_004be304;
extern unsigned short DAT_004be2e8;
extern classENEMY_MAN DAT_004e7ce0;

class classEMNPC_UNIT {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;           // +0x01
    unsigned char mId;              // +0x02
    unsigned char _pad_3[3];
    unsigned short mWork_status;    // +0x06
    unsigned char _pad_8[8];
    unsigned char mCtrl_type;       // +0x10
    unsigned char _pad_11[3];
    int mRno0;                      // +0x14
    unsigned char _pad_18[0x40 - 0x18];
    short mLife_max;                // +0x40
    short mLife;                    // +0x42
    int mArea_no;                   // +0x44
    unsigned char _pad_48[0x50 - 0x48];
    sceVu0FVECTOR mPos;             // +0x50
    short mDir;                     // +0x60
    unsigned char _pad_62[0x70 - 0x62];
    sceVu0FVECTOR mInit_pos;        // +0x70
    short mInit_dir;                // +0x80
    unsigned char _pad_82[0x87 - 0x82];
    signed char mMap_color;         // +0x87
    unsigned char _pad_88[0x90 - 0x88];
    classEM_CONTROLLER mCtrl;       // +0x90
    unsigned char _pad_6d8[0x6d8 - 0x90 - sizeof(classEM_CONTROLLER)];
    classEM_SHARING *pSharing;      // +0x6d8
    unsigned char _pad_6dc[0xc9c - 0x6dc];
    float mVirtual_mot_spd;         // +0xc9c
    short mVirtual_mot_frame;       // +0xca0
    short mVirtual_mot_cnt;         // +0xca2
    signed char mVirtual_mot_flag;  // +0xca4
    unsigned char _pad_ca5[0xcf4 - 0xca5];
    unsigned int mParts_group_rest_flag; // +0xcf4
    unsigned char _pad_cf8[0xd00 - 0xcf8];
    classEM_SHARING mSharing;       // +0xd00
    void core_init(void);
};

void classEMNPC_UNIT::core_init(void)
{
    EM_PARAM_TBL *pParam_tbl;

    mWork_status |= 4;
    sceVu0CopyVector(mPos, mInit_pos);
    mDir = mInit_dir;
    mVirtual_mot_spd = 0.0f;
    mVirtual_mot_frame = 0;
    mVirtual_mot_cnt = 0;
    mVirtual_mot_flag = 0;
    if (mGroup == 66) {
        pParam_tbl = DAT_0043b970[mId];
    } else {
        pParam_tbl = DAT_00441a10[mId];
    }
    mLife_max = mLife = pParam_tbl->pLife[DAT_004be304][(DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5) & 0xf];
    mParts_group_rest_flag = 31;
    if (!(mMap_color & 0x80)) {
        if (mGroup == 66) {
            mMap_color = 2;
        } else {
            mMap_color = 4;
        }
    } else {
        mMap_color &= 0x7f;
    }
    mSharing.init(0);
    DAT_00558540.entry(&mSharing);
    if (mGroup != 66) {
        switch (mId) {
        case 17:
        case 18:
            mLife = mLife_max = mLife_max * DAT_004b1acc[DAT_004be304] / 100;
            break;
        }
    }
    mCtrl.controller_init();
    mCtrl.ctrl_env_set(0, (classWORK_CORE *)this);
    mCtrl.code_init(((mGroup - 64) << 16) | (mId << 8) | mCtrl_type);
    mCtrl.init_pos_set(mPos, mDir, DAT_004be2e8);
    pSharing = &mSharing;
    if (mArea_no == DAT_004be2e8) {
        DAT_004e7ce0.unit_change_model(this);
    }
    mRno0 = 1;
}

#endif
