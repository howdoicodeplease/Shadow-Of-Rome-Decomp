// Recovered from ctrl33.cpp: ctrl33_move_main at 0x3e8790, 192 bytes.
// big10 clean C

// Recovered from ctrl33.cpp: ctrl33_move_main at 0x3e8790.
// When the player is more than 300 units away in height from the tracked
// model (and is not in condition 0x4000000 or flag 8), sets the area event
// flag once.

#ifndef RECOVERED_CTRL33_MOVE_MAIN_CPP
#define RECOVERED_CTRL33_MOVE_MAIN_CPP

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x94];
    float mPos_y;                   // +0x94
};

class classPLAYER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[8];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0x94 - 0x38];
    float mPos_y;                   // +0x94
};

class classCTRL {
public:
    unsigned char _pad_0[0x3b0];
    classOBJ_MODEL *mpModel;        // +0x3b0
};

extern classPLAYER *DAT_004e6e60;
extern unsigned int DAT_005233a4;
extern unsigned char DAT_0052323f;

void ctrl33_move_main(classCTRL *pCtrl)
{
    classPLAYER *pPl = DAT_004e6e60;
    unsigned char result;
    float dy;

    if (pCtrl->mpModel == 0) {
        return;
    }
    if (DAT_005233a4 & 0x4000) {
        return;
    }
    dy = pPl->mPos_y - pCtrl->mpModel->mPos_y;
    if (dy < 0.0f) {
        dy = -dy;
    }
    result = 0;
    if (!(pPl->mCondition & 0x4000000) && dy > 300.0f) {
        result = 1;
    }
    if (pPl->mCondition2 & 8) {
        result = 0;
    }
    if (result) {
        DAT_005233a4 |= 0x4000;
        DAT_0052323f = 1;
    }
}

#endif
