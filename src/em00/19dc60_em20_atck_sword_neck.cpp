// Recovered from em00.cpp: em20_atck_sword_neck at 0x19dc60, 644 bytes.
// group3 clean C

#ifndef RECOVERED_EM20_ATCK_SWORD_NECK_CPP
#define RECOVERED_EM20_ATCK_SWORD_NECK_CPP

class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, unsigned int attr);
};

class classEMNPC_EX {
public:
    unsigned char _pad_0;
    unsigned char mGroup;           // +0x1
    unsigned char mId;              // +0x2
    unsigned char _pad_3[29];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x68];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x21c - 0xa0];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x50];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x3a6 - 0x272];
    short m3a6;            // +0x3a6
    unsigned char _pad_3a8[0x51c - 0x3a8];
    void *mpWeapon;                 // +0x51c
    unsigned char _pad_520[0x71d - 0x520];
    unsigned char m71d;             // +0x71d
};

struct EMC_TASK_PARAM {
    unsigned char _pad_0[0x3c];
    unsigned int m3c;               // +0x3c
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[1585];
    unsigned char mTask_rno1;       // +0x631
    unsigned char _pad_632[0x69c - 0x632];
    classOBJ_MODEL *mpCharacter_target; // +0x69c
    unsigned char _pad_6a0[0xb54 - 0x6a0];
    EMC_TASK_PARAM *mpCurrent_param; // +0xb54
};

extern int DAT_004e7ce0;
extern "C" void Human_motion_set__FP13classEMNPC_EXUiUiUi(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);
extern "C" void Human_action_end__FP13classEMNPC_EXP18classEM_CONTROLLER(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" int atck_disable_entry__14classENEMY_MANFP15classEMNPC_COREii(void *, classEMNPC_EX *, int, int);
extern "C" void atck_disable_time_add__14classENEMY_MANFP15classEMNPC_COREi(void *, classEMNPC_EX *, int);
extern "C" void com_attack_param_init__14classCHARACTERFii(classEMNPC_EX *, int, int);
extern "C" void com_attack_param_set__14classCHARACTERFv(classEMNPC_EX *);
extern "C" void com_wep_ex_motion_set__14classCHARACTERFii(classEMNPC_EX *, int, int);
extern "C" void com_wep_motion_set__14classCHARACTERFv(classEMNPC_EX *);
extern "C" void em_com_attack_horming__15classEMNPC_COREFP14classOBJ_MODELi(classEMNPC_EX *, classOBJ_MODEL *, int);
extern "C" void frame_add_set__18classMOTION_SPLINEFiUi(classMOTION_SPLINE *, int, unsigned int);
extern "C" unsigned int frame_no_get__18classMOTION_SPLINEFUi(classMOTION_SPLINE *, unsigned int);
extern "C" void se_call_setid_com__FUiUiUcUcPfUiScUc(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void thread_mask__16classEM_CTRLCODEFi(classEM_CONTROLLER *, int);
#define Human_motion_set Human_motion_set__FP13classEMNPC_EXUiUiUi
#define Human_action_end Human_action_end__FP13classEMNPC_EXP18classEM_CONTROLLER
#define atck_disable_entry atck_disable_entry__14classENEMY_MANFP15classEMNPC_COREii
#define atck_disable_time_add atck_disable_time_add__14classENEMY_MANFP15classEMNPC_COREi
#define com_attack_param_init com_attack_param_init__14classCHARACTERFii
#define com_attack_param_set com_attack_param_set__14classCHARACTERFv
#define com_wep_ex_motion_set com_wep_ex_motion_set__14classCHARACTERFii
#define com_wep_motion_set com_wep_motion_set__14classCHARACTERFv
#define em_com_attack_horming em_com_attack_horming__15classEMNPC_COREFP14classOBJ_MODELi
#define frame_add_set frame_add_set__18classMOTION_SPLINEFiUi
#define frame_no_get frame_no_get__18classMOTION_SPLINEFUi
#define se_call_setid_com se_call_setid_com__FUiUiUcUcPfUiScUc
#define thread_mask thread_mask__16classEM_CTRLCODEFi

void em20_atck_sword_neck(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    if (pEm->mpWeapon == 0) {
        Human_motion_set(pEm, 10, 15, 64);
        Human_action_end(pEm, pCtrl);
        return;
    }
    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->mCondition |= 0x80000000;
        com_attack_param_init(pEm, 1, 17);
        com_wep_ex_motion_set(pEm, -1, 0);
        pEm->mpMotion->set(0xa36, 64);
        atck_disable_entry(&DAT_004e7ce0, pEm, 0, 60);
        pEm->mTimer0 = pCtrl->mpCurrent_param->m3c;
        thread_mask(pCtrl, 0);
        pCtrl->mTask_rno1++;
        pEm->m3a6 &= ~0x100;
    case 1:
        if (frame_no_get(pEm->mpMotion, 0) > 32) {
            if (pEm->m71d & 0xf0) {
                pEm->m71d &= 0xcf;
                com_attack_param_init(pEm, 1, 17);
                if (--pEm->mTimer0) {
                    pEm->mpMotion->set(0xa36, 64);
                    atck_disable_time_add(&DAT_004e7ce0, pEm, 30);
                    if (pEm->mTimer0 == 1) com_attack_param_init(pEm, 1, 17);
                    break;
                }
                pEm->m3a6 |= 0x100;
            }
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
        if (pEm->mpMotion->end_check(0)) {
            com_wep_motion_set(pEm);
            frame_add_set(pEm->mpMotion, 0, 0);
            Human_action_end(pEm, pCtrl);
        }
        if (frame_no_get(pEm->mpMotion, 0) == 65 && (pEm->m3a6 & 0x100))
            se_call_setid_com(0x2200090a, (unsigned int)pEm, pEm->mGroup, pEm->mId, pEm->mPos, 0, 0, 0);
        break;
    }
    com_attack_param_set(pEm);
    em_com_attack_horming(pEm, pCtrl->mpCharacter_target, 64);
}

#endif
