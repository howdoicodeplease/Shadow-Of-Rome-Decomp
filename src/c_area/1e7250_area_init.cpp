// Recovered from c_area.cpp: area_init at 0x1e7250, 1908 bytes.
// classAREA::area_init: area work reset, players, works and enemies for the scene

// area_init at 0x1e7250, 1908 bytes.
// classAREA::area_init: resets the area work, clears the area event flags,
// creates the players at the entry door, sets the view distance, and loads
// the area's works, weapons, objects and enemies for the scene.

#ifndef RECOVERED_AREA_INIT_CPP
#define RECOVERED_AREA_INIT_CPP

#include "include/vu0.h"

class classWIND;
class classEFC_SYS_COMMON;
class classWORK_MAN;
class classPLAYER;
class classENEMY_MAN;
class classWEP_MAN;
struct WORK_INIT_TBL;
struct ACT_ATR_PARAM;

struct PL_START_POS {
    float mPos[3];                 // +0x00
    short mRot;                    // +0x0c
    unsigned short mRot2;          // +0x0e
};

struct SCENE_INFO_TBL {
    short mArea_no;                // +0x00
    short mScenario_min;           // +0x02
    short mScenario_max;           // +0x04
    signed char mScene_no;         // +0x06
    signed char mWep_file;         // +0x07
    signed char mOm_file;          // +0x08
    signed char mEm_file;          // +0x09
    unsigned char _pad_a[3];
    unsigned char m0d;             // +0x0d
    unsigned char m0e;             // +0x0e
    unsigned char _pad_f[3];
};

struct AREA_SET_TBL {
    int mArea_no;                  // +0x0
    int mScenario_no;              // +0x4
    int mScene_no;                 // +0x8
    int mTbl;                      // +0xc
};

struct AREA_INFO_TBL {
    int id;                        // +0x0
    WORK_INIT_TBL *mpTbl;          // +0x4
    int _pad_8;
};

struct AREA_COL_TBL {
    short mArea0;                  // +0x0
    short _pad_2;
    short mArea1;                  // +0x4
    short _pad_6;
    signed char mCol[4];           // +0x8
};

struct PL_ENTRY {
    unsigned short mId;            // +0x0
    unsigned short mKind;          // +0x2
    unsigned short mType;          // +0x4
    unsigned char _pad_6[0x88 - 6];
};

struct PL_OPT {
    unsigned char _pad_0[0x451];
    unsigned char m451;            // +0x451
    unsigned char m452;            // +0x452
};

class classAREA {
public:
    unsigned char mRno[4];         // +0x00
    unsigned char _pad_4;
    unsigned char m05;             // +0x05
    unsigned char _pad_6[2];
    short m08;                     // +0x08
    short m0a;                     // +0x0a
    short m0c;                     // +0x0c
    short m0e;                     // +0x0e
    unsigned char m10[32];         // +0x10
    short m30;                     // +0x30
    unsigned short m32;            // +0x32
    unsigned char m34;             // +0x34
    unsigned char m35;             // +0x35
    unsigned char m36;             // +0x36
    unsigned char m37;             // +0x37
    unsigned short mArea_no;       // +0x38
    unsigned char _pad_3a;
    unsigned char m3b;             // +0x3b
    unsigned char _pad_3c[4];
    sceVu0FVECTOR mPos;            // +0x40
    unsigned char _pad_50[0x5c - 0x50];
    int m5c;                       // +0x5c
    int m60;                       // +0x60
    unsigned char m64;             // +0x64
    unsigned char m65;             // +0x65
    void set_dir(short dir) { m30 = dir; }
    void area_init(void);
};

