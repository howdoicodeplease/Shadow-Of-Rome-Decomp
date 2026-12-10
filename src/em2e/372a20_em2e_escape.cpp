// Recovered from em2e.cpp: em2e_escape at 0x372a20, 712 bytes.

#ifndef RECOVERED_EM2E_ESCAPE_CPP
#define RECOVERED_EM2E_ESCAPE_CPP

// Recovered from em2e.cpp: em2e_escape at 0x372a20, 712 bytes.
// Enemy 2e runs away to one of three escape points. On entry it picks the
// next or previous point at random and gives itself 300 frames. While
// running it stops (setting its done flag) when time runs out or when it is
// within 100 units of the point, and replays a random run motion each time
// the current one ends. Every frame it turns towards the route position
// leading to the point.

#include "include/vu0.h"

class classWORLD_ROUTE {
public:
    void route_dst_pos_calc(float *pDst, int no, float *pPos, int area, float *pTarget);
};

class classMOTION_SPLINE {
public:
    virtual void f0();
    virtual int f1(int);
    virtual void f2(int, int);
};

class classCHARACTER {
public:
    void com_wep_ex_motion_set(int, int);
};

struct EM2E_POINT {
    float x;
    float z;
};

struct EM2E_FREE {
    unsigned char _pad_0[0x1c];
    unsigned short mTimer;          // +0x1c
    unsigned char _pad_1e[8];
    unsigned char mEscape_no;       // +0x26
    unsigned char _pad_27[0xa];
    unsigned char mAct;             // +0x31
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x17];
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[8];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x68];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x168];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x519];
    unsigned char mAct_end;         // +0x739
    unsigned char _pad_73a[0x266];
    unsigned char mEmnpc_free[0x40]; // +0x9a0
};

extern classWORLD_ROUTE DAT_00526f50;
extern int DAT_004ec270;
extern "C" float sqrtf(float);
int Dir_get(float x0, float z0, float x1, float z1);
void Dir_move(short *pDir, short dir, short spd);

#define RAND() (DAT_004ec270 = ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

void em2e_escape(classEMNPC_EX *pEm)
{
    EM2E_POINT em2e_escape_tbl[3] = {
        {1280.0f, -767.0f},
        {1926.0f, 108.0f},
        {800.0f, 8.0f},
    };
    sceVu0FVECTOR pos = {0.0f, 0.0f, 0.0f, 1.0f};
    sceVu0FVECTOR tpos;
    unsigned short motion;
    EM2E_FREE *pFree;
    float dist;
    int tdir;

    pFree = (EM2E_FREE *)pEm->mEmnpc_free;
    pFree->mAct = 6;
    switch (pEm->mRno3) {
    case 0:
        pEm->mCondition |= 0x40;
        ((classCHARACTER *)pEm)->com_wep_ex_motion_set(4, 111);
        pEm->mpMotion->f2(2576, 64);
        if (RAND() & 1) {
            if (pFree->mEscape_no < 2) {
                pFree->mEscape_no++;
            } else {
                pFree->mEscape_no = 0;
            }
        } else {
            if (pFree->mEscape_no > 0) {
                pFree->mEscape_no--;
            } else {
                pFree->mEscape_no = 2;
            }
        }
        pFree->mTimer = 300;
        pEm->mRno3++;
    case 1:
        if (pFree->mTimer > 0) {
            pFree->mTimer--;
        } else {
            pEm->mAct_end = 1;
            return;
        }
        dist = sqrtf((pEm->mPos[0] - em2e_escape_tbl[pFree->mEscape_no].x) * (pEm->mPos[0] - em2e_escape_tbl[pFree->mEscape_no].x)
                     + (pEm->mPos[2] - em2e_escape_tbl[pFree->mEscape_no].z) * (pEm->mPos[2] - em2e_escape_tbl[pFree->mEscape_no].z));
        if (dist < 100.0f) {
            pEm->mAct_end = 1;
        }
        if (pEm->mpMotion->f1(0)) {
            ((classCHARACTER *)pEm)->com_wep_ex_motion_set(4, 111);
            if (RAND() & 3) {
                motion = 16;
            } else {
                motion = 17;
            }
            pEm->mpMotion->f2(motion | 0xa00, 64);
        }
        break;
    }
    tpos[0] = em2e_escape_tbl[pFree->mEscape_no].x;
    tpos[1] = pEm->mPos[1];
    tpos[2] = em2e_escape_tbl[pFree->mEscape_no].z;
    DAT_00526f50.route_dst_pos_calc(pos, -1, pEm->mPos, -1, tpos);
    tdir = Dir_get(pEm->mPos[0], pEm->mPos[2], tpos[0], tpos[2]);
    Dir_move(&pEm->mDir_y, tdir, 40);
}

#endif
