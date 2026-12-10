// Recovered from c_em_controller.cpp: coded_func0e at 0x231f10, 304 bytes.
// small thread: coded_func0e

#ifndef RECOVERED_CODED_FUNC0E_CPP
#define RECOVERED_CODED_FUNC0E_CPP

// coded_func0e  0x231f10  (304 bytes)  from em_controller.cpp
// Script op 0x0e: take the team's sub fighter (group 1: colosseum sub 1,
// group 2: sub 0) as target 0 (arg0 = 1) or target 1 (arg0 = 0x100)
// and set/lock that target bit.

class classCHARACTER;
class classWORK_CORE;

class classCOLOSSEUM {
public:
    classCHARACTER *team_battle_sub_get(int no);
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x640];
    classWORK_CORE *mpCtrl_env_class; // +0x640
    unsigned char _pad_644[0x659 - 0x644];
    signed char mCharacter_target_sight_flag; // +0x659
    unsigned char _pad_65a[0x680 - 0x65a];
    short mTarget_lost_time; // +0x680
    short mTarget_lost_check_timer; // +0x682
    unsigned char _pad_684[0x69c - 0x684];
    classCHARACTER *mpTarget[2]; // +0x69c
    unsigned char _pad_6a4[0x704 - 0x6a4];
    unsigned short mTarget_set_flag; // +0x704
    unsigned char _pad_706[2];
    unsigned short mTarget_lock_flag; // +0x708
};

extern classCOLOSSEUM DAT_0055f830;

unsigned int Emc_env_char_group_get(classWORK_CORE *);

int coded_func0e(classEM_CONTROLLER *pCtrl, int arg0, int, int, int)
{
    classCHARACTER *pSub = 0;

    switch (Emc_env_char_group_get(pCtrl->mpCtrl_env_class)) {
    case 1:
        pSub = DAT_0055f830.team_battle_sub_get(1);
        break;
    case 2:
        pSub = DAT_0055f830.team_battle_sub_get(0);
        break;
    }
    if (pSub) {
        switch (arg0) {
        case 0:
            return 1;
        case 1:
            pCtrl->mpTarget[0] = pSub;
            break;
        case 0x100:
            pCtrl->mpTarget[1] = pSub;
            break;
        default:
            return 0;
        }
        pCtrl->mTarget_set_flag |= arg0;
        pCtrl->mTarget_lock_flag |= arg0;
        if (pCtrl->mTarget_lock_flag & 1) {
            pCtrl->mTarget_lost_check_timer = pCtrl->mTarget_lost_time;
            pCtrl->mCharacter_target_sight_flag = 1;
        }
        return 1;
    }
    return 0;
}

#endif
