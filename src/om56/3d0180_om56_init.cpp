// Recovered from om56.cpp: om56_init at 0x3d0180, 492 bytes.
// switch object setup

// Recovered from om56.cpp: om56_init at 0x3d0180, 492 bytes.
// Sets up object 56: allocates its work buffer (128 bytes per entry),
// stopping in state 2 if that fails, registers its attack attribute, adds
// its collision and push-out boxes once, sets its weight to 10 and clears
// its two event flags (102 and 154 past its event base).

#ifndef RECOVERED_OM56_INIT_CPP
#define RECOVERED_OM56_INIT_CPP

#include "include/vu0.h"

class classOBJ_MODEL;
class classWORK_CORE;

struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[0xc];
};

class classADJ_SCR_MAN {
public:
    unsigned int *add_cube_model(classWORK_CORE *pParent, ADJ_SCR_PRIM_HANDLE *pHandle,
                                 float *pos, int rot, float *rad0, float *rad1, int type,
                                 int noadj_flag);
};

class classHEAP {
public:
    unsigned int *malloc(unsigned int size, int align);
};

struct ACT_ATR_PARAM {
    unsigned char _pad_0[0x66];
    unsigned char mFlag;            // +0x66
};

class classACT_ATR {
public:
    ACT_ATR_PARAM *hit_set(unsigned char id, unsigned char type, classOBJ_MODEL *pOya,
                           float *pos1, float (*pOfs)[4], short dir, short hit_dir, short hit_fan,
                           unsigned short flags);
};

struct OM56_FREE {
    unsigned int *mpBuf;            // +0x0
    ACT_ATR_PARAM *mpAtr;           // +0x4
    unsigned char _pad_8[8];
    unsigned char mAdd_flag;        // +0x10
};

class classOM {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char mEvent;           // +0x18
    unsigned char _pad_19[0x77];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[6];
    unsigned short mNum;            // +0xba
    unsigned char _pad_bc[0x1b4];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x92];
    short mWeight;                  // +0x304
    unsigned char _pad_306[0x466];
    ADJ_SCR_PRIM_HANDLE *mpFree;    // +0x76c
    unsigned char _pad_770[0x10];
    unsigned char mOm_free[32];     // +0x780
};

extern classHEAP DAT_004bd6c0;
extern classACT_ATR DAT_004e8080;
extern float DAT_004853a0[4];
extern float DAT_004853b0[4];
extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern unsigned int DAT_00552230[];

#define FLAG_CLR(tbl, no) ((tbl)[(unsigned int)(no) >> 5] &= ~(1 << ((no) & 0x1f)))

extern "C" int printf(const char *fmt, ...);

// The "can't set act_atr" warning string in retail .data.
extern char DAT_004aef20[];

static inline void om56_adj_add(classOM *pOm)
{
    OM56_FREE *pOf = (OM56_FREE *)pOm->mOm_free;
    sceVu0FVECTOR rad0 = { -25.0f, 0.0f, -25.0f, 1.0f };
    sceVu0FVECTOR rad1 = { 25.0f, 30.0f, 25.0f, 1.0f };

    if (pOf->mAdd_flag == 0) {
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, pOm->mpFree, pOm->mPos,
                                    pOm->mDir_y, rad0, rad1, 0, 0);
        DAT_004c8ad0.add_cube_model((classWORK_CORE *)pOm, pOm->mpFree + 1, pOm->mPos,
                                    pOm->mDir_y, rad0, rad1, 16, 0);
        pOf->mAdd_flag = 1;
    }
}

void om56_init(classOM *pOm)
{
    OM56_FREE *pOf = (OM56_FREE *)pOm->mOm_free;

    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mTimer0 = 0;
    pOf->mpBuf = DAT_004bd6c0.malloc(pOm->mNum << 7, 16);
    if (pOf->mpBuf == 0) {
        pOm->mRno0 = 2;
        pOm->mRno1 = 0;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
        return;
    }
    pOf->mpAtr = DAT_004e8080.hit_set(1, 4, (classOBJ_MODEL *)pOm, DAT_004853a0,
                                      (float (*)[4])DAT_004853b0, 0, 0, 2048, 17);
    pOf->mpAtr->mFlag = 1;
    if (pOf->mpAtr == 0) {
        printf(DAT_004aef20);
    }
    om56_adj_add(pOm);
    pOm->mWeight = 10;
    FLAG_CLR(DAT_00552230, pOm->mEvent + 102);
    FLAG_CLR(DAT_00552230, pOm->mEvent + 154);
}

#endif
