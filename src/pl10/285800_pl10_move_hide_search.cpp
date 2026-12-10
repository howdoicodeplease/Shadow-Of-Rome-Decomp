// Recovered from pl10.cpp: pl10_move_hide_search at 0x285800, 704 bytes.
// pl10_move_hide_search

#ifndef RECOVERED_PL10_MOVE_HIDE_SEARCH_CPP
#define RECOVERED_PL10_MOVE_HIDE_SEARCH_CPP

#include "include/vu0.h"
class classMOTION {
public:
    virtual void v0();
    virtual int v1(int);
    virtual void v4(int, int);
};

class classPLAYER {
public:
    char pad0[0x14];
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char m16;
    unsigned char m17;
    char pad2[0x20 - 0x18];
    unsigned long mCondition;
    char pad3[0x90 - 0x28];
    float mPos[4];
    char pad4[0x21c - 0xa0];
    classMOTION *m21c;
    char pad6[0x790 - 0x220];
    float mSavePos[4];
    char pad7[0x7ec - 0x7a0];
    unsigned int m7ec;
};

extern "C" void com_wep_ex_motion_set__14classCHARACTERFii(void *, int, int);

unsigned int pl10_move_hide_search(classPLAYER *pPl)
{
    unsigned int ret_flag = 0;
    unsigned int cam_flag = 0;
    unsigned int motion0;

    switch (pPl->m16) {
    case 0:
        sceVu0CopyVector(pPl->mSavePos, pPl->mPos);
        if (!pPl->m17) motion0 = 202; else motion0 = 203;
        com_wep_ex_motion_set__14classCHARACTERFii(pPl, 4, 230);
        pPl->m21c->v4(motion0 | 0xa00, 0x40040);
        pPl->m16 = pPl->m16 + 1;
        break;
    case 1:
        if (pPl->m21c->v1(0)) {
            if (pPl->m17 == 0) motion0 = 204; else motion0 = 205;
            com_wep_ex_motion_set__14classCHARACTERFii(pPl, 4, 230);
            pPl->m21c->v4(motion0 | 0xa00, 64);
            pPl->m16 = pPl->m16 + 1;
        }
        break;
    case 2:
        if (pPl->m7ec & 0x10000000) {
            cam_flag |= 0x400;
        } else if (pPl->m7ec & 0x20000000) {
            cam_flag |= 0x800;
        }
        break;
    case 3:
        if (pPl->m17 == 0) motion0 = 202; else motion0 = 203;
        com_wep_ex_motion_set__14classCHARACTERFii(pPl, 4, 230);
        pPl->m21c->v4(motion0 | 0x0fff0a00, 0x400c0);
        pPl->m16 = pPl->m16 + 1;
        break;
    case 4:
        if (pPl->m21c->v1(0)) {
            sceVu0CopyVector(pPl->mPos, pPl->mSavePos);
            ret_flag = 1;
            *(unsigned int *)&pPl->mRno0 = (unsigned char)pPl->mRno0 + 0xc00;
        }
        break;
    }

    if (pPl->m7ec & 0x100000) {
        cam_flag |= 0x40;
        pPl->mCondition |= 0x0800000000001501UL;
    } else {
        cam_flag |= 0x80;
        pPl->mCondition |= 0x0800000000000501UL;
    }
    if (pPl->m17 == 0) cam_flag |= 0x200; else cam_flag |= 0x100;
    *(int *)0x5233a4 = cam_flag;
    return ret_flag;
}

#endif
