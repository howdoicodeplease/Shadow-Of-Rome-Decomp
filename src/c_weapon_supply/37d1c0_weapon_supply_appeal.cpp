// Recovered from c_weapon_supply.cpp: weapon_supply_appeal at 0x37d1c0, 1692 bytes.
// weapon_supply_appeal

// weapon_supply_appeal at 0x37d1c0, 1692 bytes.

#ifndef RECOVERED_WEAPON_SUPPLY_APPEAL_CPP
#define RECOVERED_WEAPON_SUPPLY_APPEAL_CPP

#include "include/vu0.h"

class classWORK_MAN;
class classADJ_SCR_MAN;

class classMODEL_POS {
public:
    unsigned char _pad_0[0x30];
    sceVu0FVECTOR mPos;             // +0x30
};

class classPLAYER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0xb2 - 0x28];
    short mAng_y;                   // +0xb2
    unsigned char _pad_b4[0xe0 - 0xb4];
    classMODEL_POS *mpModel;        // +0xe0
};

struct SUPPLY_LIST {
    unsigned char mKind;            // +0x0
    unsigned char mWep;             // +0x1
    unsigned char _pad_2[3];
    signed char mBox;               // +0x5
};

struct SUPPLY_GENRE {
    short mGenre;                   // +0x0
    SUPPLY_LIST mSl;                // +0x2
};

struct SUPPLY_PERSENT {
    short mPersent[4];
};

struct WEAPON_SUPPLY_TBL {
    int mSet_weapon_max;            // +0x0
    unsigned char _pad_4[0x20 - 4];
    SUPPLY_GENRE *mpSg;              // +0x20
    unsigned char _pad_24[0x40 - 0x24];
};

class classWEAPON_SUPPLY {
public:
    unsigned short m0;              // +0x0
    unsigned char m2;               // +0x2
    unsigned char _pad_3[4];
    unsigned char m7;               // +0x7
    unsigned char _pad_8[4];
    WEAPON_SUPPLY_TBL *mpTbl;       // +0xc
    unsigned char _pad_10[4];
    unsigned short mWep_supply_no;  // +0x14
    unsigned char _pad_16[2];
    unsigned short mWep_num;        // +0x18
    unsigned char _pad_1a[4];
    short m1e;                      // +0x1e
    unsigned short m20;             // +0x20
    unsigned char _pad_22[2];
    signed char m24[3];             // +0x24
    unsigned char _pad_27[0x2c - 0x27];
    float mDist;                    // +0x2c
    SUPPLY_LIST *mpSl;              // +0x30
    short m34;                      // +0x34
    short m36;                      // +0x36
    unsigned char _pad_38[0x60 - 0x38];
    short m60;                      // +0x60
    int weapon_supply_appeal(void);
};

extern classWORK_MAN DAT_004e69e0;
extern int DAT_004c8a60;
extern short DAT_00475e40[4][4];
extern short DAT_00475e60[4][32];
extern SUPPLY_LIST DAT_00475f60[];
extern SUPPLY_PERSENT DAT_00475f80[];
extern unsigned char DAT_004ff570;
extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" void Vu0_make_matrix_Y(void *, short);
extern "C" int Adj_scr_line_check(void *, unsigned int, float *, float *, float *, void *);
extern "C" float Vu0_distance(float *, float *);

