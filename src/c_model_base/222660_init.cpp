// Recovered from c_model_base.cpp: init at 0x222660, 560 bytes.
// init

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

// Recovered from c_model_base.cpp: classMODEL_BASE::init at 0x222660, 560
// bytes. Sets up a model from its data: the attribute, a unit direction
// matrix, the part count, model type and texture handle, a 400 unit
// bounding radius, unit scales and cleared display masks. It maps the
// model data, lets the model type lay out its work in the buffer (a
// virtual call), sets every joint's matrix in both buffers to the unit
// matrix and both light matrices to the defaults, and points the centre at
// the root's position. Returns the end of the work it used.

#include "include/vu0.h"

class classTEX_HANDLE;
class QWORD;

struct MOD_HEAD {
    unsigned short mParts_num;     // +0x00
    unsigned short mJnt_num;       // +0x02
    unsigned char _pad_4[0x2a - 4];
    unsigned char mMod_type;       // +0x2a
};

class classMODEL_BASE {
public:
    unsigned int mAttribute;           // +0x000
    unsigned int mAttribute_old;       // +0x004
    unsigned char _pad_8[8];
    float mDir_mat[4][4];              // +0x010
    float mOld[4];                     // +0x050
    short mDir_x;                      // +0x060
    short mDir_y;
    short mDir_z;
    short mDir_w;
    unsigned short mParts_num;         // +0x068
    unsigned short mJnt_num;
    unsigned char * mpJnt_parent;
    unsigned char * mpJnt_info;
    float (*mpJnt_offset)[4];
    MOD_HEAD * mpMod;                  // +0x078
    void * mpParts;
    void * mpJnt;
    float mCenter_r;                   // +0x084
    float (*mpCenter)[4];              // +0x088
    classTEX_HANDLE * mpTex_handle;    // +0x08c
    float (*mpWmat)[4][4];             // +0x090
    unsigned char _pad_94[12];
    float mModelMask[4][4];            // +0x0a0
    unsigned __int128 mParts_disp_on;   // +0x0e0
    unsigned __int128 mParts_disp_off;  // +0x0f0
    float mScale[4];                   // +0x100
    float mScale_inv[4];               // +0x110
    classMODEL_BASE * mpOya_model;     // +0x120
    float (*mpScale)[4];
    unsigned int mParts_disp_attr;
    unsigned int mParts_disp_old;
    unsigned char mFade_alpha;         // +0x130
    unsigned char mDisp_status;
    unsigned char mDisp_kind;
    unsigned char mDisp_kind_num;
    unsigned char _pad_134[12];
    unsigned char mUnique_id;          // +0x140
    unsigned char mRarm_jnt_no;
    unsigned char mLarm_jnt_no;
    unsigned char mDisp_timer;
    float mCover_rate;
    QWORD * mpTag_start;
    QWORD * mpTag_end;
    QWORD * mpTag_end_ex;
    void * mpFt;
    void * mpFenv;
    float (*mpLc)[4][4];
    float (*mpLv)[4][4];
    float (*mpWnmat)[4][4];
    QWORD * mpTag_start_wb[2];         // +0x168
    QWORD * mpTag_end_wb[2];
    void * mpFt_wb[2];
    void * mpFenv_wb[2];
    float (*mpLc_wb[2])[4][4];         // +0x188
    float (*mpLv_wb[2])[4][4];         // +0x190
    float (*mpWnmat_wb[2])[4][4];      // +0x198
    QWORD * mVu_code_tbl;              // +0x1a0
    unsigned char mMod_type;           // +0x1a4
    unsigned char mUnit_disp_flag;     // +0x1a5
    unsigned char mdummy[10];
    virtual unsigned char * set_work(unsigned char * pBuf);
    unsigned char * init(MOD_HEAD * pMod, classTEX_HANDLE * pTex_handle, unsigned char * pBuf, unsigned int attr);
};

extern float DAT_004d3af0[4][4] __attribute__((section(".data")));
extern float DAT_004d3a30[4][4] __attribute__((section(".data")));
extern float DAT_004d39f0[4][4] __attribute__((section(".data")));

extern "C" void Mod_mapping(MOD_HEAD *);

unsigned char * classMODEL_BASE::init(MOD_HEAD * pMod, classTEX_HANDLE * pTex_handle, unsigned char * pBuf, unsigned int attr)
{
    int i;
    int j;

    mAttribute = attr;
    mAttribute_old = attr;
    sceVu0CopyMatrix(mDir_mat, DAT_004d3af0);
    *(unsigned long *)&mDir_x = 0;
    mParts_num = pMod->mParts_num;
    mpMod = pMod;
    mMod_type = pMod->mMod_type;
    mpTex_handle = pTex_handle;
    mCenter_r = 400.0f;
    mpWmat = 0;
    mScale[0] = 1.0f;
    mScale[1] = 1.0f;
    mScale[2] = 1.0f;
    mScale[3] = 1.0f;
    mScale_inv[0] = 1.0f;
    mScale_inv[1] = 1.0f;
    mScale_inv[2] = 1.0f;
    mScale_inv[3] = 1.0f;
    mParts_disp_on = 0;
    mParts_disp_off = 0;
    *(unsigned __int128 *)&mpOya_model = 0;
    *(unsigned int *)&mFade_alpha = 0;
    mUnit_disp_flag = 1;
    Mod_mapping(pMod);
    pBuf = set_work(pBuf);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < pMod->mJnt_num; j++) {
            Vu0CopyMatrixMove(mpWnmat_wb[i][j], DAT_004d3af0);
        }
        Vu0CopyMatrixMove(*mpLv_wb[i], DAT_004d3a30);
        Vu0CopyMatrixMove(*mpLc_wb[i], DAT_004d39f0);
    }
    mpCenter = (float (*)[4])mpWmat[0][3];
    return pBuf;
}

#endif