extern "C" {
void *FUN_00125d58(void *, int, unsigned int);
float FUN_0011f798(float);
void init(classWIND *);
void overlay_set(classEFC_SYS_COMMON *, unsigned int, unsigned char);
ACT_ATR_PARAM *get_pl_start_pos(classAREA *, PL_START_POS *, unsigned char);
classPLAYER *malloc(classWORK_MAN *, unsigned int, unsigned int, unsigned int, unsigned int);
void player_init(classPLAYER *, int, int, int, PL_START_POS *);
int pack_malloc(classWORK_MAN *, WORK_INIT_TBL *);
SCENE_INFO_TBL *Search_scene_info_tbl_d(short, short, short);
int wep_set_by_file(classWEP_MAN *, int);
int om_set_by_file(classENEMY_MAN *, int);
int unit_set_area_by_file(classENEMY_MAN *, int, int, int);
int enemy_set_by_file(classENEMY_MAN *, int);
void unit_change_model_check(classENEMY_MAN *);
void place_world(classWEP_MAN *);
}

struct SCENARIO_WORK {
    unsigned int mFlag[181];       // +0x0
};

extern classWIND DAT_005231e0;
extern classEFC_SYS_COMMON DAT_004e7490;
extern classWORK_MAN DAT_004e69e0;
extern classENEMY_MAN DAT_004e7ce0;
extern classWEP_MAN DAT_005558d0;
extern WORK_INIT_TBL DAT_0043bea0;
extern AREA_SET_TBL DAT_004648b0[];
extern AREA_INFO_TBL DAT_004648f0[];
extern AREA_COL_TBL DAT_00464880[];
extern PL_ENTRY DAT_004be338[];
extern SCENARIO_WORK DAT_00552230;
#define DAT_00552240 (*(volatile unsigned int *)&DAT_00552230.mFlag[4])
extern short DAT_004be2e0;
extern unsigned short DAT_004be2e8;
extern unsigned char DAT_004be2f4;
extern unsigned short DAT_00552b30;
extern signed char DAT_004e6e70;
extern PL_OPT *DAT_004e6e60;
extern unsigned int DAT_004ea16c;
extern void (*DAT_004bf9c8)(classAREA *, int);
extern signed char DAT_005528b0[4];

inline AREA_INFO_TBL *Search_area_info_tbl(unsigned short area_no)
{
    AREA_INFO_TBL *pTbl = DAT_004648f0;

    for (; pTbl->id >= 0; pTbl++) {
        if (area_no == pTbl->id) {
            return pTbl;
        }
    }
    return 0;
}

inline void set_area_col(signed char c0, signed char c1, signed char c2, signed char c3)
{
    DAT_005528b0[0] = c0;
    DAT_005528b0[1] = c1;
    DAT_005528b0[2] = c2;
    DAT_005528b0[3] = c3;
}