int classWEAPON_SUPPLY::weapon_supply_appeal(void)
{
    classPLAYER * pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    WEAPON_SUPPLY_TBL * pWst = &mpTbl[mWep_supply_no];
    SUPPLY_GENRE * pSg;
    sceVu0FVECTOR dvec;
    sceVu0FVECTOR svec;
    sceVu0FVECTOR cross_point;
    sceVu0FMATRIX mat;
    int set_weapon_max;
    int result;
    int persent;
    int rand_persent;
    int genre_cnt;
    int i;
    int j;
    int lp;
    float y_ofs[3] = {400.0f, 600.0f, 800.0f};
    int flag;

    if (m2) return 0;
    if (m20) {
        m20--;
        return 0;
    }
    set_weapon_max = pWst->mSet_weapon_max;
    switch (set_weapon_max & 0xff000000) {
    case 0x80000000:
        set_weapon_max = m0 + (set_weapon_max & 0xffffff);
        break;
    case 0x81000000:
        set_weapon_max = m0 - (set_weapon_max & 0xffffff);
        set_weapon_max = set_weapon_max < 0 ? 0 : set_weapon_max;
        break;
    }
    if (!pWst->mpSg) return 0;
    if (pPl->mCondition & 0x2000000) {
        for (lp = 0; lp < 3; lp++) {
            svec[0] = 0.0f;
            svec[1] = y_ofs[lp];
            svec[2] = 10000.0f;
            svec[3] = 0.0f;
            Vu0_make_matrix_Y(mat, pPl->mAng_y);
            sceVu0ApplyMatrix(svec, mat, svec);
            Vu0CopyVector(dvec, pPl->mpModel->mPos);
            dvec[1] += y_ofs[lp];
            sceVu0AddVector(svec, svec, pPl->mpModel->mPos);
            result = Adj_scr_line_check(&DAT_004c8a60, 17, svec, dvec, cross_point, 0);
            mDist = Vu0_distance(dvec, cross_point);
            if (!(result & 0x20)) continue;
            if (mWep_num < 3) genre_cnt = 0;
            else if (mWep_num < 6) genre_cnt = 1;
            else if (mWep_num < 9) genre_cnt = 2;
            else genre_cnt = 3;
            if (mDist < 500.0f) j = 0;
            else if (mDist < 1000.0f) j = 1;
            else if (mDist < 1500.0f) j = 2;
            else j = 3;
            if (!(RAND_STEP() % 100 < DAT_00475e40[genre_cnt][j])) continue;
            if (m34 > 75) genre_cnt = -1;
            else if (m34 > 50) genre_cnt = 0;
            else if (m34 > 25) genre_cnt = 1;
            else if (m34 > 10) genre_cnt = 2;
            else genre_cnt = 3;
            if (genre_cnt >= 0) {
                if ((m36 = DAT_00475e60[genre_cnt][RAND_STEP() & 0x1f]) >= 0) {
                    for (j = m36; j < 3; j++) {
                        if (m24[j] > 0) {
                            m36 = j;
                            m7 = 3;
                            m1e = 60;
                            mpSl = &DAT_00475f60[m36];
                            return 1;
                        }
                    }
                    continue;
                }
            }
            if (!(mWep_num < set_weapon_max)) return 0;
            if (!pWst->mpSg) continue;
            rand_persent = RAND_STEP() % 100;
            genre_cnt = 0;
            persent = 0;
            for (j = 0; j < 4; j++) {
                persent += DAT_00475f80[DAT_004ff570].mPersent[j];
                if (rand_persent < persent) {
                    for (pSg = pWst->mpSg; pSg->mGenre >= 0; pSg++)
                        if (pSg->mGenre == j) genre_cnt++;
                    if (!genre_cnt) break;
                    genre_cnt = RAND_STEP() % genre_cnt;
                    for (pSg = pWst->mpSg; pSg->mGenre >= 0; pSg++) {
                        if (pSg->mGenre == j) genre_cnt--;
                        if (pSg->mSl.mKind != 4) flag = 0;
                        else {
                            switch (pSg->mSl.mWep) {
                            case 48:
                            case 49:
                            case 146:
                            case 149:
                            case 161:
                                if (m60) {
                                    flag = 1;
                                    break;
                                }
                            default:
                                flag = 0;
                                break;
                            }
                        }
                        if (!flag && genre_cnt < 0) {
                            m7 = 3;
                            m1e = 60;
                            mpSl = &pSg->mSl;
                            return 1;
                        }
                    }
                    break;
                }
            }
        }
    }
    return 0;
}

#endif
