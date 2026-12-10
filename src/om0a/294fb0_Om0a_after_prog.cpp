// Recovered from om0a.cpp: Om0a_after_prog at 0x294fb0, 2920 bytes.

// Recovered from om0a.cpp: Om0a_after_prog at 0x294fb0, 2920 bytes.

#ifndef RECOVERED_OM0A_AFTER_PROG_CPP
#define RECOVERED_OM0A_AFTER_PROG_CPP

// Object 0a (a cart) after-program. Places the rider and the two pullers
// on the cart, rebuilds the cart joint matrices, sets the parts display and
// hit flags from the control work, then copies the pullers and the rider
// joints onto the cart and builds the world matrices.

#include "include/vu0.h"

class classCHAIN;
class classMOTION_SPLINE;
struct HIT_WORK { unsigned char mFlag; };

class classHIT {
public:
    unsigned char _pad;
};

class classMODEL_BASE {
public:
    unsigned int mFlag;             // +0x50
    unsigned char _pad_54[0xc];
    sceVu0FMATRIX mMat;             // +0x60
};

struct _JNT_WK {
    sceVu0FMATRIX mMat;             // +0x00
    sceVu0FMATRIX mLmat;            // +0x40
    unsigned char _pad_80[0x50];
    sceVu0FMATRIX *mpParent_mat;    // +0xd0
    unsigned char _pad_d4[0xc];
};

class classCHARACTER {
public:
    unsigned char mFlag0;           // +0x0
    unsigned char _pad_1[0x4f];
    classMODEL_BASE mModel;         // +0x50
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x2c];
    sceVu0FMATRIX *mpWmat;          // +0xe0
    unsigned char _pad_e4[0xd0];
    sceVu0FMATRIX *mpWmat_p;        // +0x1b4
    unsigned char _pad_1b8[0x64];
    classMOTION_SPLINE *mpSpline;   // +0x21c
    unsigned char _pad_220[0xc];
    classCHAIN *mpChain;            // +0x22c
    unsigned char _pad_230[0x298];
    unsigned char m4c8;             // +0x4c8
};

class classEMNPC_CORE {
public:
    unsigned char mFlag0;           // +0x0
    unsigned char _pad_1[0x17];
    unsigned char mFree0;           // +0x18
    unsigned char _pad_19[0x37];
    classMODEL_BASE mModel;         // +0x50
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x2c];
    sceVu0FMATRIX *mpWmat;          // +0xe0
    unsigned char _pad_e4[0xd0];
    sceVu0FMATRIX *mpWmat_p;        // +0x1b4
    unsigned char _pad_1b8[0x74];
    classCHAIN *mpChain;            // +0x22c
};

struct CTRL01_FREE {
    unsigned char _pad_0[4];
    classCHARACTER *mpChar;         // +0x04
    classEMNPC_CORE *mpEm[2];       // +0x08
    unsigned char _pad_10[0x24];
    int mDisp0;                     // +0x34
    int mDisp1;                     // +0x38
};

struct CHAR_STAT { unsigned char _pad; unsigned char mOn; };

class classCTRL {
public:
    unsigned char _pad_0[0x30];
    unsigned long mFlag;            // +0x30
    unsigned char _pad_38[0x7a];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x2f0];
    CTRL01_FREE *mpFree;            // +0x3a4
};

struct OM0A_FREE {
    unsigned char _pad_0[0xd0];
    classCTRL *mpCtrl;              // +0xd0
    unsigned char _pad_d4[0x14];
    short mRot0[4];                 // +0xe8
    short mRot1[4];                 // +0xf0
};

class classOM {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x2
    unsigned char _pad_3[0x15];
    unsigned char mFree0;           // +0x18
    unsigned char _pad_19[0x37];
    classMODEL_BASE mModel;         // +0x50
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x1c];
    _JNT_WK *mpJoint;               // +0xd0
    unsigned char _pad_d4[0xc];
    sceVu0FMATRIX *mpWmat;          // +0xe0
    unsigned char _pad_e4[0xd0];
    sceVu0FMATRIX *mpWmat_p;        // +0x1b4
    unsigned char _pad_1b8[0x278];
    classHIT mHit;                  // +0x430
    unsigned char _pad_431[0x33b];
    OM0A_FREE *mpFree;              // +0x76c
};

extern unsigned int DAT_004be564;
extern unsigned int DAT_004ea170;
extern sceVu0FVECTOR DAT_00459c70[];
extern unsigned int DAT_00459c30[];
extern unsigned int DAT_00459c40[];
extern unsigned int DAT_00459c50[];
extern unsigned int DAT_00459c60[];
extern signed char DAT_004b0de0[][3] __attribute__((section(".sdata")));

