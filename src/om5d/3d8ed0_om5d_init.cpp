// Recovered from om5d.cpp: om5d_init at 0x3d8ed0, 512 bytes.
// om5d_init: i << 1 index keeps the counters as indices; hit-off loop is an inline

#ifndef RECOVERED_OM5D_INIT_CPP
#define RECOVERED_OM5D_INIT_CPP

// om5d_init (0x3d8ed0): sets up object 5d. Picks its hit damage from the
// table by difficulty, chooses three spheres of radius 100 (or one of 110
// when mFree1 is set) along the point table, registers them as hit works
// on the model matrix and then clears their active flags.

struct HIT_WORK {
    unsigned char mFlag;            // +0x00
    unsigned char _pad_1[0x68 - 1];
    unsigned short mType;           // +0x68
    unsigned char _pad_6a[0x70 - 0x6a];
    unsigned long mAttr;            // +0x70
    unsigned char _pad_78[0x80 - 0x78];
    unsigned char mHit_flag;        // +0x80
    unsigned char _pad_81;
    unsigned short mDamage;         // +0x82
    unsigned char _pad_84[0xb0 - 0x84];
    unsigned long mAttr2;           // +0xb0
};

class classOBJ_MODEL;

class classHIT {
public:
    void init(classOBJ_MODEL *, int);
    void hit_work_set(int, int, int, float (*)[4][4], float (*)[4], float (*)[4], float, float, int, float);
    HIT_WORK * get_hit_work_adr(int);
};

struct OM5D_FREE {
    unsigned char _pad_0[4];
    float (*pPos)[4];               // +0x04
    float r;                        // +0x08
    unsigned short damage;          // +0x0c
    unsigned char num;              // +0x0e
};

struct OM_MODEL {
    unsigned char _pad_0[0x90];
    float (*mpMtx)[4][4];           // +0x90 (+0xe0)
};

class classOM {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18;
    unsigned char mFree1;           // +0x19
    unsigned char _pad_1a[0x50 - 0x1a];
    OM_MODEL mModel;                // +0x50
    unsigned char _pad_e4[0x270 - 0xe4];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x304 - 0x272];
    short mWeight;                  // +0x304
    unsigned char _pad_306[0x430 - 0x306];
    classHIT mHit;                  // +0x430
    unsigned char _pad_431[0x780 - 0x431];
    OM5D_FREE mFree;                // +0x780
};

extern unsigned short DAT_004b1908[] __attribute__((section(".sdata")));
extern unsigned char DAT_004be304;
extern float DAT_00485800[][4];
extern float DAT_00485860[][4];

inline void om5d_hit_off(classOM * pOm)
{
    OM5D_FREE * pFree = &pOm->mFree;
    int i;

    for (i = 0; i < pFree->num; i++) {
        pOm->mHit.get_hit_work_adr(i)->mFlag = 0;
    }
}

void om5d_init(classOM * pOm)
{
    OM5D_FREE * pFree = &pOm->mFree;
    OM_MODEL * pModel = &pOm->mModel;
    int i;

    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mTimer0 = 0;
    pFree->damage = DAT_004b1908[DAT_004be304];
    if (pOm->mFree1) {
        pFree->num = 1;
        pFree->pPos = DAT_00485860;
        pFree->r = 110.0f;
    } else {
        pFree->num = 3;
        pFree->pPos = DAT_00485800;
        pFree->r = 100.0f;
    }
    pOm->mHit.init((classOBJ_MODEL *)pOm, pFree->num);
    for (i = 0; i < pFree->num; i++) {
        pOm->mHit.hit_work_set(i, 9, (int)pOm, pModel->mpMtx, &pFree->pPos[i << 1], &pFree->pPos[(i << 1) + 1],
                               pFree->r, pFree->r, 3, 1.0f);
        pOm->mHit.get_hit_work_adr(i)->mAttr = 0x30000240000UL;
        pOm->mHit.get_hit_work_adr(i)->mAttr2 = 0;
        pOm->mHit.get_hit_work_adr(i)->mType = 1;
        pOm->mHit.get_hit_work_adr(i)->mHit_flag = 0;
        pOm->mHit.get_hit_work_adr(i)->mDamage = pFree->damage;
    }
    om5d_hit_off(pOm);
    pOm->mWeight = 1;
}

#endif
