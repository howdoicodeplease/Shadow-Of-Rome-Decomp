// Recovered from om80.cpp: om80_init_child at 0x29aa00, 412 bytes.
// group2: om80_init_child (om80_adj_add inline via mModel fields)

// om80_init_child at 0x29aa00, 412 bytes.

#ifndef RECOVERED_OM80_INIT_CHILD_CPP
#define RECOVERED_OM80_INIT_CHILD_CPP

#include "include/vu0.h"

class classHIT;
class classLOCKON;
class classADJ_OBJ;
class classWORLD_ROUTE;
class classWORK_CORE;
class classOBJ_MODEL;
struct HIT_WORK_T {
    unsigned char _pad_0[0x70];
    unsigned long mAttr;           // +0x70
};

struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[0xc];
};

class classADJ_SCR_MAN {
public:
    unsigned int *add_cube_model(classWORK_CORE *pParent, ADJ_SCR_PRIM_HANDLE *pHandle,
                                 float *pos, int rot, float *rad0, float *rad1, int type,
                                 int noadj_flag);
    void remove_add_model(ADJ_SCR_PRIM_HANDLE *pHandle);
};

struct ACT_ATR_PARAM;

class classACT_ATR {
public:
    ACT_ATR_PARAM *hit_set(unsigned char id, unsigned char type, classOBJ_MODEL *pOya,
                           float *pos1, float (*pOfs)[4], short dir, short hit_dir, short hit_fan,
                           unsigned short flags);
};

class classMODEL {
public:
    unsigned char _pad_0[0x40];
    float mPos[4];                 // +0x40
    unsigned char _pad_50[0x12];
    short mDir_y;                  // +0x62
    unsigned char _pad_64[0x90 - 0x64];
    void *mpMtx;                   // +0x90
};

class classOM;

struct OM80_FREE {
    unsigned char _pad_0[4];
    ACT_ATR_PARAM *mpAtr;          // +0x04
    unsigned char _pad_8[4];
    classOM *mpParent;             // +0x0c
    unsigned char _pad_10[0x14 - 0x10];
    unsigned int mFlag;            // +0x14
    unsigned char _pad_18[2];
    unsigned char mAdd_flag;       // +0x1a
};

struct OM80_POS {
    unsigned char _pad_0[0x10];
    ADJ_SCR_PRIM_HANDLE handle[2]; // +0x10
};

struct OM80_DATA {
    sceVu0FVECTOR v[8];
};

struct OM80_AREA {
    int m0;
    int m4;
    int m8;
    int mc;
};

class classOM {
public:
    unsigned char _pad_0[2];
    unsigned char mId;             // +0x02
    unsigned char _pad_3;
    unsigned char m4;              // +0x04
    unsigned char _pad_5[0x14 - 5];
    unsigned char mRno0;           // +0x14
    unsigned char mRno1;           // +0x15
    unsigned char mRno2;           // +0x16
    unsigned char mRno3;           // +0x17
    unsigned char mType;           // +0x18
    unsigned char mFlag_no;        // +0x19
    unsigned char mArea_no;        // +0x1a
    unsigned char _pad_1b[0x50 - 0x1b];
    classMODEL mModel;             // +0x50 (to +0xe4)
    unsigned char _pad_e4[0x280 - 0xe4];
    unsigned char mAdj_obj[0x28c - 0x280]; // +0x280
    unsigned int mAdj_flag;        // +0x28c
    unsigned char _pad_290[0x3a2 - 0x290];
    short m3a2;                    // +0x3a2
    unsigned char _pad_3a4[0x430 - 0x3a4];
    unsigned char mHit[0xc];       // +0x430
    unsigned char mLockon[0x5a8 - 0x43c]; // +0x43c
    short mArea_id;                // +0x5a8
    unsigned char _pad_5aa[0x76c - 0x5aa];
    OM80_POS *mpPos;               // +0x76c
    unsigned char _pad_770[0x780 - 0x770];
    unsigned char mOm_free[32];    // +0x780
};

extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern classACT_ATR DAT_004e8080;
extern classWORLD_ROUTE DAT_00526f50;
extern unsigned int DAT_00552230[];
extern unsigned int DAT_00552258[];
extern int DAT_00459e70[];
extern OM80_DATA DAT_0045a300[];
extern int DAT_0045a144[];
extern int DAT_0045a148[];
extern char DAT_004a04d0[];

extern "C" int area_rect_suspend_set(classWORLD_ROUTE *, int, int, void *, float *, float *);
extern "C" HIT_WORK_T * init(void *, classOM *, int);
extern "C" HIT_WORK_T * hit_work_set(void *, int, int, classOM *, void *, void *, void *, float, float, int, float);
extern "C" HIT_WORK_T * get_hit_work_adr(void *, int);
extern "C" void * FUN_00173760(void *, classOM *, int);
extern "C" void * lockon_work_set(void *, int, unsigned char, unsigned char, void *, void *, float);
extern "C" void set_parts_disp(classMODEL *, classOM *);
extern "C" void parts_disp_change(classMODEL *, int, int);
extern "C" void * FUN_001720d0(void *, classOM *, int, unsigned int);
extern "C" void * work_set(void *, void *, void *, void *);
extern "C" void FUN_00126f60(char *);
extern "C" void om80_child_door_set(classOM *);
extern "C" void sceVu0ScaleVector(float *, float *, float);

inline unsigned int flag_ck(unsigned int *tbl, unsigned int no)
{
    unsigned int *p = &tbl[no >> 5];
    return *p & (1 << (no & 31));
}

#define DATA(p) (DAT_0045a300[DAT_00459e70[(p)->mId]].v)

inline void om80_adj_add(classOM *pOm, OM80_POS *pos)
{
    OM80_FREE *pOf = (OM80_FREE *)pOm->mOm_free;
    ADJ_SCR_PRIM_HANDLE *h = pos->handle;
    if (pOf->mAdd_flag == 0) {
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, h, pOm->mModel.mPos,
                                    pOm->mModel.mDir_y, DATA(pOm)[6], DATA(pOm)[7], 128, 10);
        DAT_004c8ad0.add_cube_model((classWORK_CORE *)pOm, h + 1, pOm->mModel.mPos,
                                    pOm->mModel.mDir_y, DATA(pOm)[6], DATA(pOm)[7], 16, 0);
        pOf->mAdd_flag = 1;
    }
}

void om80_init_child(classOM *pOm)
{
    OM80_FREE *pOf;
    classMODEL *pMod;

    pOf = (OM80_FREE *)pOm->mOm_free;
    pMod = &pOm->mModel;
    if (pOm->mpPos == 0) {
        pOm->mRno0 = 1;
        pOm->mRno1 = 2;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
        return;
    }
    om80_adj_add(pOm, pOm->mpPos);
    FUN_001720d0(pOm->mAdj_obj, pOm, 1, 0x1022);
    work_set(pOm->mAdj_obj, DATA(pOm)[2], 0, DATA(pOm)[3]);
    if (pOf->mpParent)
        pMod->mDir_y = (pOm->m3a2 - (pOf->mpParent->mModel.mDir_y - pOf->mpParent->m3a2)) & 0xfff;
}

#endif