void classAREA::area_init(void)
{
    SCENE_INFO_TBL *tbl;
    classPLAYER *pPl;
    PL_START_POS psp;
    int cnt;
    sceVu0FVECTOR pos;

    m34 = 1;
    m37 = 0;
    m36 = 0;
    m35 = 0;
    mRno[3] = 0;
    mRno[2] = 0;
    mRno[1] = 0;
    mRno[0] = 0;
    m65 = 0;
    m5c = 0;
    mArea_no = DAT_004be2e8;
    m0e = 0;
    m0c = 0;
    m0a = 0;
    m08 = 0;
    FUN_00125d58(m10, 0, 32);
    m60 = 0;
    m3b = 0;
    m05 = 0;
    m64 = 0;
    init(&DAT_005231e0);
    overlay_set(&DAT_004e7490, 1, 0);
    DAT_00552240 &= ~0x80;
    DAT_00552240 &= ~0x100;
    DAT_00552240 &= ~0x200;
    DAT_00552240 &= ~0x400;
    DAT_00552240 &= ~0x800;
    DAT_00552240 &= ~0x1000;
    DAT_00552240 &= ~0x2000;
    DAT_00552240 &= ~0x4000;
    DAT_00552240 &= ~0x40000000;
    get_pl_start_pos(this, &psp, DAT_004be2f4);
    pos[0] = psp.mPos[0];
    pos[1] = psp.mPos[1];
    pos[2] = psp.mPos[2];
    ((int *)pos)[3] = 0x3f800000;
    sceVu0CopyVector(mPos, pos);
    set_dir(psp.mRot2);
    for (cnt = 0; cnt < DAT_004e6e70; cnt++) {
        pPl = malloc(&DAT_004e69e0, 0, DAT_004be338[cnt].mId, 0, DAT_004be338[cnt].mKind);
        if (pPl != 0) {
            player_init(pPl, DAT_004be338[cnt].mId, DAT_004be338[cnt].mType,
                        DAT_004be338[cnt].mKind, &psp);
        }
    }
    if (mArea_no == 10 || mArea_no == 48) {
        m32 = 224.0f / FUN_0011f798(0.567232f);
    } else {
        m32 = 224.0f / FUN_0011f798(0.4101524f);
    }
    {
        AREA_SET_TBL *pTbl;

        for (pTbl = DAT_004648b0; pTbl->mArea_no >= 0; pTbl++) {
            if (pTbl->mArea_no == DAT_004be2e8) {
                int scenario = DAT_00552b30;

                if (pTbl->mScenario_no == scenario || pTbl->mScenario_no < 0) {
                    if (pTbl->mScene_no == DAT_004be2e0 || pTbl->mScene_no < 0
                        || pTbl[1].mScene_no > DAT_004be2e0
                        || (pTbl->mArea_no |= pTbl[1].mArea_no)
                        || (pTbl->mScenario_no |= pTbl[1].mScenario_no)) {
                        break;
                    }
                }
            }
        }
        if (pTbl->mArea_no >= 0 && pTbl->mTbl >= 0 && pTbl->mTbl != 0) {
            pack_malloc(&DAT_004e69e0, (WORK_INIT_TBL *)pTbl->mTbl);
        }
    }
    if (DAT_004be2e0 >= 0) {
        tbl = Search_scene_info_tbl_d(*(short *)&DAT_004be2e8, DAT_00552b30, DAT_004be2e0);
        if (tbl != 0) {
            if (tbl->mWep_file >= 0 && !(DAT_004ea16c & 0x40000000)) {
                wep_set_by_file(&DAT_005558d0, tbl->mWep_file);
            }
            if (tbl->mOm_file >= 0) {
                om_set_by_file(&DAT_004e7ce0, tbl->mOm_file);
            }
        }
    }
    if (DAT_004be2e0 >= 0) {
        tbl = Search_scene_info_tbl_d(*(short *)&DAT_004be2e8, DAT_00552b30, DAT_004be2e0);
        if (tbl != 0) {
            if (tbl->mEm_file != -1) {
                if (tbl->mEm_file & 0x80) {
                    unit_set_area_by_file(&DAT_004e7ce0, tbl->mEm_file & 0x7f, -1, 1);
                } else {
                    enemy_set_by_file(&DAT_004e7ce0, tbl->mEm_file);
                }
            }
            if (tbl->m0d) {
                DAT_004e6e60->m451 = tbl->m0d;
            }
            if (tbl->m0e) {
                DAT_004e6e60->m452 = tbl->m0e;
            }
        }
    }
    if (!(DAT_004ea16c & 0x40000000)) {
        AREA_INFO_TBL *pTbl = Search_area_info_tbl(DAT_004be2e8);

        if (pTbl != 0 && pTbl->mpTbl != 0) {
            pack_malloc(&DAT_004e69e0, pTbl->mpTbl);
        }
        pack_malloc(&DAT_004e69e0, &DAT_0043bea0);
        unit_change_model_check(&DAT_004e7ce0);
        place_world(&DAT_005558d0);
    }
    if (DAT_004bf9c8 != 0) {
        DAT_004bf9c8(this, 0);
    }
    DAT_005528b0[0] = 0;
    DAT_005528b0[1] = 0;
    DAT_005528b0[2] = 0;
    DAT_005528b0[3] = 0;
    for (cnt = 0; DAT_00464880[cnt].mArea0 >= 0; cnt++) {
        if (DAT_004be2e8 == DAT_00464880[cnt].mArea0 || DAT_004be2e8 == DAT_00464880[cnt].mArea1) {
            set_area_col(DAT_00464880[cnt].mCol[0], DAT_00464880[cnt].mCol[1],
                         DAT_00464880[cnt].mCol[2], DAT_00464880[cnt].mCol[3]);
            break;
        }
    }
}

#endif