extern "C" void move_value_get(classMOTION_SPLINE *, float *, unsigned int);
extern "C" void update_matrix(classMODEL_BASE *, unsigned int);
extern "C" void move(classCHAIN *, classMODEL_BASE *, unsigned char, classMODEL_BASE *);
extern "C" void Vu0_make_matrix_Y(void *, short);
extern "C" void Vu0_make_matrix_ZYX(void *, short *);
extern "C" void Vu0_make_matrix_XYZ(void *, short *);
extern "C" int get_parts_no(classMODEL_BASE *, unsigned int);
extern "C" void parts_disp_auto(classMODEL_BASE *, int);
extern "C" void parts_disp_off(classMODEL_BASE *, int);
extern "C" HIT_WORK * get_hit_work_adr(classHIT *, int);

static inline int om0a_type(classOM *pOm)
{
    switch (pOm->mId) {
    case 67: return 0;
    case 11: return 1;
    case 37: return 2;
    case 10: return 3;
    }
    return 0;
}

void Om0a_after_prog(classOM * pOm)
{
    sceVu0FMATRIX mat;
    sceVu0FMATRIX *pWmat;
    sceVu0FMATRIX *pWmat_p;
    _JNT_WK *pJnt;
    classCHARACTER *pChar;
    classEMNPC_CORE *pEm;
    OM0A_FREE *pOf;
    CTRL01_FREE *pCf;
    sceVu0FVECTOR pos;
    short dir[3];
    int jnt;
    int count0;

    pOf = pOm->mpFree;
    pCf = pOf->mpCtrl->mpFree;
    if (((CHAR_STAT *)pCf->mpChar)->mOn != 0 && (DAT_004be564 & 0x200)) {
        pOm->mModel.mFlag |= 0x200;
    }
    pChar = pCf->mpChar;
    if (pChar != 0) {
        move_value_get(pChar->mpSpline, pos, 0);
        pos[3] = 0.0f;
        sceVu0ApplyMatrix(pos, pChar->mModel.mMat, pos);
        if (!(pOf->mpCtrl->mFlag & 8)) {
            pChar->m4c8 = 4;
            pChar->mModel.mMat[3][0] = pOm->mpWmat[3][3][0] + pos[0];
            pChar->mModel.mMat[3][2] = pOm->mpWmat[3][3][2] + pos[2];
            pChar->mDir_y = pOf->mpCtrl->mDir_y;
            pChar->mModel.mMat[3][1] = pOm->mpWmat[3][3][1];
        } else if (((CHAR_STAT *)pOf->mpCtrl->mpFree->mpChar)->mOn != 0) {
            pChar->mModel.mMat[3][0] = pOm->mpWmat[3][3][0] + pos[0];
            pChar->mModel.mMat[3][2] = pOm->mpWmat[3][3][2] + pos[2];
            pChar->mDir_y = pOf->mpCtrl->mDir_y;
        }
        pChar->mModel.mFlag &= ~0x40;
        update_matrix(&pChar->mModel, 0);
        if (pChar->mpChain != 0 && pChar->mpWmat_p != 0) {
            if (!(DAT_004ea170 & 0x40000000)) {
                move(pChar->mpChain, &pChar->mModel, !(bool)(pChar->mFlag0 & 1), 0);
            } else {
                move(pChar->mpChain, &pChar->mModel, 1, 0);
            }
        }
        pChar->mModel.mFlag |= 0x40;
    }
    Vu0_make_matrix_Y(mat, pOm->mDir_y);
    for (count0 = 0; count0 < 2; count0++) {
        pEm = pCf->mpEm[count0];
        if (pEm != 0) {
            sceVu0ApplyMatrix(pos, mat, DAT_00459c70[pEm->mFree0]);
            sceVu0AddVector(pEm->mModel.mMat[3], pOm->mpWmat[0][3], pos);
            pEm->mDir_y = pOm->mDir_y;
            pEm->mModel.mFlag &= ~0x40;
            update_matrix(&pEm->mModel, 0);
            if (!(DAT_004ea170 & 0x40000000) && pEm->mpChain != 0 && pEm->mpWmat_p != 0 &&
                !(pEm->mModel.mFlag & 0x40)) {
                move(pEm->mpChain, &pEm->mModel, !(bool)(pEm->mFlag0 & 1), 0);
            }
            pEm->mModel.mFlag |= 0x40;
            if (pEm->mpChain != 0 && pEm->mpWmat_p != 0) {
                if (!(DAT_004ea170 & 0x40000000)) {
                    move(pEm->mpChain, &pEm->mModel, !(bool)(pEm->mFlag0 & 1), 0);
                } else {
                    move(pEm->mpChain, &pEm->mModel, 1, 0);
                }
            }
        }
    }
    if (!(pOf->mpCtrl->mFlag & 8) && !(DAT_004ea170 & 0x1000000)) {
        for (count0 = 0; count0 < 2; count0++) {
            pJnt = &pOm->mpJoint[count0];
            pWmat = &pOm->mpWmat[count0];
            sceVu0MulMatrix(*pWmat, *pJnt->mpParent_mat, pJnt->mMat);
        }
        for (count0 = 2; count0 < 4; count0++) {
            pJnt = &pOm->mpJoint[count0];
            pWmat = &pOm->mpWmat[count0];
            pWmat_p = pJnt->mpParent_mat;
            sceVu0SubVector((*pWmat)[2], (*pWmat_p)[3], (*pWmat)[3]);
            sceVu0Normalize((*pWmat)[2], (*pWmat)[2]);
            sceVu0OuterProduct((*pWmat)[0], (*pWmat)[1], (*pWmat)[2]);
            sceVu0Normalize((*pWmat)[0], (*pWmat)[0]);
            sceVu0OuterProduct((*pWmat)[1], (*pWmat)[2], (*pWmat)[0]);
            sceVu0Normalize((*pWmat)[1], (*pWmat)[1]);
        }
        Vu0_make_matrix_ZYX(mat, pOf->mRot0);
        pJnt = &pOm->mpJoint[4];
        pWmat = &pOm->mpWmat[4];
        sceVu0MulMatrix(*pWmat, *pJnt->mpParent_mat, pJnt->mMat);
        sceVu0MulMatrix(*pWmat, *pWmat, mat);
        if (pCf->mDisp0 > 0) {
            parts_disp_auto(&pOm->mModel, get_parts_no(&pOm->mModel, DAT_00459c30[om0a_type(pOm)]));
            parts_disp_auto(&pOm->mModel, get_parts_no(&pOm->mModel, DAT_00459c40[om0a_type(pOm)]));
            get_hit_work_adr(&pOm->mHit, 0)->mFlag = 1;
        } else {
            parts_disp_off(&pOm->mModel, get_parts_no(&pOm->mModel, DAT_00459c30[om0a_type(pOm)]));
            parts_disp_off(&pOm->mModel, get_parts_no(&pOm->mModel, DAT_00459c40[om0a_type(pOm)]));
            get_hit_work_adr(&pOm->mHit, 0)->mFlag = 0;
        }
        Vu0_make_matrix_ZYX(mat, pOf->mRot1);
        pJnt = &pOm->mpJoint[5];
        pWmat = &pOm->mpWmat[5];
        sceVu0MulMatrix(*pWmat, *pJnt->mpParent_mat, pJnt->mMat);
        sceVu0MulMatrix(*pWmat, *pWmat, mat);
        if (pCf->mDisp1 > 0) {
            parts_disp_auto(&pOm->mModel, get_parts_no(&pOm->mModel, DAT_00459c50[om0a_type(pOm)]));
            parts_disp_auto(&pOm->mModel, get_parts_no(&pOm->mModel, DAT_00459c60[om0a_type(pOm)]));
            get_hit_work_adr(&pOm->mHit, 1)->mFlag = 1;
        } else {
            parts_disp_off(&pOm->mModel, get_parts_no(&pOm->mModel, DAT_00459c50[om0a_type(pOm)]));
            parts_disp_off(&pOm->mModel, get_parts_no(&pOm->mModel, DAT_00459c60[om0a_type(pOm)]));
            get_hit_work_adr(&pOm->mHit, 1)->mFlag = 0;
        }
        for (count0 = 0; count0 < 2; count0++) {
            pEm = pCf->mpEm[count0];
            if (pEm != 0) {
                sceVu0CopyMatrix(pOm->mpWmat[DAT_004b0de0[pOm->mFree0][0] + count0], pEm->mpWmat[8]);
            }
        }
        for (count0 = 0; count0 < 2; count0++) {
            pEm = pCf->mpEm[count0];
            if (pEm != 0) {
                jnt = DAT_004b0de0[pOm->mFree0][1] + count0;
                Vu0CopyMatrixMove(pOm->mpWmat[jnt], pEm->mpWmat[10]);
            }
        }
        pChar = pCf->mpChar;
        if (pChar != 0) {
            dir[0] = pOm->mDir_y;
            dir[1] = pOm->mDir_y;
            dir[2] = 0;
            Vu0_make_matrix_XYZ(mat, dir);
            jnt = DAT_004b0de0[pOm->mFree0][2];
            sceVu0CopyMatrix(pOm->mpWmat[jnt], mat);
            sceVu0CopyVector(pOm->mpWmat[jnt][3], pChar->mpWmat[20][3]);
        }
    }
    for (count0 = 0; count0 < 11; count0++) {
        pJnt = &pOm->mpJoint[count0];
        pWmat = &pOm->mpWmat[count0];
        sceVu0MulMatrix(pOm->mpWmat_p[count0], *pWmat, pJnt->mLmat);
    }
}

#endif
