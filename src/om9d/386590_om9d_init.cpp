// Recovered from om9d.cpp: om9d_init at 0x386590, 416 bytes.
// exact; default-first switch for the beq+nop shape

#ifndef RECOVERED_OM9D_INIT_CPP
#define RECOVERED_OM9D_INIT_CPP

// om9d_init (0x386590): om85_init cousin; sets the swing start from the
// object's side and registers one cube hit model.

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

class classMODEL {
public:
    unsigned int mAttribute;        // +0x0
    unsigned char _pad_4[0x3c];
    float mPos[4];                  // +0x40
    float mOld[4];                  // +0x50
    short mDir_x;                   // +0x60
    short mDir_y;                   // +0x62
    unsigned char _pad_64[0x4c];

    void parts_disp_change(int, int);
};

struct OM9D_DATA {
    unsigned char _pad_0[0x60];
    float mRad0[4];                 // +0x60
    float mRad1[4];                 // +0x70
    unsigned char _pad_80[0x80 - 0x80];
};

struct OM9D_FREE {
    OM9D_DATA *mpData;              // +0x0
    float mSpd;                     // +0x4
    float mAcc;                     // +0x8
    short mDir;                     // +0xc
    unsigned short mDir_spd;        // +0xe
    int mAdd_flag;                  // +0x10
};

class classOM {
public:
    unsigned char _pad_0[2];
    unsigned char mType;            // +0x2
    unsigned char _pad_3[0x11];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char mFree0;           // +0x18
    unsigned char mFree1;           // +0x19
    unsigned char _pad_1a[0x36];
    classMODEL mModel;              // +0x50
    unsigned char _pad_100[0x170];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x304 - 0x272];
    short mWeight;                  // +0x304
    unsigned char _pad_306[0x3a2 - 0x306];
    short m3a2;                     // +0x3a2
    unsigned char _pad_3a4[0x76c - 0x3a4];
    ADJ_SCR_PRIM_HANDLE *mpFree;    // +0x76c
    unsigned char _pad_770[0x10];
    unsigned char mOm_free[32];     // +0x780
};

extern classADJ_SCR_MAN DAT_004c8ad0;
extern int DAT_00459e70[];
extern OM9D_DATA DAT_0045a300[];

static inline void om9d_adj_add(classOM *pOm)
{
    OM9D_FREE *pOf = (OM9D_FREE *)pOm->mOm_free;

    if (pOf->mAdd_flag == 0) {
        DAT_004c8ad0.add_cube_model((classWORK_CORE *)pOm, pOm->mpFree, pOm->mModel.mPos,
                                    pOm->mModel.mDir_y, pOf->mpData->mRad0, pOf->mpData->mRad1, 16, 0);
        pOf->mAdd_flag = 1;
    }
}

void om9d_init(classOM *pOm)
{
    OM9D_FREE *pOf = (OM9D_FREE *)pOm->mOm_free;
    classMODEL *pMod = &pOm->mModel;

    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mTimer0 = 0;
    if (pOm->mpFree == 0) {
        pOm->mRno0 = 1;
        pOm->mRno1 = 2;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
        return;
    }
    pMod->mAttribute |= 4;
    pMod->parts_disp_change(0, 21);
    pOm->mWeight = 10;
    if (pOm->mFree0 == 0) {
        switch (pOm->mFree1) {
        default:
            pOf->mSpd = 330.0f;
            pOf->mAcc = 10.0f;
            break;
        case 1:
            pOf->mSpd = -330.0f;
            pOf->mAcc = -10.0f;
            break;
        }
        pOf->mDir = pOm->m3a2;
    } else {
        if (pOm->mFree1 != 1) {
            pOf->mDir = pOm->m3a2 - 1024;
            pOf->mDir_spd = 2;
        } else {
            pOf->mDir = pOm->m3a2 + 1024;
            pOf->mDir_spd = -2;
        }
        pOf->mSpd = 0.0f;
    }
    pOf->mpData = &DAT_0045a300[DAT_00459e70[pOm->mType]];
    om9d_adj_add(pOm);
}

#endif
