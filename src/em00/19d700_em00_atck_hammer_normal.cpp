// Recovered from em00.cpp: em00_atck_hammer_normal at 0x19d700, 1008 bytes.

#ifndef RECOVERED_EM00_ATCK_HAMMER_NORMAL_CPP
#define RECOVERED_EM00_ATCK_HAMMER_NORMAL_CPP

// Recovered from em00.cpp: em00_atck_hammer_normal at 0x19d700, 1008 bytes.
// Enemy 00 hammer swing. Without a weapon it falls back to a plain motion and
// ends the action. Step 0 starts the attack and goes straight to step 4;
// steps 2 and 3 hold the motion for 15 frames. In step 4 the hammer raises
// sand smoke at frame 61 and, past frame 100, swings again when the first
// swing hit (type 0) or always (type 2). Step 5 sets off the maul effect at
// frame 44 and ends the action when the motion ends.

#include "include/vu0.h"

class classWEAPON;
class classOBJ_MODEL;

struct EM_RES_INFO {
    unsigned char wep_jnt;          // +0x0
};

extern EM_RES_INFO ** DAT_00432c40[];

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void frame_add_set(int frame, unsigned int blend);

    unsigned int frame_no_get(unsigned int no);
};

class classWEAPON {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;           // +0x1
    unsigned char mId;              // +0x2
    unsigned char _pad_3[0x8d];
    sceVu0FVECTOR mPos;             // +0x90
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[8];
    unsigned char mRes_group;       // +0x8
    unsigned char mRes_id;          // +0x9
    unsigned char _pad_a[22];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0xb8];
    sceVu0FMATRIX * mpMtx;          // +0xe0
    unsigned char _pad_e4[0x138];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x50];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x2aa];
    classWEAPON *mpWeapon;          // +0x51c
    unsigned char _pad_520[0x1fd];
    unsigned char mAttack_hit_flag; // +0x71d

    int neck_dir_calc(int neck_no);
};

struct EM_ATCK_DATA {
    unsigned char _pad_0[0x39];
    unsigned char mType;            // +0x39
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[1585];
    unsigned char mTask_rno1;       // +0x631
    unsigned char mTask_rno2;       // +0x632
    unsigned char _pad_633[0x69];
    classOBJ_MODEL *mpCharacter_target; // +0x69c
    unsigned char _pad_6a0[0x4b4];
    EM_ATCK_DATA *mpAtck;           // +0xb54
};

extern int DAT_004e7ce0 __attribute__((section(".data")));
extern "C" void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);
extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" int atck_disable_entry(void *, classEMNPC_EX *, int, int);
extern "C" void atck_disable_time_add(void *, classEMNPC_EX *, int);
extern "C" void thread_mask(classEM_CONTROLLER *, int);
extern "C" void Set_halbert_sandsmoke(classWEAPON *, float *, unsigned short, unsigned int);
extern "C" unsigned int Set_maul_efc(float *);
extern "C" void com_wep_motion_set(classEMNPC_EX *);
extern "C" void com_attack_param_set(classEMNPC_EX *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, classOBJ_MODEL *, int);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
void Human_action_end(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);
void Vu0_make_matrix_Y(float (*m)[4], short angle);

void em00_atck_hammer_normal(classEMNPC_EX * pEm, classEM_CONTROLLER * pCtrl)
{
    classOBJ_MODEL *pObj;
    int type = pCtrl->mpAtck->mType;
    sceVu0FVECTOR pos0 = { 0.0f, 0.0f, 150.0f, 1.0f };
    sceVu0FVECTOR vec;
    sceVu0FMATRIX m;

    pObj = pCtrl->mpCharacter_target;
    if (pEm->mpWeapon == 0) {
        Human_motion_set(pEm, 10, 15, 64);
        Human_action_end(pEm, pCtrl);
        return;
    }
    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->mCondition |= 0x80000000;
        com_attack_param_init(pEm, 1, 10);
        pEm->mpMotion->frame_add_set(2611, 64);
        pEm->mAttack_hit_flag &= 0xcf;
        atck_disable_entry(&DAT_004e7ce0, pEm, 1, 180);
        thread_mask(pCtrl, 0);
        pCtrl->mTask_rno1++;
    case 1:
        pCtrl->mTask_rno1 = 4;
        pCtrl->mTask_rno2 = 0;
        break;
    case 2:
        if (pEm->mpMotion->frame_no_get(0) > 20) {
            pEm->mpMotion->classMOTION_SPLINE::frame_add_set(0, 0);
            pEm->mTimer0 = 15;
            pCtrl->mTask_rno1++;
        }
        break;
    case 3:
        if (--pEm->mTimer0 == 0) {
            pEm->mpMotion->classMOTION_SPLINE::frame_add_set(256, 0);
            pCtrl->mTask_rno1++;
        }
        break;
    case 4:
        if (pCtrl->mTask_rno2 == 0 && pEm->mpMotion->frame_no_get(0) > 60) {
            Set_halbert_sandsmoke(pEm->mpWeapon, pos0, 11, 0x3b4e6c7a);
            pCtrl->mTask_rno2++;
        }
        if (pEm->mpMotion->frame_no_get(0) > 100) {
            if ((type == 0 && (pEm->mAttack_hit_flag & 0xf0)) || type == 2) {
                pEm->mAttack_hit_flag &= 0xcf;
                com_attack_param_init(pEm, 1, 11);
                pEm->mpMotion->frame_add_set(2612, 64);
                atck_disable_time_add(&DAT_004e7ce0, pEm, 60);
            }
            pCtrl->mTask_rno1++;
        }
        break;
    case 5:
        if (pEm->mpMotion->frame_no_get(0) == 44) {
            unsigned char *pId = &pEm->mRes_id;
            unsigned char *pGrp = &pEm->mRes_group;
            Vu0_make_matrix_Y(m, pEm->neck_dir_calc(DAT_00432c40[*pGrp][*pId]->wep_jnt));
            sceVu0ApplyMatrix(vec, m, pos0);
            sceVu0AddVector(vec, vec, pEm->mpMtx[DAT_00432c40[*pGrp][*pId]->wep_jnt][3]);
            Set_maul_efc(vec);
            se_call_setid_com(0x2e000600, (unsigned int)pEm->mpWeapon, pEm->mpWeapon->mGroup,
                              pEm->mpWeapon->mId, pEm->mpWeapon->mPos, 0, 0, 0);
        }
        if (pEm->mpMotion->end_check(0)) {
            com_wep_motion_set(pEm);
            pEm->mpMotion->classMOTION_SPLINE::frame_add_set(0, 0);
            Human_action_end(pEm, pCtrl);
        }
        break;
    }
    com_attack_param_set(pEm);
    if (pObj) {
        em_com_attack_horming(pEm, pObj, 64);
    }
}

#endif
