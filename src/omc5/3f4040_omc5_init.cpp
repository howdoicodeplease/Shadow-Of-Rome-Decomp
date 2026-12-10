// Recovered from omc5.cpp: omc5_init at 0x3f4040, 540 bytes.

#ifndef RECOVERED_OMC5_INIT_CPP
#define RECOVERED_OMC5_INIT_CPP

// Recovered from omc5.cpp: omc5_init at 0x3f4040, 540 bytes.
// Sets up object c5: allocates a 128-byte work block per joint (giving up
// when the heap is full), registers its action point, adds its collision
// boxes once and sets its weight. When its event flag is already set it
// starts in the finished state, with joint 1 raised and the action point
// disabled.

#include "include/vu0.h"

class classHEAP {
public:
    unsigned int *malloc(unsigned int size, int align);
};

class classOBJ_MODEL;
class classWORK_CORE;

struct ACT_ATR_PARAM {
    unsigned char Act_id;
    unsigned char Act_type;
    unsigned char Shape;
    unsigned char Prio;
    unsigned short Flags;           // +0x4
    unsigned char _pad_6[0x60];
    unsigned char Act_kind;         // +0x66
};

class classACT_ATR {
public:
    ACT_ATR_PARAM *hit_set(unsigned char id, unsigned char type, classOBJ_MODEL *pOya,
                           float *pos1, void *pOfs, short dir, short hit_dir, short hit_fan,
                           unsigned short flags);
};

struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[0xc];
};

class classADJ_SCR_MAN {
public:
    unsigned int *add_cube_model(classWORK_CORE *pParent, ADJ_SCR_PRIM_HANDLE *pHandle,
                                 float *pos, int rot, float *rad0, float *rad1, int type,
                                 int noadj_flag);
};

struct _JNT_WK {
    unsigned char _pad_0[0x34];
    float mPos_y;                   // +0x34
    unsigned char _pad_38[0xa8];
};

class classMODEL {
public:
    unsigned int mFlag;             // +0x0
    unsigned char _pad_4[0x3c];
    sceVu0FVECTOR mPos;             // +0x40
    unsigned char _pad_50[0x12];
    short mDir_y;                   // +0x62
    unsigned char _pad_64[6];
    unsigned short mJnt_num;        // +0x6a
    unsigned char _pad_6c[0x14];
    _JNT_WK *mpJnt;                 // +0x80
};

struct OMC5_FREE {
    unsigned int *mpWork;           // +0x0
    ACT_ATR_PARAM *mpAa;            // +0x4
    unsigned char _pad_8[8];
    unsigned char mAdd_flag;        // +0x10
};

struct OMC5_JNT_PARAM {
    unsigned short mJnt_no;
    unsigned short mNum;
    float mRate;
};

class classOM {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char mFree0;           // +0x18
    unsigned char _pad_19[0x37];
    classMODEL mModel;              // +0x50
    unsigned char _pad_e0[0x190];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x92];
    short mWeight;                  // +0x304
    unsigned char _pad_306[0x466];
    char *mpFree;                   // +0x76c
    unsigned char _pad_770[0x10];
    unsigned char mOm_free[32];     // +0x780
};

extern classHEAP DAT_004bd6c0;
extern classACT_ATR DAT_004e8080;
extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern float DAT_00494060[4];
extern float DAT_00494070[4];
extern OMC5_JNT_PARAM DAT_00494080[];
extern unsigned int DAT_00552230[];
extern char DAT_004af290[];
extern "C" int printf(const char *, ...);

static inline void omc5_adj_add(classOM *pOm)
{
    OMC5_FREE *pOf = (OMC5_FREE *)pOm->mOm_free;
    sceVu0FVECTOR rad0 = { -13.0f, 0.0f, -13.0f, 1.0f };
    sceVu0FVECTOR rad1 = { 13.0f, 50.0f, 13.0f, 1.0f };

    if (pOf->mAdd_flag == 0) {
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, (ADJ_SCR_PRIM_HANDLE *)pOm->mpFree,
                                    pOm->mModel.mPos, pOm->mModel.mDir_y, rad0, rad1, 0, 0);
        DAT_004c8ad0.add_cube_model((classWORK_CORE *)pOm, (ADJ_SCR_PRIM_HANDLE *)(pOm->mpFree + 12),
                                    pOm->mModel.mPos, pOm->mModel.mDir_y, rad0, rad1, 16, 0);
        pOf->mAdd_flag = 1;
    }
}

static inline unsigned int omc5_flag_check(unsigned int no)
{
    unsigned int *p = &DAT_00552230[no >> 5];
    return *p & (1 << (no & 31));
}

void omc5_init(classOM * pOm)
{
    OMC5_FREE * pOf;
    classMODEL * pMod;
    _JNT_WK * pJnt;
    int size;

    pOf = (OMC5_FREE *)pOm->mOm_free;
    pJnt = &pOm->mModel.mpJnt[1];
    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mTimer0 = 0;
    size = pOm->mModel.mJnt_num << 7;
    pOf->mpWork = DAT_004bd6c0.malloc(size, 16);
    if (pOf->mpWork == 0) {
        pOm->mRno0 = 2;
        pOm->mRno1 = 0;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
        return;
    }
    pOf->mpAa = DAT_004e8080.hit_set(1, 4, (classOBJ_MODEL *)pOm, DAT_00494060, DAT_00494070, 0, 0, 2048, 17);
    pOf->mpAa->Act_kind = 0;
    if (pOf->mpAa == 0) {
        printf(DAT_004af290); // "WARNING:OM80 can't set act_atr\n"
    }
    omc5_adj_add(pOm);
    pOm->mWeight = 100;
    if (omc5_flag_check(pOm->mFree0 + 144)) {
        pJnt->mPos_y = DAT_00494080[1].mRate * (int)DAT_00494080[1].mNum;
        if (pOf->mpAa != 0) {
            pOf->mpAa->Flags |= 2;
        }
        pOm->mRno0 = 1;
        pOm->mRno1 = 1;
        pOm->mRno2 = 2;
        pOm->mRno3 = 0;
    }
}

#endif
