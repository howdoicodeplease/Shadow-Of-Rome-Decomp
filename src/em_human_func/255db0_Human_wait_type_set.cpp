// Recovered from em_human_func.cpp: Human_wait_type_set at 0x255db0, 372 bytes.
// small thread clean C

#ifndef RECOVERED_HUMAN_WAIT_TYPE_SET_CPP
#define RECOVERED_HUMAN_WAIT_TYPE_SET_CPP

// Human_wait_type_set  0x255db0  (372 bytes)  from em_human_func.cpp
// Picks the human enemy's wait motion from the controller's wait type (low
// 7 bits; bit 7 drops the speed attribute 0x40).  Type 2 guards with a
// usable arm when not already guarding.

struct EM_MOVE_INFO {
    unsigned char mWait_type;       // +0x0
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0xb54];
    EM_MOVE_INFO *mpInfo;           // +0xb54
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x4c9];
    signed char mGuard_flag;        // +0x4c9
    signed char m4ca;               // +0x4ca
    int guard_flag_get(void);
};

class classEMNPC_CORE : public classCHARACTER {
public:
    int arm_enable_check(int no);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);

void Human_wait_type_set(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    int spd_attr;

    pEm->mGuard_flag = 0;
    spd_attr = 64;
    if (pCtrl->mpInfo->mWait_type & 0x80)
        spd_attr = 0;
    switch (pCtrl->mpInfo->mWait_type & 0x7f) {
    case 0:
        Human_motion_set(pEm, 0, 10, 80);
        break;
    case 1:
        Human_motion_set(pEm, 10, 10, spd_attr | 16);
        break;
    case 2:
        if (pEm->m4ca == 0 && (pEm->arm_enable_check(0) || pEm->arm_enable_check(1))) {
            pEm->mGuard_flag = pEm->guard_flag_get();
            Human_motion_set(pEm, 15, 10, spd_attr | 16);
        } else {
            Human_motion_set(pEm, 10, 10, spd_attr | 16);
        }
        break;
    case 3:
        Human_motion_set(pEm, 22, 10, spd_attr | 16);
        break;
    case 4:
        Human_motion_set(pEm, 23, 10, spd_attr | 16);
        break;
    }
}

#endif
