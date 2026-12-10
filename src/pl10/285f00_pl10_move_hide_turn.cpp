// Recovered from pl10.cpp: pl10_move_hide_turn at 0x285f00, 1004 bytes.
// inline_miner clean C

#ifndef RECOVERED_PL10_MOVE_HIDE_TURN_CPP
#define RECOVERED_PL10_MOVE_HIDE_TURN_CPP

#include "include/vu0.h"
class classMOTION_SPLINE;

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
    char pad1[0x16 - 0x15];
    unsigned char m16;
    unsigned char m17;
    char pad2[0x20 - 0x18];
    unsigned long mCondition;
    char pad3[0x90 - 0x28];
    float m90;
    float m94;
    float m98;
    char pad3a[0xb2 - 0x9c];
    short mDir;
    char pad3b[0xd0 - 0xb4];
    float (*mMat)[4];
    char pad3c[0x21c - 0xd4];
    classMOTION *m21c;
    char pad4[0x270 - 0x220];
    short m270;
    char pad5[0x7ec - 0x272];
    unsigned int m7ec;
};

extern "C" void com_wep_ex_motion_set__14classCHARACTERFii(classPLAYER *, int, int);
extern "C" void move_sub_rotate_y__18classMOTION_SPLINEFsUi(classMOTION *, short, unsigned int);
extern "C" void Vu0_make_matrix_Y__FPA4_fs(float (*)[4], short);
extern "C" void sceVu0MulMatrix(float (*)[4], float (*)[4], float (*)[4]);


unsigned int pl10_move_hide_turn(classPLAYER *pPl)
{
    unsigned int ret = 0;
    float mat[4][4];
    float (*pMat)[4];

    switch (pPl->m16) {
    case 0:
        com_wep_ex_motion_set__14classCHARACTERFii(pPl, 4, 230);
        switch (pPl->m17) {
        case 0:
            pPl->m21c->v4(199, 0x40840);
            pPl->m270 = 0xc00;
            break;
        case 1:
            pPl->mDir = (pPl->mDir + 0xc00) & 0xfff;
            move_sub_rotate_y__18classMOTION_SPLINEFsUi(pPl->m21c, 0xc00, 0);
            pPl->m21c->v4(0xfff00c6, 0x408c0);
            pPl->m270 = 0;
            break;
        case 2:
            pPl->m21c->v4(198, 0x40840);
            pPl->m270 = 0x400;
            break;
        case 3:
            pPl->mDir = (pPl->mDir + 0x400) & 0xfff;
            move_sub_rotate_y__18classMOTION_SPLINEFsUi(pPl->m21c, 0x400, 0);
            pPl->m21c->v4(0xfff00c7, 0x408c0);
            pPl->m270 = 0;
            break;
        }
        pPl->m16++;
        break;
    case 1:
        if (pPl->m21c->v1(0)) {
            pPl->mDir = (pPl->mDir + pPl->m270) & 0xfff;
            move_sub_rotate_y__18classMOTION_SPLINEFsUi(pPl->m21c, pPl->m270, 0);
            pMat = pPl->mMat;
            Vu0_make_matrix_Y__FPA4_fs(mat, 0x1000 - pPl->m270);
            sceVu0MulMatrix(pMat, mat, pMat);
            pPl->m21c->v4(194, 0x800);
            pPl->m90 = Vu0IntToFloat(Vu0FloatToInt(Vu0IntToFloat((int)(pPl->m90 * 10.0f + 0.5f)))) / 10.0f;
            pPl->m98 = Vu0IntToFloat(Vu0FloatToInt(Vu0IntToFloat((int)(pPl->m98 * 10.0f + 0.5f)))) / 10.0f;
            switch (pPl->m17) {
            case 0:
            case 3:
                ret = 1;
                *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0xc00;
                break;
            case 1:
                pPl->m21c->v4(0xac4, 0x40840);
                pPl->m16++;
                break;
            case 2:
                pPl->m21c->v4(0xaf1, 0x40840);
                pPl->m16++;
                break;
            }
        }
        break;
    case 2:
        if (pPl->m21c->v1(0)) {
            ret = 1;
            *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0xc00;
        }
        break;
    }
    if ((pPl->m7ec & 0x100000) != 0) {
        *(int *)0x5233a4 = 0xc0;
        pPl->mCondition |= 0x1b02;
    } else {
        *(int *)0x5233a4 = 0x88;
        pPl->mCondition |= 0xb02;
    }
    return ret;
}

#endif
