// Recovered from om85.cpp: om85_init at 0x313f20, 408 bytes.

// Recovered from om85.cpp: om85_init at 0x313f20, 408 bytes.
// Sets up object 85: shows its model, registers an adjust cylinder of size
// 152 x 400, a 10 x 400 screen-adjust cylinder and its two collision boxes
// (once), snaps to the floor when free flag 0 is set, and sets weight 10.

#ifndef RECOVERED_OM85_INIT_CPP
#define RECOVERED_OM85_INIT_CPP

#include "include/vu0.h"

class classCHARACTER;
class classWORK_CORE;
struct ADJ_OBJ_WORK;
struct ADJ_SCR_FORM_WORK;

struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[0xc];
};

class classADJ_SCR_MAN {
public:
    unsigned int *add_cube_model(classWORK_CORE *pParent, ADJ_SCR_PRIM_HANDLE *pHandle,
                                 float *pos, int rot, float *rad0, float *rad1, int type,
                                 int noadj_flag);
};

class classADJ_OBJ {
public:
    ADJ_OBJ_WORK *init(classWORK_CORE *pParent, int work_num, unsigned int attr);
    ADJ_OBJ_WORK *work_set(float (*size)[4], float (*pMat)[4][4], float (*pPos)[4]);
};

class classADJ_SCR {
public:
    void prepare(void);
};

class classADJ_SCR_CYLINDER : public classADJ_SCR {
public:
    void init(classADJ_SCR_MAN *pManager, float (*pPos)[4], float (*pOld)[4], int work_num, void *pParent);
    ADJ_SCR_FORM_WORK *work_entry(float rad, float upper, float lower, float ofs_x, float ofs_y, float ofs_z, int flag);
};

class classMODEL {
public:
    unsigned int mAttribute;        // +0x0
    unsigned char _pad_4[0x3c];
    sceVu0FVECTOR mPos;             // +0x40
    sceVu0FVECTOR mOld;             // +0x50
    short mDir_x;                   // +0x60
    short mDir_y;                   // +0x62
    unsigned char _pad_64[0x4c];

    void set_parts_disp(classWORK_CORE *pWork);
};

struct OM85_FREE {
    unsigned char _pad_0[8];
    int mAdd_flag;                  // +0x8
};

class classOM {
public:
    unsigned char _pad_0[4];
    unsigned char mKind;            // +0x4
    unsigned char _pad_5[15];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char mFree0;           // +0x18
    unsigned char _pad_19[0x37];
    classMODEL mModel;              // +0x50
    unsigned char _pad_100[0x170];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0xe];
    classADJ_OBJ mAdj;              // +0x280
    unsigned char _pad_281[0x83];
    short mWeight;                  // +0x304
    unsigned char _pad_306[0xaa];
    classADJ_SCR_CYLINDER mCyl;     // +0x3b0
    unsigned char _pad_3b1[0x3bb];
    ADJ_SCR_PRIM_HANDLE *mpFree;    // +0x76c
    unsigned char _pad_770[0x10];
    unsigned char mOm_free[32];     // +0x780
};

extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern float DAT_0046a360[4];
extern float DAT_0046a370[4];

int Obstruct_floor_check(classCHARACTER *pChar, float *pHeight, float *floor_norm);

static inline void om85_adj_add(classOM *pOm)
{
    OM85_FREE *pOf = (OM85_FREE *)pOm->mOm_free;

    if (pOf->mAdd_flag == 0) {
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, pOm->mpFree, pOm->mModel.mPos,
                                    pOm->mModel.mDir_y, DAT_0046a360, DAT_0046a370, 0, 0);
        DAT_004c8ad0.add_cube_model((classWORK_CORE *)pOm, pOm->mpFree + 1, pOm->mModel.mPos,
                                    pOm->mModel.mDir_y, DAT_0046a360, DAT_0046a370, 16, 0);
        pOf->mAdd_flag = 1;
    }
}

void om85_init(classOM *pOm)
{
    classMODEL *pMod = &pOm->mModel;
    sceVu0FVECTOR norm;

    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mTimer0 = 0;
    pMod->mAttribute |= 4;
    pOm->mKind = 0;
    pMod->set_parts_disp((classWORK_CORE *)pOm);
    {
        sceVu0FVECTOR size = { 152.0f, 400.0f, 17.0f, 0.0f };

        pOm->mAdj.init((classWORK_CORE *)pOm, 1, 0x3022);
        pOm->mAdj.work_set(&size, 0, 0);
    }
    pOm->mCyl.init(&DAT_004c8a60, &pOm->mModel.mPos, &pOm->mModel.mOld, 1, pOm);
    pOm->mCyl.work_entry(10.0f, 400.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0);
    pOm->mCyl.prepare();
    om85_adj_add(pOm);
    if (pOm->mFree0) {
        Obstruct_floor_check((classCHARACTER *)pOm, &pMod->mPos[1], norm);
    }
    pOm->mWeight = 10;
}

#endif
