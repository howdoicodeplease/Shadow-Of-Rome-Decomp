// Recovered from om54.cpp: om54_init at 0x3f0f30, 224 bytes.
// om54_init matched (group2)

#ifndef RECOVERED_OM54_INIT_CPP
#define RECOVERED_OM54_INIT_CPP

// om54_init at 0x3f0f30 (om54.cpp).

class classWORK_CORE;
struct ADJ_OBJ_WORK;

class classMODEL {
public:
    unsigned int mAttribute;        // +0x0
};

class classADJ_OBJ {
public:
    unsigned char _pad_0[4];
};

struct OM54_TBL {
    unsigned char _pad_0[3];
    unsigned char mJnt;             // +0x3
    unsigned char _pad_4[2];
    unsigned short mLife;           // +0x6
    unsigned int mAttr;             // +0x8
    unsigned char _pad_c[4];
    float mSize[4];                 // +0x10
    float mOfs[4];                  // +0x20
};

struct OM54_FREE {
    unsigned char _pad_0[4];
    OM54_TBL * mpTbl;               // +0x4
};

class classOM {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x50 - 0x18];
    classMODEL mModel;              // +0x50
    unsigned char _pad_54[0xe0 - 0x54];
    float (*mpMat)[4][4];           // +0xe0
    unsigned char _pad_e4[0x270 - 0xe4];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x280 - 0x272];
    classADJ_OBJ mAdj;              // +0x280
    unsigned char _pad_284[0x304 - 0x284];
    short mWeight;                  // +0x304
    unsigned char _pad_306[0x380 - 0x306];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    unsigned char _pad_384[0x780 - 0x384];
    unsigned char mOm_free[32];     // +0x780
};

extern OM54_TBL DAT_00493fe0;

extern "C" void set_parts_disp(classMODEL *, classWORK_CORE *);
extern "C" void parts_disp_change(classMODEL *, int, int);
extern "C" ADJ_OBJ_WORK * init(classADJ_OBJ *, classWORK_CORE *, int, unsigned int);
extern "C" ADJ_OBJ_WORK * work_set(classADJ_OBJ *, void *, void *, void *);

void om54_init(classOM * pOm)
{
    OM54_FREE * pOf;
    classMODEL * pMod;

    pOf = (OM54_FREE *)pOm->mOm_free;
    pMod = &pOm->mModel;
    pMod->mAttribute |= 0x1800;
    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mTimer0 = 0;
    set_parts_disp(pMod, (classWORK_CORE *)pOm);
    parts_disp_change(pMod, 0, 21);
    pOf->mpTbl = &DAT_00493fe0;
    init(&pOm->mAdj, (classWORK_CORE *)pOm, 1, pOf->mpTbl->mAttr);
    work_set(&pOm->mAdj, pOf->mpTbl->mSize, pOm->mpMat[pOf->mpTbl->mJnt], pOf->mpTbl->mOfs);
    pOm->mWeight = 10;
    pOm->mLife_max = pOf->mpTbl->mLife;
    pOm->mLife = pOf->mpTbl->mLife;
}

#endif
