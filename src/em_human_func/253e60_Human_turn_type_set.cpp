// Recovered from em_human_func.cpp: Human_turn_type_set at 0x253e60, 308 bytes.
// small thread: Human_turn_type_set

#ifndef RECOVERED_HUMAN_TURN_TYPE_SET_CPP
#define RECOVERED_HUMAN_TURN_TYPE_SET_CPP

// Human_turn_type_set  0x253e60  (308 bytes)
// Pick the NPC's turning motion from the controller's turn type.

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x4c9];
    signed char mGuard_flag; // +0x4c9
};

struct EM_MOVE_INFO {
    unsigned char _pad_0[0x24];
    unsigned char mTurn_type; // +0x24
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0xb54];
    EM_MOVE_INFO *mpInfo; // +0xb54
};

void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);

void Human_turn_type_set(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    pEm->mGuard_flag = 0;
    switch (pCtrl->mpInfo->mTurn_type) {
    case 0:
        Human_motion_set(pEm, 1, 10, 80);
        break;
    case 1:
        Human_motion_set(pEm, 5, 10, 80);
        break;
    case 2:
        Human_motion_set(pEm, 1, 10, 16);
        break;
    case 3:
        Human_motion_set(pEm, 5, 10, 16);
        break;
    case 4:
        Human_motion_set(pEm, 9, 5, 16);
        break;
    case 5:
        Human_motion_set(pEm, 8, 5, 16);
        break;
    case 6:
        Human_motion_set(pEm, 11, 10, 80);
        break;
    case 7:
        Human_motion_set(pEm, 11, 10, 16);
        break;
    case 8:
        Human_motion_set(pEm, 2, 10, 80);
        break;
    case 9:
        Human_motion_set(pEm, 12, 10, 80);
        break;
    }
}

#endif
