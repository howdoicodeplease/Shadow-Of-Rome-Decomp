// Recovered from em06.cpp: Em06_damage_set at 0x2b2c30, 916 bytes.
// tooling clean C

#ifndef RECOVERED_EM06_DAMAGE_SET_CPP
#define RECOVERED_EM06_DAMAGE_SET_CPP

// Em06_damage_set at 0x2b2c30 (916 bytes, em06.cpp): damage reaction of the
// em06 charioteer for a damage id. Hits pick a damage motion by the side
// they came from, cheer the audience down and play a voice; the fall flags
// the stage when the chariot driver is down.

class classAUDIENCE {
public:
    void cheer_cnt_add(int a, int b, int c, unsigned char d);
};

class classAREA {
public:
    void voice_req(int no);
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[1];
    unsigned char m1;               // +0x1
    unsigned char _pad_2[0x90 - 2];
    float mPos[4];                  // +0x90
};

class classCOND_OBJ {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;       // +0x20
};

struct COND_LINK {
    unsigned char _pad_0[4];
    classCOND_OBJ *mpObj;           // +0x4
};

class classSTAGE {
public:
    unsigned char _pad_0[0x3a4];
    COND_LINK *mpLink;              // +0x3a4
};

struct EM06_FREE {
    unsigned char _pad_0[0xa];
    short mVoice_timer;             // +0xa
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[1];
    unsigned char m1;               // +0x1
    unsigned char m2;               // +0x2
    unsigned char _pad_3[0x17 - 3];
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x90 - 0x18];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0xe0 - 0xb4];
    float (*mpWmat)[4];             // +0xe0
    unsigned char _pad_e4[0x240 - 0xe4];
    int m240;                       // +0x240
    unsigned char _pad_244[0x3a6 - 0x244];
    short m3a6;                     // +0x3a6
    unsigned char _pad_3a8[0x468 - 0x3a8];
    unsigned short mDamage_dir;     // +0x468
    unsigned char _pad_46a[0x478 - 0x46a];
    classOBJ_MODEL *mpDamage_obj;   // +0x478
    unsigned char _pad_47c[0x665 - 0x47c];
    signed char m665;               // +0x665
    unsigned char _pad_666[0x6e8 - 0x666];
    unsigned int m6e8;              // +0x6e8
    unsigned char _pad_6ec[0x710 - 0x6ec];
    unsigned int m710;              // +0x710
    unsigned char _pad_714[0x71e - 0x714];
    signed char m71e;               // +0x71e
    unsigned char _pad_71f[0x738 - 0x71f];
    int m738;                       // +0x738
    unsigned char _pad_73c[0x75e - 0x73c];
    signed char m75e;               // +0x75e
    unsigned char _pad_75f[0x9a0 - 0x75f];
    EM06_FREE mFree;                // +0x9a0
};

extern classAUDIENCE DAT_004fe920;
extern classAREA DAT_004ea0d0;
extern classSTAGE *DAT_004b1d80 __attribute__((section(".sdata")));
extern int DAT_004b1d64 __attribute__((section(".sdata")));
extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

int Dir_base_get(float (*)[4], int);
short Dir_get(float, float, float, float);
int Dir_diff_get(int, int);
void Human_damage_set_prepare(classEMNPC_EX *);
extern "C" void Human_com_damage_set(classEMNPC_EX *, int, int, int, int, int);
void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);

int Em06_damage_set(classEMNPC_EX *pEm, int dmg_id)
{
    int dir0;
    int dir1;
    classOBJ_MODEL *pObj;
    EM06_FREE *pFree;

    pFree = &pEm->mFree;
    Human_damage_set_prepare(pEm);
    DAT_004fe920.cheer_cnt_add(-1, 0, -1, 64);
    pEm->m75e = -1;
    switch (dmg_id) {
    case 0:
        dir0 = Dir_base_get(pEm->mpWmat, pEm->mDamage_dir) ^ 1;
        Human_com_damage_set(pEm, 27, dir0, 0, 10, 0);
        pEm->m738 = 0;
        pEm->m240 = 0;
        pFree->mVoice_timer = (RAND_STEP() & 0x1f) + 40;
        DAT_004ea0d0.voice_req(0);
        pObj = pEm->mpDamage_obj;
        if (pObj && !pObj->m1 && (DAT_004b1d80->mpLink->mpObj->mCondition & 0x40000000))
            DAT_004b1d64 |= 8;
        break;
    case 1:
    case 2:
        dir1 = Dir_base_get(pEm->mpWmat, pEm->mDamage_dir) ^ 1;
        Human_com_damage_set(pEm, 28, dir1, 0, 30, 0);
        pEm->m738 = 0;
        pEm->m240 = 0;
        pFree->mVoice_timer = (RAND_STEP() & 0x1f) + 40;
        DAT_004ea0d0.voice_req(0);
        break;
    case 5:
        pEm->m71e = 3;
        Human_com_damage_set(pEm, 6, pEm->m665, 0, 10, 0);
        pEm->m738 = 0;
        break;
    case 15:
        pEm->m71e = 0;
        Human_com_damage_set(pEm, 2, 0, 0, -1, 0);
        pEm->m738 = 0;
        pEm->m710 &= ~4;
        if (!(pEm->m3a6 & 0x8000) && (pEm->m6e8 & 4)) {
            se_call_setid_com(0x100090f, (unsigned int)pEm, pEm->m1, pEm->m2, pEm->mPos, 0, 0, 0);
            pEm->m3a6 |= 0x8000;
        }
        break;
    case 16:
        break;
    case 8:
        Human_com_damage_set(pEm, 30, 0, 0, 10, 0);
        pEm->m738 = 0;
        break;
    case 9:
        Human_com_damage_set(pEm, 17, (Dir_base_get(pEm->mpWmat, pEm->mDamage_dir) ^ 1) | 0x80, 0, 10, 0);
        pEm->m738 = 0;
        break;
    case 6:
        pEm->m738 = 0x1000001;
        break;
    case 7:
        pEm->m738 = 1;
        break;
    case 128:
        DAT_004ea0d0.voice_req(0);
        pObj = pEm->mpDamage_obj;
        dir0 = 0;
        if (pObj)
            dir0 = Dir_diff_get(pEm->mDir_y, Dir_get(pEm->mPos[0], pEm->mPos[2], pObj->mPos[0], pObj->mPos[2]));
        pEm->mRno3 = dir0 > 0;
        break;
    }
    return 1;
}

#endif
