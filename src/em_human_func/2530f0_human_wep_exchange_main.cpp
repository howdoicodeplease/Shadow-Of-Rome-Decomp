// Recovered from em_human_func.cpp: human_wep_exchange_main at 0x2530f0, 712 bytes.
// small clean C

// human_wep_exchange_main  0x2530f0  (712 bytes)
// Weapon exchange action for human enemies. Without a weapon in hand it
// ends at once. Step 0 picks the put-away motion from the held weapon's
// grip type (two-handed, right, left or both, with shield and spare weapon
// cases) and arms the 1800-frame weapon timer, or ends when no exchange is
// needed. Step 1 then plays the take motion chosen by the controller, and
// step 2 ends the action when it finishes.

#ifndef RECOVERED_HUMAN_WEP_EXCHANGE_MAIN_CPP
#define RECOVERED_HUMAN_WEP_EXCHANGE_MAIN_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void set(unsigned int no, int blend);
};

class classWEAPON {
public:
    char pad0[0x4e8];
    unsigned long mWep_attr;        // +0x4e8
};

class classEM_CONTROLLER {
public:
    char pad0[0x632];
    unsigned char mRno2;            // +0x632
    unsigned char mRno3;            // +0x633
};

class classCHARACTER {
public:
    char pad0[0x20];
    unsigned long mAttr;            // +0x20
    char pad28[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    char pad220[0x51c - 0x220];
    classWEAPON *mpWep_r;           // +0x51c
    classWEAPON *mpWep_l;           // +0x520
    classWEAPON *mpShield;          // +0x524
    classWEAPON *mpWep_back;        // +0x528
    char pad52c[0x544 - 0x52c];
    classWEAPON *mpWep_both;        // +0x544
    char pad548[0x550 - 0x548];
    classWEAPON *mpWep_hand;        // +0x550
    char pad554[0x7c0 - 0x554];
    short mWep_timer;               // +0x7c0
    void com_attack_init(int, int, int);
    int com_attack_move();
};

class classEMNPC_EX : public classCHARACTER {
};

int human_wep_exchange_main(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    int action_end_flag;
    classWEAPON *pWep;

    action_end_flag = 0;
    pEm->mAttr |= 0x2000000000001UL;
    pWep = pEm->mpWep_hand;
    if (!pWep)
        return 1;
    switch (pCtrl->mRno2) {
    case 0:
        if (!pWep) {
            action_end_flag = 1;
            break;
        }
        if (pWep->mWep_attr & 0x40) {
            pEm->com_attack_init(32, 10, 0);
            if (pEm->mpWep_both)
                pEm->mWep_timer = 1800;
            pCtrl->mRno2 = 2;
            break;
        }
        switch (pWep->mWep_attr & 3) {
        case 1:
            pEm->com_attack_init(32, 0, 0);
            if (pEm->mpWep_r)
                pEm->mWep_timer = 1800;
            pCtrl->mRno2 = 2;
            break;
        case 2:
            if (pEm->mpWep_l)
                pEm->mWep_timer = 1800;
            if (pWep->mWep_attr & 0x40000000) {
                pEm->com_attack_init(32, 1, 0);
                pCtrl->mRno2 = 2;
                break;
            }
            if (!pEm->mpWep_r || !(pEm->mpWep_r->mWep_attr & 2)) {
                pEm->com_attack_init(32, 1, 0);
                pCtrl->mRno2 = 2;
                break;
            }
            if (!pEm->mpShield && (!pEm->mpWep_back || !(pWep->mWep_attr & 0x20000000))) {
                pEm->com_attack_init(32, 0, 0);
                pCtrl->mRno2 = 2;
                break;
            }
            action_end_flag = 1;
            break;
        case 3:
            if (pEm->mpWep_r)
                pEm->mWep_timer = 1800;
            if (!pEm->mpShield) {
                pEm->com_attack_init(32, 0, 0);
                pCtrl->mRno2 = 2;
            }
            break;
        default:
            action_end_flag = 1;
            break;
        }
        break;
    case 1:
        if (pEm->com_attack_move()) {
            pEm->com_attack_init(32, pCtrl->mRno3, 0);
            pCtrl->mRno2++;
        }
        break;
    case 2:
        if (pEm->com_attack_move()) {
            pEm->mpMotion->set(0xa00, 64);
            action_end_flag = 1;
            pCtrl->mRno2++;
        }
        break;
    case 3:
        break;
    }
    return action_end_flag;
}

#endif
