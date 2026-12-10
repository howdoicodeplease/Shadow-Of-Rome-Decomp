// Recovered from em_human_func.cpp: Human_action_wep_change at 0x2533c0, 496 bytes.
// em human weapon change action

// Recovered from em_human_func.cpp: Human_action_wep_change at 0x2533c0,
// 496 bytes.
// Weapon change action. State 0 plays the stance motion and takes the
// controller's chosen weapon (+0x6a4), or searches for one near by. A chosen
// weapon is dropped when it is too far above or below the body centre or out
// of reach. If the weapon can be equipped and the change is not disabled the
// action moves to state 1, masking the enemy thread and falling straight
// into it; otherwise it ends. State 1 runs the exchange; when that
// finishes it restores the stance motion, unmasks the thread and ends the
// action.

#ifndef RECOVERED_HUMAN_ACTION_WEP_CHANGE_CPP
#define RECOVERED_HUMAN_ACTION_WEP_CHANGE_CPP

class classCHARACTER;
class classEMNPC_CORE;
class classEM_CTRLCODE;

struct WEP_MODEL {
    unsigned char _pad_0[0x34];
    float mGround_y;                // +0x34
};

class classWEAPON {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0xe0 - 0xa0];
    WEP_MODEL *mpModel;             // +0xe0
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x300 - 0xa0];
    float mHeight;                  // +0x300
    unsigned char _pad_304[0x4c9 - 0x304];
    signed char mGuard_flag;        // +0x4c9
    unsigned char _pad_4ca[0x7c0 - 0x4ca];
    short mWep_chg_disable_timer;   // +0x7c0
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;       // +0x631
    unsigned char mTask_rno2;       // +0x632
    unsigned char mTask_rno3;       // +0x633
    unsigned char _pad_634[0x668 - 0x634];
    float mWep_reach;               // +0x668
    unsigned char _pad_66c[0x698 - 0x66c];
    signed char mAction_end_flag;   // +0x698
    unsigned char _pad_699[0x6a4 - 0x699];
    classWEAPON *mpWep_target;      // +0x6a4
};

extern "C" float sqrtf(float);
extern "C" void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);
extern "C" classWEAPON *wait_weapon_search_near(classCHARACTER *, float);
extern "C" int weapon_equip_check(classCHARACTER *, classWEAPON *);
extern "C" int weapon_equip_check_by_parts(classEMNPC_CORE *, classWEAPON *);
extern "C" void thread_mask(classEM_CTRLCODE *, int);
extern "C" int human_wep_exchange_main(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void thread_unmask(classEM_CTRLCODE *, int);

void Human_action_wep_change(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    classWEAPON *pWep;
    float dis_xz;
    float dis_y;

    pEm->mGuard_flag = 0;
    switch (pCtrl->mTask_rno1) {
    case 0:
        Human_motion_set(pEm, 0, 10, 80);
        pWep = pCtrl->mpWep_target;
        if (pWep == 0) {
            pWep = wait_weapon_search_near((classCHARACTER *)pEm, 30.0f + pCtrl->mWep_reach);
        } else {
            dis_xz = sqrtf((pWep->mPos[0] - pEm->mPos[0]) * (pWep->mPos[0] - pEm->mPos[0]) +
                           (pWep->mPos[2] - pEm->mPos[2]) * (pWep->mPos[2] - pEm->mPos[2]));
            dis_y = pEm->mPos[1] + pEm->mHeight / 2.0f - pWep->mpModel->mGround_y;
            if (dis_y > pEm->mHeight / 2.0f + 60.0f || dis_y < -pEm->mHeight / 2.0f - 60.0f ||
                dis_xz > 30.0f + pCtrl->mWep_reach) {
                pWep = 0;
            }
        }
        if (pWep && weapon_equip_check((classCHARACTER *)pEm, pWep) &&
            weapon_equip_check_by_parts((classEMNPC_CORE *)pEm, pWep) &&
            pEm->mWep_chg_disable_timer <= 0) {
            pCtrl->mTask_rno1 = 1;
            pCtrl->mTask_rno2 = 0;
            pCtrl->mTask_rno3 = 0;
        } else {
            pCtrl->mAction_end_flag = 1;
            break;
        }
        thread_mask((classEM_CTRLCODE *)pCtrl, 0);
    case 1:
        if (human_wep_exchange_main(pEm, pCtrl)) {
            Human_motion_set(pEm, 0, 10, 80);
            thread_unmask((classEM_CTRLCODE *)pCtrl, 0);
            pCtrl->mAction_end_flag = 1;
            pCtrl->mTask_rno1 = 2;
        }
        break;
    case 2:
        break;
    }
}

#endif
