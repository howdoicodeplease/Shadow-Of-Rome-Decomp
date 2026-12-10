// Recovered from wep_opt.cpp: wpcd_prog_sub at 0x26b5a0, 1580 bytes.
// group3 clean C

// Recovered from wep_opt.cpp: wpcd_prog_sub at 0x26b5a0, 1580 bytes.
// Moving weapon (ids 205 and others): while the way ahead is clear it homes
// on the nearest living character in range, otherwise it stops; it also
// replays its own sound every 51 frames.

#ifndef RECOVERED_WPCD_PROG_SUB_CPP
#define RECOVERED_WPCD_PROG_SUB_CPP

#include "include/vu0.h"

class classADJ_SCR_LINE;
class classADJ_SCR_MAN;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(int no, unsigned int attr);
};

class classCHARACTER {
public:
    unsigned char mBe_flag;        // +0x0
    unsigned char _pad_1[0x90 - 1];
    float mPos[4];                 // +0x90
    unsigned char _pad_a0[0x4d3 - 0xa0];
    signed char m4d3;              // +0x4d3
};

struct WORK_LIST {
    WORK_LIST *pNext;              // +0x0
    classCHARACTER *pWork;         // +0x4
};

class classWEAPON {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;          // +0x1
    unsigned char mId;             // +0x2
    unsigned char _pad_3[0x16 - 3];
    unsigned char mRno2;           // +0x16
    unsigned char _pad_17[2];
    unsigned char mFree1;          // +0x19
    unsigned char mFree2;          // +0x1a
    unsigned char _pad_1b[0x90 - 0x1b];
    float mPos[4];                 // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                  // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;  // +0x21c
    unsigned char _pad_220[0x3c0 - 0x220];
    float mPos_old[4];             // +0x3c0
};

struct ADJ_SCR { classADJ_SCR_MAN *pMan; };

extern float DAT_004232f0[];
extern ADJ_SCR DAT_004bd960;
extern classADJ_SCR_LINE DAT_004bd8c0;
extern WORK_LIST *DAT_004e69e4;

extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, void *, void *);
extern "C" int floor_check_pos(classADJ_SCR_LINE *, float *, float *);
extern "C" short Calc_homing_dir_y2(float, float, float, float, short, short);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

static inline float Sin(short a) { return DAT_004232f0[a & 0xfff]; }
static inline float Cos(short a) { return DAT_004232f0[(a + 0x400) & 0xfff]; }

#define DIR_POS_GET(dst, src, dir_x, dir_y, dist) \
    (dst)[0] = (src)[0] + (dist) * Sin(dir_y) * Cos(dir_x); \
    (dst)[2] = (src)[2] + (dist) * Cos(dir_y) * Cos(dir_x); \
    (dst)[1] = (src)[1] + (dist) * Sin(dir_x); \
    (dst)[3] = 1.0f;

static inline int barrier_check(classWEAPON *pWep, float dist)
{
    sceVu0FVECTOR pos;
    sceVu0FVECTOR pos2;
    sceVu0FVECTOR hitp;
    sceVu0FVECTOR norm;
    float h;
    int hit;

    hit = 0;
    sceVu0CopyVector(pos, pWep->mPos);
    pos[1] += 10.0f;
    DIR_POS_GET(pos2, pos, 0, (short)pWep->mDir_y, dist)
    hit = Adj_scr_line_check(DAT_004bd960.pMan, 7, pos2, pos, hitp, norm);
    if (!hit
        && floor_check_pos((classADJ_SCR_LINE *)&DAT_004bd960, pos, &h)
        && ABS(h - pWep->mPos[1]) < 10.0f) {
        return 1;
    }
    return 0;
}

void wpcd_prog_sub(classWEAPON *pWep)
{
    classCHARACTER *pChr;
    int ret;
    float height;
    short dir_d;
    unsigned int mot_attr;
    float search_dist;
    unsigned char homing_num;
    unsigned long se_own_1;
    int mot_add_spd;
    float barrier_dist;
    WORK_LIST *pList;
    classCHARACTER *pWork;
    float dist;
    float dist_min;

    if (pWep->mId == 205) {
        barrier_dist = 50.0f;
        search_dist = 300.0f;
        dir_d = 320;
        homing_num = 10;
        mot_add_spd = 256;
        se_own_1 = 0x5cd0600;
    } else {
        search_dist = 150.0f;
        dir_d = 64;
        homing_num = 60;
        barrier_dist = 50.0f;
        mot_add_spd = 512;
        se_own_1 = 0x5d90600;
    }
    switch (pWep->mRno2) {
    case 0:
        ret = barrier_check(pWep, barrier_dist);
        if (ret == 1) {
            pChr = 0;
            dist_min = 3.4028235e38f;
            for (pList = DAT_004e69e4; pList != 0; pList = pList->pNext) {
                pWork = pList->pWork;
                if ((pWork->mBe_flag & 2) && pWork->m4d3 != 0) {
                    dist = (pWep->mPos[0] - pWork->mPos[0]) * (pWep->mPos[0] - pWork->mPos[0])
                         + (pWep->mPos[1] - pWork->mPos[1]) * (pWep->mPos[1] - pWork->mPos[1])
                         + (pWep->mPos[2] - pWork->mPos[2]) * (pWep->mPos[2] - pWork->mPos[2]);
                    if (dist < search_dist * search_dist && dist < dist_min) {
                        dist_min = dist;
                        pChr = pWork;
                    }
                }
            }
            if (pChr != 0) {
                pWep->mDir_y += Calc_homing_dir_y2(pWep->mPos[0], pWep->mPos[2], pChr->mPos[0], pChr->mPos[2], pWep->mDir_y, dir_d);
                pWep->mFree1 = homing_num;
                ret = barrier_check(pWep, 80.0f);
            }
            if (ret == 1) {
                mot_attr = 64;
            } else {
                pWep->mFree1 = 0;
                mot_attr = 0;
            }
        } else {
            pWep->mFree1 = 0;
            mot_attr = 0;
        }
        if (pWep->mFree1 == 0) {
            pWep->mRno2 = 2;
            pWep->mpMotion->set(0, 0);
            break;
        }
        if (pWep->mFree1 == 0) {
            pWep->mRno2 = 2;
            pWep->mpMotion->set(0, 0);
        } else {
            pWep->mRno2 = 1;
            pWep->mpMotion->set(1, mot_attr);
            frame_add_set(pWep->mpMotion, mot_add_spd, 0);
        }
        if (pWep->mFree1 > 0) {
            pWep->mFree1--;
        }
        break;
    case 1:
        floor_check_pos(&DAT_004bd8c0, pWep->mPos, &height);
        if (pWep->mpMotion->end_check(0)) {
            pWep->mRno2 = 0;
        }
        break;
    case 2:
        pWep->mRno2 = 3;
        sceVu0CopyVector(pWep->mPos_old, pWep->mPos);
        break;
    case 3:
        break;
    }
    if (pWep->mFree2++ > 50) {
        pWep->mFree2 = 0;
        se_call_setid_com((unsigned int)se_own_1, (unsigned int)pWep, pWep->mGroup, pWep->mId, pWep->mPos, 0, 0, 0);
    }
}

#endif
