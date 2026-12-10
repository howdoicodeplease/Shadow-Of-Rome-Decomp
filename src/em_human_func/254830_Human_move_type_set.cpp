// Recovered from em_human_func.cpp: Human_move_type_set at 0x254830, 300 bytes.
// small thread: Human_move_type_set

#ifndef RECOVERED_HUMAN_MOVE_TYPE_SET_CPP
#define RECOVERED_HUMAN_MOVE_TYPE_SET_CPP

// Human_move_type_set  0x254830  (300 bytes)
// Pick the NPC's movement motion from the controller's move type.

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x4c9];
    signed char mGuard_flag; // +0x4c9
};

struct EM_MOVE_INFO {
    unsigned char _pad_0[0x14];
    unsigned char mMove_type; // +0x14
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0xb54];
    EM_MOVE_INFO *mpInfo; // +0xb54
    unsigned char _pad_b58[0xb8c - 0xb58];
    short mTask_move_adj_dir; // +0xb8c
};

void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);

void Human_move_type_set(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    pEm->mGuard_flag = 0;
    pCtrl->mTask_move_adj_dir = 0;
    switch (pCtrl->mpInfo->mMove_type) {
    case 0:
        Human_motion_set(pEm, 1, 10, 80);
        break;
    case 1:
        Human_motion_set(pEm, 5, 10, 80);
        break;
    case 2:
        Human_motion_set(pEm, 11, 10, 80);
        break;
    case 9:
        pCtrl->mTask_move_adj_dir = 0x800;
    case 3:
        Human_motion_set(pEm, 12, 10, 80);
        break;
    case 10:
        pCtrl->mTask_move_adj_dir = 0x800;
    case 4:
        Human_motion_set(pEm, 2, 10, 80);
        break;
    case 5:
        Human_motion_set(pEm, 25, 10, 80);
        break;
    case 6:
        Human_motion_set(pEm, 26, 10, 80);
        break;
    case 7:
        Human_motion_set(pEm, 27, 10, 80);
        break;
    case 8:
        Human_motion_set(pEm, 28, 10, 80);
        break;
    }
}

#endif
