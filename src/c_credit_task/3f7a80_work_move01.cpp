// Recovered from c_credit_task.cpp: work_move01 at 0x3f7a80, 488 bytes.
// big10 clean C

// Recovered from c_credit_task.cpp: classCREDIT_TASK::work_move01 at
// 0x3f7a80. Steps one credit line: place it from its table entry, fade it
// in, hold it for the entry's time (5/6 of it on 50 Hz), fade it out and
// free the work. The fade times are 25 frames on 50 Hz, 30 otherwise.

#ifndef RECOVERED_WORK_MOVE01_CPP
#define RECOVERED_WORK_MOVE01_CPP

#include "include/vu0.h"

struct CREDIT_POS {
    short x;                        // +0x0
    short y;                        // +0x2
    short time;                     // +0x4
    short pad;                      // +0x6
};

struct CREDIT_DATA {
    unsigned char _pad_0[5];
    signed char mPos_no;            // +0x5
};

struct _CREDIT_WORK {
    signed char mUse;               // +0x00
    unsigned char mStep;            // +0x01
    unsigned char _pad_2;
    unsigned char mAlpha;           // +0x03
    short mX;                       // +0x04
    short mY;                       // +0x06
    unsigned char _pad_8[4];
    int mTimer;                     // +0x0c
    CREDIT_DATA *pData;             // +0x10
};

class classCREDIT_TASK {
public:
    void work_move01(_CREDIT_WORK *pCw);
};

extern unsigned char DAT_00551402;
extern CREDIT_POS DAT_00494480[];

void classCREDIT_TASK::work_move01(_CREDIT_WORK *pCw)
{
    switch (pCw->mStep) {
    case 0:
        pCw->mStep++;
        pCw->mTimer = DAT_00551402 == 2 ? 25 : 30;
        pCw->mAlpha = 0;
        pCw->mX = DAT_00494480[pCw->pData->mPos_no].x << 3;
        pCw->mY = DAT_00494480[pCw->pData->mPos_no].y << 3;
        break;
    case 1:
        pCw->mTimer--;
        if (pCw->mAlpha < 128) {
            pCw->mAlpha += 3;
        }
        if (pCw->mTimer <= 0) {
            pCw->mStep++;
            pCw->mTimer = DAT_00551402 == 2 ? DAT_00494480[pCw->pData->mPos_no].time * 5 / 6
                                            : DAT_00494480[pCw->pData->mPos_no].time;
        }
        break;
    case 2:
        pCw->mTimer--;
        if (pCw->mTimer <= 0) {
            pCw->mStep++;
            pCw->mTimer = DAT_00551402 == 2 ? 25 : 30;
        }
        break;
    case 3:
        pCw->mTimer--;
        if (pCw->mAlpha) {
            pCw->mAlpha -= 3;
        }
        if (pCw->mTimer <= 0) {
            if (pCw->mUse) {
                pCw->mUse = 0;
            }
        }
        break;
    }
}

#endif
