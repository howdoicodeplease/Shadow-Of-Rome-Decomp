// Recovered from om04.cpp: om04_explode at 0x1e53e0, 424 bytes.
// big10 clean C

// Recovered from om04.cpp: om04_explode at 0x1e53e0, 424 bytes.

#ifndef RECOVERED_OM04_EXPLODE_CPP
#define RECOVERED_OM04_EXPLODE_CPP

// Recovered from om04.cpp: om04_explode at 0x1e53e0, 424 bytes.
// Breaks the object apart: on the first frame it drops its lock-on, takes
// its collision out of the adjust-screen managers, lifts its route block
// and deletes its hit; then it moves the pieces (joints 2..) until they
// settle, rebuilding the matrices of joints 6 and up each frame.

struct _JNT_WK {
    unsigned char _pad_0[224];
};

struct ACT_ATR_PARAM;
struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[0xc];
};

class classLOCKON {
public:
    void free();
};

class classADJ_SCR_MAN {
public:
    void remove_add_model(ADJ_SCR_PRIM_HANDLE *pHandle);
};

class classWORLD_ROUTE {
public:
    void area_rect_suspend_set(int area, int no, float (*mat)[4], float *min, float *max);
};

class classACT_ATR {
public:
    void hit_delete(ACT_ATR_PARAM *pParam);
};

class classMODEL {
public:
    unsigned char _pad_0[0x6a];
    unsigned short mJnt_num;            // +0x6a
    unsigned char _pad_6c[0x80 - 0x6c];
    _JNT_WK *mpJnt;                     // +0x80
};

struct OM04_FREE {
    unsigned char _pad_0[8];
    float *mpParam;                     // +0x8
    ACT_ATR_PARAM *mpHit;               // +0xc
    unsigned char mAdj_flag;            // +0x10
};

class classOM {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;                // +0x14
    unsigned char mRno1;                // +0x15
    unsigned char mRno2;                // +0x16
    unsigned char mRno3;                // +0x17
    unsigned char _pad_18[0x50 - 0x18];
    classMODEL mModel;                  // +0x50
    unsigned char _pad_d4[0xe0 - 0xd4];
    float (*mpWmat)[4];                 // +0xe0
    unsigned char _pad_e4[0x28c - 0xe4];
    unsigned int mAttr;                 // +0x28c
    unsigned char _pad_290[0x43c - 0x290];
    classLOCKON mLockon;                // +0x43c
    unsigned char _pad_43d[0x4cd - 0x43d];
    signed char mMuteki;                // +0x4cd
    unsigned char _pad_4ce[0x76c - 0x4ce];
    ADJ_SCR_PRIM_HANDLE *mpPrim;        // +0x76c
    unsigned char _pad_770[0x780 - 0x770];
    OM04_FREE mFree;                    // +0x780
};


extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern classWORLD_ROUTE DAT_00526f50;
extern classACT_ATR DAT_004e8080;
extern "C" int Om_explode_move(classMODEL *, float *, unsigned int, unsigned int);
extern "C" void Om_jnt_make_matrix(_JNT_WK *);

static inline void om04_adj_remove(classOM *pOm)
{
    OM04_FREE *pW = &pOm->mFree;
    if (pOm->mFree.mAdj_flag && pOm->mpPrim) {
        DAT_004c8a60.remove_add_model(pOm->mpPrim);
        DAT_004c8ad0.remove_add_model(pOm->mpPrim + 1);
        pW->mAdj_flag = 0;
    }
}

void om04_explode(classOM *pOm)
{
    classMODEL *pMod;
    _JNT_WK *pJnt;
    OM04_FREE *pOf;
    int i;
    int ret;

    pMod = &pOm->mModel;
    pJnt = pMod->mpJnt;
    pOf = &pOm->mFree;
    pOm->mMuteki = 1;
    switch (pOm->mRno3) {
    case 0:
        pOm->mRno3++;
        pOm->mLockon.free();
        om04_adj_remove(pOm);
        {
            float min[4];
            float max[4];
            min[0] = -97.0f;
            min[1] = 0.0f;
            min[2] = -12.0f;
            min[3] = 1.0f;
            max[0] = 97.0f;
            max[1] = 298.0f;
            max[2] = 12.0f;
            max[3] = 1.0f;
            DAT_00526f50.area_rect_suspend_set(0, -1, pOm->mpWmat, min, max);
        }
        if (pOf->mpHit) {
            DAT_004e8080.hit_delete(pOf->mpHit);
        }
    case 1:
        break;
    }
    ret = Om_explode_move(pMod, pOf->mpParam, 5, pMod->mJnt_num - 5);
    if (!ret) {
        pOm->mRno0 = 2;
        pOm->mRno1 = 0;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
    } else {
        pOm->mAttr |= 1;
    }
    for (i = 5; i < pMod->mJnt_num; i++)
        Om_jnt_make_matrix(&pJnt[i]);
}

#endif
