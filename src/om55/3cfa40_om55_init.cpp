// Recovered from om55.cpp: om55_init at 0x3cfa40, 368 bytes.
// big10 clean C

// Recovered from om55.cpp: om55_init at 0x3cfa40.
// Allocates om55's per-vertex work (128 bytes per vertex); without memory
// it switches itself off. Otherwise registers a 90-radius hit capsule on
// joint matrix 1 (100 damage and power) and its push-out box, weight 100.

#ifndef RECOVERED_OM55_INIT_CPP
#define RECOVERED_OM55_INIT_CPP

class classOBJ_MODEL;
class classWORK_CORE;

class classHEAP {
public:
    void *malloc(unsigned int size, int align);
};

struct HIT_WORK {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x67];
    short mDamage;                  // +0x68
    unsigned char _pad_6a[2];
    short mPower;                   // +0x6c
    unsigned char _pad_6e[2];
    unsigned long mAttr;            // +0x70
    unsigned char _pad_78[8];
    unsigned char mHit_type;        // +0x80
};

class classADJ_OBJ {
public:
    void init(classWORK_CORE *pWork, int num, unsigned int attr);
    void work_set(float (*size)[4], float (*mat)[4][4], float (*offset)[4]);
};

class classHIT {
public:
    HIT_WORK *init(classOBJ_MODEL *pParent, int work_num);
    HIT_WORK *hit_work_set(int id, int group, int hit_id, float (*pMat)[4][4], float (*pOfs0)[4], float (*pOfs1)[4], float rad0, float rad1, int hit_num, float time_div);
    HIT_WORK *get_hit_work_adr(int id);
};

class classMODEL {
public:
    unsigned char _pad_0[0x6a];
    unsigned short mVtx_num;        // +0x6a
    unsigned char _pad_6c[0x24];
    float (*mpWmat)[4][4];          // +0x90
    unsigned char _pad_94[0x1c];
};

struct OM55_FREE {
    void *mpWork;                   // +0x0
};

class classOM {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x38];
    classMODEL mModel;              // +0x50
    unsigned char _pad_100[0x170];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0xe];
    classADJ_OBJ mAdj_obj;          // +0x280
    unsigned char _pad_281[0x83];
    short mWeight;                  // +0x304
    unsigned char _pad_306[0x12a];
    classHIT mHit;                  // +0x430
    unsigned char _pad_431[0x34f];
    unsigned char mOm_free[32];     // +0x780
};

extern classHEAP DAT_004bd6c0;
extern float DAT_00485350[4];
extern float DAT_00485360[4];
extern float DAT_00485370[4];
extern float DAT_00485380[4];

void om55_init(classOM *pOm)
{
    OM55_FREE *pOf;
    classMODEL *pMod;

    pOf = (OM55_FREE *)pOm->mOm_free;
    pMod = &pOm->mModel;
    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mTimer0 = 0;
    pOf->mpWork = DAT_004bd6c0.malloc(pMod->mVtx_num << 7, 16);
    if (pOf->mpWork == 0) {
        pOm->mRno0 = 2;
        pOm->mRno1 = 0;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
        return;
    }
    pOm->mHit.init((classOBJ_MODEL *)pOm, 1);
    pOm->mHit.hit_work_set(0, 9, (int)pOm, pMod->mpWmat + 1, (float (*)[4])DAT_00485370,
                           (float (*)[4])DAT_00485380, 90.0f, 90.0f, 3, 1.0f);
    pOm->mHit.get_hit_work_adr(0)->mAttr = (unsigned long)0xa800000 << 32;
    pOm->mHit.get_hit_work_adr(0)->mDamage = 100;
    pOm->mHit.get_hit_work_adr(0)->mPower = 100;
    pOm->mHit.get_hit_work_adr(0)->mHit_type = 5;
    pOm->mAdj_obj.init((classWORK_CORE *)pOm, 1, 12386);
    pOm->mAdj_obj.work_set((float (*)[4])DAT_00485350, pMod->mpWmat, (float (*)[4])DAT_00485360);
    pOm->mWeight = 100;
}

#endif
