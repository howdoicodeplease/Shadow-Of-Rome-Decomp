// Recovered from em00.cpp: em00_atck_head_tackle at 0x19f160, 1304 bytes.

// Recovered from em00.cpp: em00_atck_head_tackle at 0x19f160, 1304 bytes.
// Enemy 00 head tackle. Step 0 sets up the attack (type 2 also aims at the
// object's position) and starts the wind-up motion; step 1 plays it and on
// its end starts the run with a sound; step 2 loads the run timers from the
// controller's data; step 3 runs until the timer ends, the target is lost or
// close (by type), or the enemy hits something, then plays the stop motion
// (with a crash sound on a hit); step 4 turns toward the aim point from frame
// 30 and ends the action with the motion. Every frame it homes in on the
// target for its type.

#ifndef RECOVERED_EM00_ATCK_HEAD_TACKLE_CPP
#define RECOVERED_EM00_ATCK_HEAD_TACKLE_CPP

#include "include/vu0.h"

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set_motion(int frame, unsigned int blend);
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
};

class classWEAPON;
class classOM;
class classENEMY_MAN;
class classCHARACTER;

struct EM_TACKLE_DATA {
    unsigned char _pad_0[0x39];
    unsigned char mType;            // +0x39
    unsigned char _pad_3a[2];
    int mTime;                      // +0x3c
    int mTime2;                     // +0x40
};

class classEMNPC_EX {
public:
    unsigned char m0;
    unsigned char m1;               // +0x1
    unsigned char m2;               // +0x2
    unsigned char _pad_3[0x1d];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x68];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x168];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x50];
    short mTimer;                   // +0x270
    short mTimer2;                  // +0x272
    unsigned char _pad_274[0x20];
    unsigned short mWall_flag;      // +0x294
    unsigned short mWall_flag2;     // +0x296
    unsigned char _pad_298[0x22c];
    int mHit_obj;                   // +0x4c4
    unsigned char _pad_4c8[0x148];
    sceVu0FVECTOR mAim_pos;         // +0x610
    unsigned char _pad_620[0x1a7];
    unsigned char m7c7;             // +0x7c7
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;       // +0x631
    unsigned char mTask_rno2;       // +0x632
    unsigned char _pad_633[0x69];
    classOBJ_MODEL *mpObj;          // +0x69c
    unsigned char _pad_6a0[4];
    classOBJ_MODEL *mpWep;          // +0x6a4
    unsigned char _pad_6a8[0x3c];
    classOBJ_MODEL *mpOm;           // +0x6e4
    unsigned char _pad_6e8[0x46c];
    EM_TACKLE_DATA *mpData;         // +0xb54
};

extern classENEMY_MAN DAT_004e7ce0;
extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" int atck_disable_entry(classENEMY_MAN *, classEMNPC_EX *, int, int);
extern "C" void thread_mask(classEM_CONTROLLER *, int);
extern "C" void se_call_setid_com(unsigned int, classEMNPC_EX *, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" float Vu0_distance(float *, float *);
extern "C" void se_call(unsigned int, classEMNPC_EX *, float *, unsigned int, signed char, unsigned char);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" short Dir_get(float, float, float, float);
extern "C" int Dir_move(short *, short, short);
extern "C" void com_attack_param_set(classEMNPC_EX *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, classOBJ_MODEL *, int);

void em00_atck_head_tackle(classEMNPC_EX * pEm, classEM_CONTROLLER * pCtrl)
{
    classOBJ_MODEL * pObj;
    classOBJ_MODEL * pWep;
    classOBJ_MODEL * pOm;
    int ang;
    int flag;
    int flag2;
    int type;

    pObj = pCtrl->mpObj;
    pWep = pCtrl->mpWep;
    pOm = pCtrl->mpOm;
    type = pCtrl->mpData->mType;
    ang = (pEm->m2 == 32) ? 64 : 32;

    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->mCondition |= 0x80000000;
        if (type < 2) {
            com_attack_param_init(pEm, 0, 0);
        } else {
            com_attack_param_init(pEm, 0, 6);
            Vu0CopyVector(pEm->mAim_pos, pOm->mPos);
        }
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->set_motion(2631, 64);
        atck_disable_entry(&DAT_004e7ce0, pEm, 1, 180);
        thread_mask(pCtrl, 0);
        pCtrl->mTask_rno2 = 0;
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->m2 == 32) {
            pEm->m7c7 = 1;
        }
        ang = 128;
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->set_motion(2632, 64);
            pCtrl->mTask_rno1++;
            se_call_setid_com(0x2000090a, pEm, pEm->m1, pEm->m2, pEm->mPos, 0, 0, 0);
        }
        break;
    case 2:
        pEm->mTimer = pCtrl->mpData->mTime;
        pEm->mTimer2 = pCtrl->mpData->mTime2;
        if (pEm->mTimer == 0) {
            pEm->mTimer = 60;
        }
        pCtrl->mTask_rno1++;
    case 3:
        flag = 0;
        flag2 = 0;
        switch (type) {
        case 0:
            if (pCtrl->mTask_rno2 && pEm->mTimer2 > 0) {
                if (--pEm->mTimer2 <= 0) {
                    flag2 = 1;
                }
            }
            if (--pEm->mTimer == 0) {
                flag2 = 1;
            }
            break;
        case 1:
            if (pWep == 0) {
                flag2 = 1;
            } else if (Vu0_distance(pEm->mPos, pWep->mPos) < 100.0f) {
                flag2 = 1;
            }
            break;
        case 2:
            if (pOm == 0) {
                flag2 = 1;
            }
            break;
        }
        if (pEm->m2 == 32) {
            pEm->m7c7 = 1;
        }
        if (((pEm->mWall_flag | pEm->mWall_flag2) & 0xf) || pEm->mHit_obj) {
            flag = 1;
        }
        if (flag || flag2) {
            pEm->mpMotion->set_motion(2633, 64);
            if (flag) {
                se_call(0x382f0600, pEm, pEm->mPos, 0, 0, 0);
            }
            pCtrl->mTask_rno1++;
        }
        break;
    case 4:
        if (pEm->mpMotion->end_check(0)) {
            frame_add_set(pEm->mpMotion, 0, 0);
            Human_action_end(pEm, pCtrl);
        }
        if (frame_no_get(pEm->mpMotion, 0) >= 30) {
            ang = Dir_get(pEm->mPos[0], pEm->mPos[2], pEm->mAim_pos[0], pEm->mAim_pos[2]);
            Dir_move(&pEm->mDir_y, ang, 32);
        }
        break;
    }
    com_attack_param_set(pEm);
    switch (type) {
    case 0:
        if (pObj && !pCtrl->mTask_rno2) {
            em_com_attack_horming(pEm, pObj, ang);
            if (Vu0_distance(pEm->mPos, pObj->mPos) < 250.0f) {
                pCtrl->mTask_rno2++;
            }
        }
        break;
    case 1:
        if (pWep) {
            em_com_attack_horming(pEm, pWep, 64);
        }
        break;
    case 2:
        if (pOm) {
            em_com_attack_horming(pEm, pOm, 64);
        }
        break;
    }
}

#endif
