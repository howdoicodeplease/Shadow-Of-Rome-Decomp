// Recovered from em01.cpp: Em01_action_bow_wait at 0x1ae900, 1376 bytes.
// group3 clean C

#ifndef RECOVERED_EM01_ACTION_BOW_WAIT_CPP
#define RECOVERED_EM01_ACTION_BOW_WAIT_CPP

// Em01_action_bow_wait at 0x1ae900, 1376 bytes (em01.cpp).
// em01 waiting with a bow: walks to the task's destination if the bow is
// not ready, draws the bow (or picks the aim motion for the arrow state),
// then keeps the aim following the target, playing the left or right aim
// motion by the aim direction. Counts the frames spent aiming at an
// attacking or guarding target.

class classOBJ_MODEL;
class classWEAPON;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(int mot, int blend);
};

struct EM_TASK {
    char pad0[2];
    unsigned char m2;               // +0x02
    char pad3[5];
    int m8;                         // +0x08
    int mc;                         // +0x0c
    int m10;                        // +0x10
    char pad14[0x48 - 0x14];
    signed char m48;                // +0x48
};

class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char m631;             // +0x631
    char pad632;
    unsigned char m633;             // +0x633
    char pad634[0x69c - 0x634];
    classOBJ_MODEL *m69c;           // +0x69c
    char pad6a0[0x812 - 0x6a0];
    unsigned char m812;             // +0x812
    char pad813[0xb54 - 0x813];
    EM_TASK *mb54;                  // +0xb54
    char padb58[0xb70 - 0xb58];
    short mb70;                     // +0xb70
    char padb72[0xba6 - 0xb72];
    short mba6;                     // +0xba6
};

class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long long m20;         // +0x20
    char pad28[0x90 - 0x28];
    float m90;                      // +0x90
    float m94;
    float m98;                      // +0x98
    char pad9c[0xb2 - 0x9c];
    short mb2;                      // +0xb2
    char padb4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    char pad220[0x4ca - 0x220];
    signed char m4ca;               // +0x4ca
    char pad4cb;
    signed char m4cc;               // +0x4cc
    char pad4cd[0x50c - 0x4cd];
    short m50c;                     // +0x50c
    char pad50e[0x520 - 0x50e];
    classWEAPON *m520;              // +0x520
    char pad524[0x6e8 - 0x524];
    unsigned int m6e8;              // +0x6e8
};

extern "C" {
int Dir_ck__Fsss(short, short, short);
int Dir_get__Fffff(float, float, float, float);
int Dir_move__FPsss(short *, short, short);
int Dir_value_get__Fi(int);
void Human_motion_set__FP13classEMNPC_EXUiUiUi(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);
void Human_wait_lockon_bow__FP13classEMNPC_EXP18classEM_CONTROLLER(classEMNPC_EX *, classEM_CONTROLLER *);
int Human_wep_action_move__FP13classEMNPC_EXP18classEM_CONTROLLER(classEMNPC_EX *, classEM_CONTROLLER *);
void Human_wep_back_init__FP13classEMNPC_EXP18classEM_CONTROLLERi(classEMNPC_EX *, classEM_CONTROLLER *, int);
void com_motion_rate_set__14classCHARACTERFfUi(classEMNPC_EX *, float, unsigned int);
int com_task_dst_pos_calc__18classEM_CONTROLLERFPf(classEM_CONTROLLER *, float *);
void com_task_dst_set__18classEM_CONTROLLERFiiiii(classEM_CONTROLLER *, int, int, int, int, int);
int com_wep_ex_motion_calc__14classCHARACTERFi(classEMNPC_EX *, int);
void com_wep_ex_motion_set__14classCHARACTERFii(classEMNPC_EX *, int, int);
void com_wep_motion_set__14classCHARACTERFv(classEMNPC_EX *);
void frame_add_set__18classMOTION_SPLINEFiUi(classMOTION_SPLINE *, int, unsigned int);
unsigned int frame_no_get__18classMOTION_SPLINEFUi(classMOTION_SPLINE *, unsigned int);
unsigned char motion_no_get__18classMOTION_SPLINEFUi(classMOTION_SPLINE *, unsigned int);
void weapon_throw_dir_set__14classCHARACTERFP14classOBJ_MODELP11classWEAPONi(classEMNPC_EX *, classOBJ_MODEL *, classWEAPON *, int);
}

#define ABS(x) (((x) < 0) ? -(x) : (x))

