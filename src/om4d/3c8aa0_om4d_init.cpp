// Recovered from om4d.cpp: om4d_init at 0x3c8aa0, 596 bytes.

#ifndef RECOVERED_OM4D_INIT_CPP
#define RECOVERED_OM4D_INIT_CPP

// Recovered from om4d.cpp: om4d_init at 0x3c8aa0, 596 bytes.
// Sets up object 4d: allocates a 128-byte work block per joint (giving up
// when the heap is full), adds its collision boxes and fence once, and sets
// its weight (1000) and life (600). It remembers joint 1's turn. When event
// flag 68 is already set it starts in the finished state: invincible, joint 1
// turned by -1024, its collision removed and its pose rebuilt.

#include "include/vu0.h"

class classHEAP {
public:
    unsigned int *malloc(unsigned int size, int align);
};

class classWORK_CORE;

struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[0xc];
};

class classADJ_SCR_MAN {
public:
    unsigned int *add_cube_model(classWORK_CORE *pParent, ADJ_SCR_PRIM_HANDLE *pHandle,
                                 float *pos, int rot, float *rad0, float *rad1, int type,
                                 int noadj_flag);
    unsigned int add_fence_model(classWORK_CORE *pParent, ADJ_SCR_PRIM_HANDLE *pHandle,
                                 float *pos, int rot, float x0, float z0, float x1, float z1,
                                 float offset, float height, int type, int set_flag);
    void remove_add_model(ADJ_SCR_PRIM_HANDLE *pHandle);
};

struct _JNT_WK {
    unsigned char _pad_0[0xc0];
    short mRot_y;                   // +0xc0
    unsigned char _pad_c2[0x1e];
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

    void set_parts_disp(classWORK_CORE *pWork);
};

struct OM4D_FREE {
    unsigned int *mpWork;           // +0x0
    unsigned char _pad_4[4];
    int mRot;                       // +0x8
    int mRot_spd;                   // +0xc
    int mAdd_flag;                  // +0x10
};

class classOM {
public:
    unsigned char _pad_0[4];
    unsigned char mKind;            // +0x4
    unsigned char _pad_5[0xf];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x38];
    classMODEL mModel;              // +0x50
    unsigned char _pad_e0[0x190];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x92];
    short mWeight;                  // +0x304
    unsigned char _pad_306[0x7a];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    unsigned char _pad_384[0x149];
    signed char mMuteki_flag;       // +0x4cd
    unsigned char _pad_4ce[0x29e];
    char *mpFree;                   // +0x76c
    unsigned char _pad_770[0x10];
    unsigned char mOm_free[32];     // +0x780
};

extern classHEAP DAT_004bd6c0;
extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern unsigned int DAT_00552230[];
void Om_jnt_make_matrix(_JNT_WK *pJnt);

static inline void om4d_adj_add(classOM *pOm)
{
    OM4D_FREE *pOf = (OM4D_FREE *)pOm->mOm_free;
    sceVu0FVECTOR rad0 = { -750.0f, -5.0f, -290.0f, 1.0f };
    sceVu0FVECTOR rad1 = { 750.0f, 5.0f, 0.0f, 1.0f };

    if (pOf->mAdd_flag == 0) {
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, (ADJ_SCR_PRIM_HANDLE *)pOm->mpFree,
                                    pOm->mModel.mPos, pOm->mModel.mDir_y, rad0, rad1, 0, 0);
        DAT_004c8a60.add_fence_model((classWORK_CORE *)pOm, (ADJ_SCR_PRIM_HANDLE *)(pOm->mpFree + 12),
                                     pOm->mModel.mPos, pOm->mModel.mDir_y,
                                     -750.0f, -290.0f, 750.0f, 0.0f, 10.0f, 30.0f, 1, 15);
        DAT_004c8ad0.add_cube_model((classWORK_CORE *)pOm, (ADJ_SCR_PRIM_HANDLE *)(pOm->mpFree + 24),
                                    pOm->mModel.mPos, pOm->mModel.mDir_y, rad0, rad1, 16, 0);
        pOf->mAdd_flag = 1;
    }
}

static inline void om4d_adj_remove(classOM *pOm)
{
    OM4D_FREE *pOf = (OM4D_FREE *)pOm->mOm_free;

    if (pOf->mAdd_flag != 0 && pOm->mpFree != 0) {
        DAT_004c8a60.remove_add_model((ADJ_SCR_PRIM_HANDLE *)pOm->mpFree);
        DAT_004c8a60.remove_add_model((ADJ_SCR_PRIM_HANDLE *)(pOm->mpFree + 12));
        DAT_004c8ad0.remove_add_model((ADJ_SCR_PRIM_HANDLE *)(pOm->mpFree + 24));
        pOf->mAdd_flag = 0;
    }
}

static inline unsigned int om4d_flag_check(unsigned int no)
{
    unsigned int *p = &DAT_00552230[no >> 5];
    return *p & (1 << (no & 31));
}

void om4d_init(classOM * pOm)
{
    OM4D_FREE * pOf;
    classMODEL * pMod;

    pOf = (OM4D_FREE *)pOm->mOm_free;
    pMod = &pOm->mModel;
    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mTimer0 = 0;
    pOf->mpWork = DAT_004bd6c0.malloc(pMod->mJnt_num << 7, 16);
    if (pOf->mpWork == 0) {
        pOm->mRno0 = 2;
        pOm->mRno1 = 0;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
        return;
    }
    om4d_adj_add(pOm);
    pOm->mWeight = 1000;
    pOm->mLife_max = 600;
    pOm->mLife = 600;
    pOf->mRot = pMod->mpJnt[1].mRot_y;
    pOf->mRot_spd = 0;
    if (om4d_flag_check(68)) {
        pOm->mMuteki_flag = 1;
        pMod->mpJnt[1].mRot_y = -1024;
        pOf->mRot = -1024 << 16;
        pOm->mRno0 = 1;
        pOm->mRno1 = 1;
        pOm->mRno2 = 2;
        pOm->mRno3 = 0;
        om4d_adj_remove(pOm);
        pOm->mKind = 1;
        pMod->set_parts_disp((classWORK_CORE *)pOm);
        Om_jnt_make_matrix(&pMod->mpJnt[1]);
    }
}

#endif
