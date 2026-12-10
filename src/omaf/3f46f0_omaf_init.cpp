// Recovered from omaf.cpp: omaf_init at 0x3f46f0, 536 bytes.
// big10 clean C

// Recovered from omaf.cpp: omaf_init at 0x3f46f0. Sets up the stacked
// object: adds its two collision boxes, then counts how many of the four
// scenario flags 148..151 are set and lowers it 100 units per flag. Once
// all four are set its boxes are removed and it goes straight to the end
// state.

#ifndef RECOVERED_OMAF_INIT_CPP
#define RECOVERED_OMAF_INIT_CPP

#include "include/vu0.h"

class classWORK_CORE;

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

class classSAVEDATA {
public:
    unsigned char _pad_0[0x630];
    unsigned int mEvent_flag[1];    // +0x630
};

struct OMAF_FREE {
    unsigned char mAdd_flag;        // +0x0
    unsigned char mNum;             // +0x1
};

class classMODEL {
public:
    unsigned int mFlag;             // +0x0
    unsigned char _pad_4[0x3c];
    sceVu0FVECTOR mPos;             // +0x40
    unsigned char _pad_50[0x12];
    short mDir_y;                   // +0x62
    unsigned char _pad_64[0x4c];
    void parts_disp_change(int no, int ctrl);
};

class classOM {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x38];
    classMODEL mModel;              // +0x50
    unsigned char _pad_100[0x144];
    float mGravity;                 // +0x244
    unsigned char _pad_248[0x28];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x92];
    short mWeight;                  // +0x304
    unsigned char _pad_306[0x466];
    char *mpFree;                   // +0x76c
    unsigned char _pad_770[0x10];
    unsigned char mOm_free[32];     // +0x780
};

extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern sceVu0FVECTOR DAT_004940d0;
extern sceVu0FVECTOR DAT_004940e0;
extern classSAVEDATA DAT_00551c00;


static inline void omaf_adj_add(classOM *pOm)
{
    OMAF_FREE *pOf = (OMAF_FREE *)pOm->mOm_free;

    if (pOf->mAdd_flag == 0) {
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, (ADJ_SCR_PRIM_HANDLE *)pOm->mpFree,
                                    pOm->mModel.mPos, pOm->mModel.mDir_y,
                                    DAT_004940d0, DAT_004940e0, 0, 0);
        DAT_004c8ad0.add_cube_model((classWORK_CORE *)pOm, (ADJ_SCR_PRIM_HANDLE *)(pOm->mpFree + 12),
                                    pOm->mModel.mPos, pOm->mModel.mDir_y,
                                    DAT_004940d0, DAT_004940e0, 16, 0);
        pOf->mAdd_flag = 1;
    }
}

static inline void omaf_adj_remove(classOM *pOm)
{
    OMAF_FREE *pOf = (OMAF_FREE *)pOm->mOm_free;

    if (pOf->mAdd_flag != 0 && pOm->mpFree != 0) {
        DAT_004c8a60.remove_add_model((ADJ_SCR_PRIM_HANDLE *)pOm->mpFree);
        DAT_004c8ad0.remove_add_model((ADJ_SCR_PRIM_HANDLE *)(pOm->mpFree + 12));
        pOf->mAdd_flag = 0;
    }
}

void omaf_init(classOM *pOm)
{
    OMAF_FREE *pOf;
    classMODEL *pMod;
    unsigned int num;
    unsigned int i;

    pOf = (OMAF_FREE *)pOm->mOm_free;
    pMod = &pOm->mModel;
    num = 0;
    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mTimer0 = 0;
    pMod->mFlag |= 4;
    pMod->parts_disp_change(0, 21);
    pOm->mGravity = -5.0f;
    pOm->mWeight = 200;
    pOf->mNum = 0;
    omaf_adj_add(pOm);
    for (i = 0; i < 4; i++) {
        if (DAT_00551c00.mEvent_flag[(i + 148) >> 5] & (1 << ((i + 148) & 31))) {
            pOf->mNum++;
            num++;
        }
    }
    pMod->mPos[1] += -100.0f * num;
    if (pOf->mNum >= 4) {
        omaf_adj_remove(pOm);
        pOm->mRno0 = 1;
        pOm->mRno1 = 2;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
    }
}

#endif