void Em01_action_bow_wait(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    EM_TASK *pTask = pCtrl->mb54;
    classOBJ_MODEL *pTarget = pCtrl->m69c;
    int mot;
    int sub;
    float pos[4];

    pCtrl->m812 = 1;
    if (pTask != 0) {
        switch (pTask->m48) {
        case 2:
        case 3:
            if (pEm->m4cc < 3) {
                pCtrl->mb70++;
            }
            break;
        }
    }
    switch (pCtrl->m631) {
    case 0:
        com_task_dst_set__18classEM_CONTROLLERFiiiii(pCtrl, pTask->m2, pTask->m8, pTask->mc, pTask->m10, 0);
        if ((pEm->m6e8 & 3) != 3) {
            Human_motion_set__FP13classEMNPC_EXUiUiUi(pEm, 10, 10, 80);
            pCtrl->m631 = 10;
            pCtrl->m633 = 0;
            break;
        }
        if (pEm->m4cc < 2) {
            Human_wep_back_init__FP13classEMNPC_EXP18classEM_CONTROLLERi(pEm, pCtrl, 4);
            Human_wep_action_move__FP13classEMNPC_EXP18classEM_CONTROLLER(pEm, pCtrl);
            pCtrl->m631 = 2;
            break;
        }
        switch (pEm->m4cc) {
        case 1:
            mot = 238;
            break;
        case 2:
            mot = motion_no_get__18classMOTION_SPLINEFUi(pEm->mpMotion, 0);
            if (mot != 238) {
                mot = 248;
            } else {
                frame_add_set__18classMOTION_SPLINEFiUi(pEm->mpMotion, 256, 0);
            }
            break;
        case 3:
            mot = 245;
            break;
        default:
            if (pEm->m4ca != 0) {
                mot = 195;
            } else {
                mot = 48;
            }
            break;
        }
        com_wep_motion_set__14classCHARACTERFv(pEm);
        com_wep_ex_motion_set__14classCHARACTERFii(pEm, com_wep_ex_motion_calc__14classCHARACTERFi(pEm, 0), 0);
        pEm->mpMotion->set(mot | 0xa00, 16);
        pCtrl->m631++;
    case 1:
        if (pEm->m4cc > 0) {
            if (pTarget != 0) {
                weapon_throw_dir_set__14classCHARACTERFP14classOBJ_MODELP11classWEAPONi(pEm, pTarget, pEm->m520, 32);
            }
            if (pEm->m4cc != 3 && pEm->mpMotion->end_check(0)) {
                mot = 245;
                pEm->m4cc = 3;
            } else {
                mot = motion_no_get__18classMOTION_SPLINEFUi(pEm->mpMotion, 0);
            }
            switch (mot) {
            case 238:
                if (pEm->m50c < 2048) {
                    sub = 239;
                } else {
                    sub = 240;
                }
                break;
            case 248:
                if (pEm->m50c < 2048) {
                    sub = 249;
                } else {
                    sub = 250;
                }
                break;
            case 245:
                if (pEm->m50c < 2048) {
                    sub = 251;
                } else {
                    sub = 252;
                }
                break;
            }
            com_wep_ex_motion_set__14classCHARACTERFii(pEm, com_wep_ex_motion_calc__14classCHARACTERFi(pEm, 0), 0);
            pEm->mpMotion->set(mot, 16);
            pEm->mpMotion->set(sub | (frame_no_get__18classMOTION_SPLINEFUi(pEm->mpMotion, 0) << 16), 2);
            com_motion_rate_set__14classCHARACTERFfUi(pEm, (float)ABS(Dir_value_get__Fi(pEm->m50c)) / 512.0f, 2);
        }
        break;
    case 2:
        if (Human_wep_action_move__FP13classEMNPC_EXP18classEM_CONTROLLER(pEm, pCtrl)) {
            pCtrl->m631 = 0;
        }
        break;
    case 10:
        switch (com_task_dst_pos_calc__18classEM_CONTROLLERFPf(pCtrl, pos)) {
        default:
            return;
        case 1:
            break;
        }
        switch (pCtrl->m633) {
        case 0:
            Human_motion_set__FP13classEMNPC_EXUiUiUi(pEm, 10, 10, 80);
            pCtrl->m633++;
        case 1:
            if (Dir_ck__Fsss(pEm->mb2, Dir_get__Fffff(pEm->m90, pEm->m98, pos[0], pos[2]), 512)) {
                pCtrl->m633 = 2;
            }
            break;
        case 2:
            Human_motion_set__FP13classEMNPC_EXUiUiUi(pEm, 11, 10, 0);
            pCtrl->m633++;
        case 3:
            if (Dir_move__FPsss(&pEm->mb2, Dir_get__Fffff(pEm->m90, pEm->m98, pos[0], pos[2]), pCtrl->mba6) == 0) {
                pCtrl->m633 = 0;
            }
            break;
        }
        break;
    }
    Human_wait_lockon_bow__FP13classEMNPC_EXP18classEM_CONTROLLER(pEm, pCtrl);
    pEm->m20 |= 0x4000001;
}

#endif
