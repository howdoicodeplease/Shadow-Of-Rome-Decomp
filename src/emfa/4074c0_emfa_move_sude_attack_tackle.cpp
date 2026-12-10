class classWEAPON;

struct WEP {
    char pad0[0x4e8];
    unsigned long m4e8;
};

struct EMFA_FREE {
    classWEAPON *mpWep;             // +0x0
    int m4;
    float mDist;                    // +0x8
    short mc;
    short me;
    char pad10[0x16 - 0x10];
    unsigned char mLook;            // +0x16
    unsigned char m17;
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int);
    virtual void v2(int, int);
    unsigned int frame_no_get(unsigned int);
    unsigned int seq_get(unsigned int);
};

class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long mCondition;
    char pad1[0xb2 - 0x28];
    short mB2;
    char pad2[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion_spline;
    char pad3[0x51c - 0x220];
    WEP *m51c;
    WEP *m520;
    char pad524[0x738 - 0x524];
    unsigned char mEmnpc_rno0;
    unsigned char mEmnpc_rno1;
    unsigned char mEmnpc_rno2;
    unsigned char mEmnpc_rno3;
    char pad73c[0x9a0 - 0x73c];
    EMFA_FREE mFree;
};

extern unsigned int DAT_004ec270;

#define RAND_STEP() \
    (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void com_attack_param_set(classEMNPC_EX *);
extern "C" int Dir_ck(short, short, short);
extern "C" int Dir_move(short *, short, short);
classWEAPON *emfa_search_wep(classEMNPC_EX *pEm, float range, unsigned char type);

static unsigned char emfa_wep_type_ck(classEMNPC_EX *pEm)
{
    WEP *pWep_rh = pEm->m51c;
    WEP *pWep_lh = pEm->m520;
    unsigned char result;
    if (pWep_rh != 0) {
        if ((pWep_rh->m4e8 & (4UL << 48)) != 0)
            result = 3;
        else if ((pWep_rh->m4e8 & (8UL << 48)) != 0)
            result = 4;
        else
            result = 2;
    }
    else if (pWep_lh != 0)
        result = 1;
    else
        result = 0;
    return result;
}

static inline void emfa_mode_set(classEMNPC_EX *pEm, unsigned char mode)
{
    pEm->mFree.mLook = 0;
    pEm->mEmnpc_rno0 = mode;
    pEm->mEmnpc_rno1 = 0;
    pEm->mEmnpc_rno2 = 0;
    pEm->mEmnpc_rno3 = 0;
}

static inline unsigned char emfa_range_ck(classEMNPC_EX *pEm)
{
    EMFA_FREE *p = &pEm->mFree;
    unsigned char flag = 0;
    if (!(p->mDist <= 300.0f)) flag |= 1;
    if (Dir_ck(pEm->mB2, p->mc, 512)) flag |= 2;
    return flag;
}

unsigned char emfa_move_sude_attack_tackle(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree = &pEm->mFree;

    pEm->mCondition |= 0x40000000;
    switch (pEm->mEmnpc_rno2) {
    case 0:
        pFree->m17 = 0;
        pEm->mCondition |= 0x80000000UL;
        com_attack_param_init(pEm, 0, 2);
        com_wep_ex_motion_set(pEm, 4, 186);
        pEm->mpMotion_spline->v2(0xa47, 64);
        pEm->mEmnpc_rno2++;
        break;
    case 1:
        if (pEm->mpMotion_spline->frame_no_get(0) > 65) {
            classWEAPON *pWep;
            unsigned char flag;
            pWep = emfa_search_wep(pEm, 2000.0f, emfa_wep_type_ck(pEm));
            if (pWep) {
                pFree->mpWep = pWep;
                emfa_mode_set(pEm, 41);
                return 0;
            }
            flag = emfa_range_ck(pEm);
            if (!flag && RAND_STEP() % 100 < 30) {
                emfa_mode_set(pEm, 23);
                return 0;
            }
            pEm->mEmnpc_rno2++;
        }
    case 2:
        if (pEm->mpMotion_spline->v1(0) != 0)
            return 1;
        break;
    }
    com_attack_param_set(pEm);
    if ((pEm->mpMotion_spline->seq_get(0) & 0x800000) == 0)
        Dir_move(&pEm->mB2, pFree->mc, 96);
    return 0;
}
