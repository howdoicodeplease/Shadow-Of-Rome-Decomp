// Recovered from om85.cpp: om85_move at 0x313d40, 468 bytes.

#ifndef RECOVERED_OM85_MOVE_CPP
#define RECOVERED_OM85_MOVE_CPP

// Recovered from om85.cpp: om85_move at 0x313d40, 468 bytes.
// Object 85 (box) movement. When free flag 0 is set it falls: drops its two
// collision boxes, pushes out of walls, moves by its speed with gravity
// (capped at 30 down), and when it lands snaps to the floor and adds the
// boxes back. Mode 2 explodes the box. Counts up its timer.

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
    void remove_add_model(ADJ_SCR_PRIM_HANDLE *pHandle);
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
    int wall_adj(int flag);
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
    unsigned char _pad_100[0x140];
    float mSpd_x;                   // +0x240
    float mSpd_y;                   // +0x244
    unsigned char _pad_248[0x28];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0xe];
    classADJ_OBJ mAdj;              // +0x280
    unsigned char _pad_281[0x83];
    short mWeight;                  // +0x304
    unsigned char _pad_306[0xaa];
    classADJ_SCR_CYLINDER mCyl;     // +0x3b0
    unsigned char _pad_3b1[0x113];
    int mScr_adj_flag;              // +0x4c4
    unsigned char _pad_4c8[0x2a4];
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

void om85_box_explode(classOM *pOm);

void om85_move(classOM *pOm)
{
    OM85_FREE *pOf = (OM85_FREE *)pOm->mOm_free;
    classMODEL *pMod = &pOm->mModel;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR norm;
    float height;

    if (pOm->mFree0) {
        if (pOf->mAdd_flag != 0 && pOm->mpFree != 0) {
            DAT_004c8a60.remove_add_model(pOm->mpFree);
            DAT_004c8ad0.remove_add_model(pOm->mpFree + 1);
            pOf->mAdd_flag = 0;
        }
        sceVu0CopyVector(pos, pOm->mModel.mPos);
        pOm->mScr_adj_flag = pOm->mCyl.wall_adj(0);
        Vu0AddVector(pMod->mPos, &pOm->mSpd_x, pMod->mPos);
        Obstruct_floor_check((classCHARACTER *)pOm, &height, norm);
        if (!(pMod->mPos[1] <= height)) {
            pOm->mSpd_y -= 0.8f;
            if (pOm->mSpd_y < -30.0f) {
                pOm->mSpd_y = -30.0f;
            }
        } else {
            pMod->mPos[1] = height;
            pOm->mSpd_y = 0.0f;
            om85_adj_add(pOm);
        }
    }
    switch (pOm->mRno2) {
    case 0:
        // Dead store: MWCC drops it but keeps case 0 as its own block
        // ("b end"), which retail has.
        pOf = (OM85_FREE *)pOm->mOm_free;
        break;
    case 2:
        om85_box_explode(pOm);
        break;
    }
    pOm->mTimer0++;
}

#endif
