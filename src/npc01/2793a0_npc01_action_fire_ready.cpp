// Recovered from npc01.cpp: npc01_action_fire_ready at 0x2793a0, 968 bytes.

// Recovered from npc01.cpp: npc01_action_fire_ready at 0x2793a0, 968 bytes.
// Fire-breather getting ready: once, spawns the fire model 25 units ahead
// of the npc (rotated by its facing), equips three torches (parts 15, 13,
// 13 with their offsets) and starts the flame breath effect, then plays the
// ready motion. During the motion it shows and hides the torches at frames
// 0, 190, 315 and 640 (with a sound at 640) and ends the action when the
// motion finishes.

#ifndef RECOVERED_NPC01_ACTION_FIRE_READY_CPP
#define RECOVERED_NPC01_ACTION_FIRE_READY_CPP

#include "include/vu0.h"

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(unsigned int no);
    virtual void set(unsigned int no, int blend);
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[5];
    unsigned char m5;               // +0x05
    unsigned short m6;              // +0x06
};

class classOM : public classOBJ_MODEL {
};

struct EMC_WORK_INIT_TBL {
    unsigned char _pad_0[0xc];
    float mPos[3];                  // +0x0c
    short mDir_y;                   // +0x18
};

struct NPC01_FREE {
    unsigned char _pad_0[7];
    signed char mFire_set;          // +0x07
    unsigned char _pad_8[4];
    classOM * mpTorch0;             // +0x0c
    classOM * mpTorch2;             // +0x10
    classOM * mpTorch1;             // +0x14
    signed char mBreath_set;        // +0x18
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE * mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x3a6 - 0x220];
    short mSecall_check;            // +0x3a6
    unsigned char _pad_3a8[0x9a0 - 0x3a8];
    NPC01_FREE mFree;               // +0x9a0
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;       // +0x631
};

extern EMC_WORK_INIT_TBL DAT_00459670;
extern sceVu0FVECTOR DAT_004596a0;

extern "C" void Vu0_make_matrix_Y(float (*)[4], short);
extern "C" classOBJ_MODEL * model_work_set(classEM_CONTROLLER *, EMC_WORK_INIT_TBL *);
extern "C" classOM * om_equip(classEM_CONTROLLER *, classEMNPC_EX *, int, int, int, int);
extern "C" void equip_om_ofs_set(classEM_CONTROLLER *, classOM *, float, float, float, short, short, short);
extern "C" unsigned int Set_flame_breath(classEMNPC_EX *, float *, unsigned int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void se_call(unsigned int, classEMNPC_EX *, float *, unsigned int, signed char, unsigned char);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);

void npc01_action_fire_ready(classEMNPC_EX * pNpc, classEM_CONTROLLER * pCtrl)
{
    NPC01_FREE * pFree = &pNpc->mFree;
    sceVu0FVECTOR vec;
    sceVu0FMATRIX m;
    classOBJ_MODEL * pObj;

    switch (pCtrl->mTask_rno1) {
    case 0:
        if (pFree->mFire_set == 0) {
            Vu0_make_matrix_Y(m, pNpc->mDir_y);
            sceVu0ApplyMatrix(vec, m, DAT_004596a0);
            sceVu0AddVector(vec, pNpc->mPos, vec);
            DAT_00459670.mPos[0] = vec[0];
            DAT_00459670.mPos[1] = vec[1];
            DAT_00459670.mPos[2] = vec[2];
            DAT_00459670.mDir_y = pNpc->mDir_y;
            pObj = model_work_set(pCtrl, &DAT_00459670);
            if (pObj != 0) {
                pObj->m5 = 32;
                pFree->mFire_set = 1;
            }
        }
        if (pFree->mpTorch0 == 0) {
            pFree->mpTorch0 = om_equip(pCtrl, pNpc, 15, 0, 0, 0);
            if (pFree->mpTorch0 != 0) {
                pFree->mpTorch0->m5 = 33;
                equip_om_ofs_set(pCtrl, pFree->mpTorch0, -11.0f, -3.0f, 0.0f, 0, 0, 0);
            }
        }
        if (pFree->mpTorch1 == 0) {
            pFree->mpTorch1 = om_equip(pCtrl, pNpc, 13, 0, 0, 1);
            if (pFree->mpTorch1 != 0) {
                pFree->mpTorch1->m5 = 34;
                equip_om_ofs_set(pCtrl, pFree->mpTorch1, 11.0f, -3.0f, 0.0f, 0, 0, 0);
            }
        }
        if (pFree->mpTorch2 == 0) {
            pFree->mpTorch2 = om_equip(pCtrl, pNpc, 13, 0, 0, 0);
            if (pFree->mpTorch2 != 0) {
                pFree->mpTorch2->m5 = 35;
                equip_om_ofs_set(pCtrl, pFree->mpTorch2, -11.0f, -3.0f, 0.0f, 0, 0, 0);
            }
        }
        if (pFree->mBreath_set == 0) {
            sceVu0FVECTOR ofs = { 0.0f, 10.0f, 20.0f, 1.0f };
            Set_flame_breath(pNpc, ofs, 8);
            pFree->mBreath_set = 1;
        }
        pNpc->mpMotion_spline->set(2578, 64);
        pCtrl->mTask_rno1++;
    case 1:
        switch (frame_no_get(pNpc->mpMotion_spline, 0)) {
        case 0:
            pFree->mpTorch0->m6 |= 2;
            pFree->mpTorch1->m6 |= 2;
            pFree->mpTorch2->m6 &= ~2;
            break;
        case 190:
            pFree->mpTorch0->m6 &= ~2;
            pNpc->mSecall_check = 0x4000;
            break;
        case 315:
            pFree->mpTorch2->m6 |= 2;
            break;
        case 640:
            pFree->mpTorch0->m6 |= 2;
            pFree->mpTorch2->m6 &= ~2;
            se_call(0xa100600, pNpc, pNpc->mPos, 0, 0, 0);
            pNpc->mSecall_check &= 0xbf00;
            break;
        }
        if (pNpc->mpMotion_spline->end_check(0)) {
            frame_add_set(pNpc->mpMotion_spline, 0, 0);
            pCtrl->mTask_rno1++;
            Human_action_end(pNpc, pCtrl);
        }
        break;
    case 2:
        break;
    }
}

#endif
