// Recovered from c_credit_task.cpp: work_move00 at 0x3f7c70, 504 bytes.
// Fable clean C

// classCREDIT_TASK::work_move00 at 0x3f7c70, 496 bytes.

#ifndef RECOVERED_WORK_MOVE00_CPP
#define RECOVERED_WORK_MOVE00_CPP

#include "include/vu0.h"

class classANM_SPR {
public:
    int get_spr_gp_size(int *, unsigned int, unsigned int, int);
};

class classMESSAGE {
public:
    int get_print_size(int *, unsigned short, unsigned char, unsigned int);
};

struct CREDIT_POS {
    short x;                        // +0x0
    short y;                        // +0x2
    short time;                     // +0x4
    short pad;                      // +0x6
};

struct CREDIT_DATA {
    unsigned char _pad_0[2];
    unsigned short mId;             // +0x2
    signed char mType;              // +0x4
    signed char mPos_no;            // +0x5
};

struct _CREDIT_WORK {
    signed char mUse;               // +0x00
    unsigned char mStep;            // +0x01
    unsigned char _pad_2;
    unsigned char mAlpha;           // +0x03
    short mX;                       // +0x04
    short mY;                       // +0x06
    short mOfs_x;                   // +0x08
    short mOfs_y;                   // +0x0a
    int mTimer;                     // +0x0c
    CREDIT_DATA *pData;             // +0x10
};

class classCREDIT_TASK {
public:
    unsigned char _pad_0[0x28c];
    classANM_SPR *mpSpr;            // +0x28c
    void work_move00(_CREDIT_WORK *pCw);
};

extern classMESSAGE DAT_004f0830;
extern unsigned char DAT_00551402;
extern unsigned char DAT_00551404;
extern unsigned char DAT_0055140f;
extern CREDIT_POS DAT_00494480[];

static inline void print_size(int *size, unsigned short id, unsigned char list_no)
{
    DAT_004f0830.get_print_size(size, id, list_no, (DAT_00551404 != 1 ? 0x99 : 0x88) | 0x2000e00);
}

void classCREDIT_TASK::work_move00(_CREDIT_WORK *pCw)
{
    unsigned char list_no;
    sceVu0IVECTOR size;

    switch (pCw->mStep) {
    case 0:
        pCw->mStep++;
        if ((pCw->pData->mType & 0xf) == 0) {
            list_no = DAT_0055140f ? 4 : 1;
        } else if ((pCw->pData->mType & 0xf) == 1) {
            list_no = DAT_0055140f ? 7 : 6;
        } else {
            list_no = 255;
        }
        if (list_no != 255) {
            print_size(size, pCw->pData->mId, list_no);
            pCw->mAlpha = 72;
        } else {
            mpSpr->get_spr_gp_size(size, (short)pCw->pData->mId, 0, -1);
            pCw->mAlpha = 104;
        }
        pCw->mOfs_x = (DAT_00494480[pCw->pData->mPos_no].x - 256) << 3;
        pCw->mOfs_y = (DAT_00494480[pCw->pData->mPos_no].y - 224) << 3;
        pCw->mOfs_y += (short)(((size[3] >> 1) + 1) << 3);
        pCw->mX = pCw->mOfs_x + 2048;
        pCw->mY = pCw->mOfs_y + 3584;
    case 1:
        pCw->mY -= (short)(DAT_00551402 == 2 ? 5 : 4);
        if (pCw->mY < -pCw->mOfs_y) {
            if (pCw->mUse) {
                pCw->mUse = 0;
            }
        }
        break;
    }
}

#endif
