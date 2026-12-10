// Recovered from om02.cpp: om02_pl_control_stone at 0x1b0610, 776 bytes.

// Recovered from om02.cpp: om02_pl_control_stone at 0x1b0610, 776 bytes.
// Player control while pushing the om02 stone. Step 0 starts the push motion.
// Step 1 waits until frame 16, then puts the held weapon back into the item
// list and plays the push sound; every frame it turns the player toward a
// point 200 units in front of the stone (along the stone's facing). Step 2
// waits for the motion to end and starts the next one. Step 3 hands control
// back after frame 10.

#ifndef RECOVERED_OM02_PL_CONTROL_STONE_CPP
#define RECOVERED_OM02_PL_CONTROL_STONE_CPP

#include "include/vu0.h"

class classITEM_DISP;

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

class classWEAPON {
public:
    unsigned char _pad_0[0x384];
    int m384;                       // +0x384
};

class classPLAYER {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;            // +0x16
    unsigned char _pad_17[0x79];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mAng_y;                   // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x4cd - 0x220];
    signed char m4cd;               // +0x4cd
    unsigned char _pad_4ce[0x51c - 0x4ce];
    classWEAPON *mpWeapon;          // +0x51c
};

struct OM_MODEL {
    unsigned char m0;               // +0x0
    unsigned char mType;            // +0x1
    unsigned char mNo;              // +0x2
    unsigned char _pad_3[0x8d];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mAng_y;                   // +0xb2
};

struct OM_WORK {
    unsigned char _pad_0[0x10];
    OM_MODEL *mpModel;              // +0x10
};

extern int DAT_004b1c0c __attribute__((section(".sdata")));
extern sceVu0FVECTOR pos;
extern classITEM_DISP DAT_004ff610;
extern OM_WORK *DAT_004e8084;

extern "C" void com_wep_ex_motion_set(classPLAYER *, int, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void status_set(classWEAPON *, int);
extern "C" void get_item(classITEM_DISP *, unsigned int, classWEAPON *);
extern "C" void motion_id_set(classWEAPON *, int);
extern "C" void com_wep_motion_set(classPLAYER *);
extern "C" void se_call(unsigned int, classPLAYER *, float *, unsigned int, signed char, unsigned char);
extern "C" float FUN_0011f6b0(float);
extern "C" float FUN_0011f410(float);
extern "C" short Dir_get(float, float, float, float);
extern "C" void Dir_move_diff(short *, short, short, int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" void aux_control_end(classPLAYER *, int);

extern "C" int om02_pl_control_stone(classPLAYER * pPl)
{
    classWEAPON * pWep;
    OM_WORK * pOm;
    int flag;

    pPl->m4cd = 1;
    switch (pPl->mRno2) {
    case 0:
        com_wep_ex_motion_set(pPl, -1, 0);
        pPl->mpMotion->set(2759, 64);
        pPl->mRno2++;
        break;
    case 1:
        if (frame_no_get(pPl->mpMotion, 0) > 16) {
            pWep = pPl->mpWeapon;
            if (pWep) {
                status_set(pWep, 1);
                get_item(&DAT_004ff610, 0x80000009, pWep);
                motion_id_set(pWep, -1);
                com_wep_motion_set(pPl);
                pWep->m384 = 0;
                pPl->mpWeapon = 0;
            }
            se_call(0x3020b00, pPl, pPl->mPos, 0, 0, 0);
            pPl->mRno2++;
        }
        pOm = DAT_004e8084;
        flag = 0;
        if (pOm && pOm->mpModel && pOm->mpModel->mType == 8 && pOm->mpModel->mNo == 2) {
            sceVu0CopyVector(pos, pOm->mpModel->mPos);
            pos[0] += -200.0f * FUN_0011f6b0(3.1415927f * pOm->mpModel->mAng_y / 2048.0f);
            pos[2] += -200.0f * FUN_0011f410(3.1415927f * pOm->mpModel->mAng_y / 2048.0f);
            flag = 1;
        }
        if (flag == 1) {
            DAT_004b1c0c = Dir_get(pPl->mPos[0], pPl->mPos[2], pos[0], pos[2]);
            Dir_move_diff(&pPl->mAng_y, DAT_004b1c0c, 256, 2);
        }
        break;
    case 2:
        if (pPl->mpMotion->end_check(0)) {
            pPl->mpMotion->set(2560, 64);
            pPl->mRno2++;
        }
        break;
    case 3:
        if (frame_no_get(pPl->mpMotion, 0) > 10) {
            frame_add_set(pPl->mpMotion, 0, 0);
            aux_control_end(pPl, 0);
        }
        break;
    }
    return 0;
}

#endif
