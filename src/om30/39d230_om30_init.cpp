// Recovered from om30.cpp: om30_init at 0x39d230, 440 bytes.
// group2: om30_init (om39_init template + explode buffer)

// om30_init at 0x39d230, 440 bytes.

#ifndef RECOVERED_OM30_INIT_CPP
#define RECOVERED_OM30_INIT_CPP

class classOBJ_MODEL;
class classWORK_CORE;

struct HIT_WORK {
    unsigned char _pad_0[0x70];
    unsigned long mAttr;            // +0x70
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

class classLOCKON {
public:
    void init(classOBJ_MODEL *pParent, int work_num);
    void lockon_work_set(int id, unsigned char type, unsigned char jnt, float (*pMat)[4][4], float (*pOfs)[4], float rad);
};

class classMODEL {
public:
    unsigned int mFlag;             // +0x0
    unsigned char _pad_4[0x6a - 4];
    unsigned short mJnt_num;        // +0x6a
    unsigned char _pad_6c[0x90 - 0x6c];
    float (*mpWmat)[4][4];          // +0x90
    unsigned char _pad_94[0x1c];
    void parts_disp_change(int no, int ctrl);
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
    unsigned char _pad_306[0x7a];
    short mReach0;                  // +0x380
    short mReach1;                  // +0x382
    unsigned char _pad_384[0xac];
    classHIT mHit;                  // +0x430
    unsigned char _pad_431[0xb];
    classLOCKON mLockon;            // +0x43c
    unsigned char _pad_43d[0x780 - 0x43d];
    unsigned char mOm_free[32];     // +0x780
};

struct OM30_FREE {
    float *mpExplode;               // +0x0
};

class classHEAP {
public:
    unsigned int *malloc(unsigned int size, int align);
};

extern classHEAP DAT_004bd6c0;
extern unsigned int DAT_004ea16c;
extern float DAT_00481d30[4];
extern float DAT_00481d40[4];
extern float DAT_00481d50[4];
extern float DAT_0055fcb0[4];

int Om_explode_init(classMODEL *, float *, unsigned int, unsigned int, short, short, float, float, unsigned int);

void om30_init(classOM *pOm)
{
    OM30_FREE *pOf;
    classMODEL *pMod;

    pOf = (OM30_FREE *)pOm->mOm_free;
    pMod = &pOm->mModel;
    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mTimer0 = 0;
    if (DAT_004ea16c & 0x40000000)
        pMod->mFlag |= 4;
    pOf->mpExplode = (float *)DAT_004bd6c0.malloc(pMod->mJnt_num << 7, 16);
    if (pOf->mpExplode == 0) {
        pOm->mRno0 = 2;
        pOm->mRno1 = 0;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
        return;
    }
    Om_explode_init(pMod, pOf->mpExplode, 1, pMod->mJnt_num - 1, 0, 4095, 3.8f, -0.8f, 0x95600ff);
    pOm->mHit.init((classOBJ_MODEL *)pOm, 1);
    pOm->mHit.hit_work_set(0, 5, (int)pOm, pMod->mpWmat, (float (*)[4])DAT_00481d30,
                           (float (*)[4])DAT_00481d40, 37.5f, 37.5f, 9, 1.0f);
    pOm->mHit.get_hit_work_adr(0)->mAttr = (unsigned long)0xa200000 << 32;
    pMod->parts_disp_change(0, 21);
    pOm->mAdj_obj.init((classWORK_CORE *)pOm, 1, 12320);
    pOm->mAdj_obj.work_set((float (*)[4])DAT_00481d50, 0, (float (*)[4])DAT_0055fcb0);
    pOm->mWeight = 1000;
    pOm->mReach0 = 600;
    pOm->mReach1 = 600;
    pMod->mFlag |= 0x40000;
}

#endif
