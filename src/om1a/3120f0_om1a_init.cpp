// Recovered from om1a.cpp: om1a_init at 0x3120f0, 740 bytes.
// big10 clean C

#ifndef RECOVERED_OM1A_INIT_CPP
#define RECOVERED_OM1A_INIT_CPP

// om1a_init  0x3120f0  (740 bytes)
// from om1a.cpp.  Sets up a breakable box: model, hit work, the four screen
// adjust cubes of its sides and the attack attribute hit, plus its life.

class classOBJ_MODEL;
class classWORK_CORE;

struct ADJ_SCR_PRIM_HANDLE {
    char pad[0xc];
};

struct HIT_WORK {
    unsigned char _pad_0[0x70];
    unsigned long mAttr;            // +0x70
};

struct ACT_ATR_PARAM {
    unsigned char _pad_0[0x10];
    void *pOwner;                   // +0x10
};

class classMODEL {
public:
    unsigned int mAttr;             // +0x0
    void parts_disp_change(int, int);
};

class classHIT {
public:
    void init(classOBJ_MODEL *, int);
    HIT_WORK *hit_work_set(int, int, int, float (*)[4][4], float (*)[4], float (*)[4], float, float, int, float);
    HIT_WORK *get_hit_work_adr(int);
};

class classADJ_SCR_MAN {
public:
    unsigned int add_cube_model(classWORK_CORE *, ADJ_SCR_PRIM_HANDLE *, float *, int, float *, float *, int, int);
};

class classACT_ATR {
public:
    ACT_ATR_PARAM *hit_set(unsigned char, unsigned char, classOBJ_MODEL *, float *, void *, short, short, short, unsigned short);
};

struct OM1A_FREE {
    float *pWork;                   // +0x0
    void *pHandle;                  // +0x4
    unsigned char mEntry;           // +0x8
    unsigned char _pad_9[3];
    ACT_ATR_PARAM *pAp;             // +0xc
};

class classOM {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x2
    unsigned char _pad_3[0x14 - 3];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char mType;            // +0x18
    unsigned char _pad_19[0x50 - 0x19];
    classMODEL mModel;              // +0x50
    unsigned char _pad_54[0x90 - 0x54];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mRot_y;                   // +0xb2
    unsigned char _pad_b4[0xe0 - 0xb4];
    float (*mpMatrix)[4][4];        // +0xe0
    unsigned char _pad_e4[0x270 - 0xe4];
    short m270;                     // +0x270
    unsigned char _pad_272[0x304 - 0x272];
    short m304;                     // +0x304
    unsigned char _pad_306[0x380 - 0x306];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    unsigned char _pad_384[0x430 - 0x384];
    classHIT mHit;                  // +0x430
    unsigned char _pad_431[0x76c - 0x431];
    ADJ_SCR_PRIM_HANDLE *mpHandle;  // +0x76c
    unsigned char _pad_770[0x780 - 0x770];
    unsigned int mFree[8];          // +0x780
};

extern float DAT_004b14a0[] __attribute__((section(".sdata")));
extern float DAT_00469fe0[][4];
extern float DAT_0046a000[][8];
extern float DAT_0046a040[][8][4];
extern classADJ_SCR_MAN DAT_004c8a60;
extern classACT_ATR DAT_004e8080;
extern char DAT_004a1060[];

extern "C" int printf(const char *, ...);

static inline void om1a_adj_entry(classOM *pOm, ADJ_SCR_PRIM_HANDLE *pHandle)
{
    OM1A_FREE *pOf = (OM1A_FREE *)pOm->mFree;

    if (!pOf->mEntry) {
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, &pHandle[0], pOm->mPos, pOm->mRot_y,
                                    DAT_0046a040[pOm->mType][0], DAT_0046a040[pOm->mType][1], 0, 0);
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, &pHandle[1], pOm->mPos, pOm->mRot_y,
                                    DAT_0046a040[pOm->mType][2], DAT_0046a040[pOm->mType][3], 0, 0);
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, &pHandle[2], pOm->mPos, pOm->mRot_y,
                                    DAT_0046a040[pOm->mType][4], DAT_0046a040[pOm->mType][5], 0, 0);
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, &pHandle[3], pOm->mPos, pOm->mRot_y,
                                    DAT_0046a040[pOm->mType][6], DAT_0046a040[pOm->mType][7], 0, 0);
        pOf->mEntry = 1;
    }
}

void om1a_init(classOM *pOm)
{
    OM1A_FREE *pOf;
    classMODEL *pMod;

    pOf = (OM1A_FREE *)pOm->mFree;
    pMod = &pOm->mModel;
    if (pOm->mId == 26)
        pOm->mType = 0;
    else
        pOm->mType = 1;
    pMod->mAttr |= 4;
    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->m270 = 0;
    if (!pOm->mpHandle) {
        pOm->mRno0 = 1;
        pOm->mRno1 = 2;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
        return;
    }
    pMod->parts_disp_change(0, 21);
    pOm->mHit.init((classOBJ_MODEL *)pOm, 1);
    pOm->mHit.hit_work_set(0, 5, (int)pOm, pOm->mpMatrix, &DAT_00469fe0[pOm->mType], &DAT_00469fe0[pOm->mType],
                           DAT_004b14a0[pOm->mType], DAT_004b14a0[pOm->mType], 1, 1.0f);
    pOm->mHit.get_hit_work_adr(0)->mAttr = 0x0a20000000000000;
    if (!pOm->mpHandle) {
        pOm->mRno0 = 1;
        pOm->mRno1 = 2;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
        return;
    }
    om1a_adj_entry(pOm, pOm->mpHandle);
    pOf->pAp = DAT_004e8080.hit_set(2, 14, (classOBJ_MODEL *)pOm, &DAT_0046a000[pOm->mType][0],
                                    &DAT_0046a000[pOm->mType][4], 0, 0, 0, 17);
    if (!pOf->pAp)
        printf(DAT_004a1060);
    else
        pOf->pAp->pOwner = pOm;
    pOm->m304 = 10;
    pOm->mLife = 100;
    pOm->mLife_max = 100;
}

#endif
