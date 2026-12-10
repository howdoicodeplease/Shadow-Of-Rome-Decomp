// Recovered from em00.cpp: em20_atck_hammer_upper at 0x19d4c0, 564 bytes.

#ifndef RECOVERED_EM20_ATCK_HAMMER_UPPER_CPP
#define RECOVERED_EM20_ATCK_HAMMER_UPPER_CPP

// Recovered from em00.cpp: em20_atck_hammer_upper at 0x19d4c0, 564 bytes.
// Enemy 20 hammer upswing. Without a weapon it falls back to a plain motion
// and ends the action. Step 0 starts the attack motion and registers the
// attack. Then, at frame 60, it sets off the maul effect 150 units in front
// of the weapon joint, facing the way the neck points, and once the motion
// ends it restores the weapon motion and ends the action. Every frame
// updates the attack parameters and homes in on the target.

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
    unsigned char _pad_220[0x2fc];
    classWEAPON *mpWeapon;          // +0x51c

    int neck_dir_calc(int neck_no);
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[1585];
    unsigned char mTask_rno1;       // +0x631
    unsigned char _pad_632[0x6a];
    classOBJ_MODEL *mpCharacter_target; // +0x69c
};

extern int DAT_004e7ce0 __attribute__((section(".data")));
extern "C" void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);
extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" int atck_disable_entry(void *, classEMNPC_EX *, int, int);
extern "C" void thread_mask(classEM_CONTROLLER *, int);
extern "C" unsigned int Set_maul_efc(float *);
extern "C" void com_wep_motion_set(classEMNPC_EX *);
extern "C" void com_attack_param_set(classEMNPC_EX *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, classOBJ_MODEL *, int);
void Human_action_end(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);
void Vu0_make_matrix_Y(float (*m)[4], short angle);

void em20_atck_hammer_upper(classEMNPC_EX * pEm, classEM_CONTROLLER * pCtrl)
{
    sceVu0FVECTOR pos0 = { 0.0f, 0.0f, 150.0f, 1.0f };
    sceVu0FVECTOR vec;
    sceVu0FMATRIX m;

    if (pEm->mpWeapon == 0) {
        Human_motion_set(pEm, 10, 15, 64);
        Human_action_end(pEm, pCtrl);
        return;
    }
    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->mCondition |= 0x80000000;
        com_attack_param_init(pEm, 1, 13);
        com_wep_ex_motion_set(pEm, -1, 0);
        pEm->mpMotion->frame_add_set(2613, 64);
        atck_disable_entry(&DAT_004e7ce0, pEm, 1, 180);
        thread_mask(pCtrl, 0);
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion->frame_no_get(0) == 60) {
            unsigned char *pId = &pEm->mRes_id;
            unsigned char *pGrp = &pEm->mRes_group;
            Vu0_make_matrix_Y(m, pEm->neck_dir_calc(DAT_00432c40[*pGrp][*pId]->wep_jnt));
            sceVu0ApplyMatrix(vec, m, pos0);
            sceVu0AddVector(vec, vec, pEm->mpMtx[DAT_00432c40[*pGrp][*pId]->wep_jnt][3]);
            Set_maul_efc(vec);
        }
        if (pEm->mpMotion->end_check(0)) {
            com_wep_motion_set(pEm);
            pEm->mpMotion->classMOTION_SPLINE::frame_add_set(0, 0);
            Human_action_end(pEm, pCtrl);
        }
        break;
    }
    com_attack_param_set(pEm);
    em_com_attack_horming(pEm, pCtrl->mpCharacter_target, 64);
}

#endif
