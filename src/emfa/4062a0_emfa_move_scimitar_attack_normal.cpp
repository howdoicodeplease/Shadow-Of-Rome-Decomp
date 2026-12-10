// Recovered from emfa.cpp: emfa_move_scimitar_attack_normal at 0x4062a0, 1128 bytes.
// fable2 clean C

// Recovered from emfa.cpp: emfa_move_scimitar_attack_normal at 0x4062a0, 1128 bytes.
// Scimitar combo of emfa: close in, four chained slashes timed by frame, then
// either back to mode 25 (hurt and still close) or the recovery.

#ifndef RECOVERED_EMFA_MOVE_SCIMITAR_ATTACK_NORMAL_CPP
#define RECOVERED_EMFA_MOVE_SCIMITAR_ATTACK_NORMAL_CPP

struct WEP_MODEL {
    unsigned char _pad_0[0xf0];
    float mPos[4];                         // +0xf0
};

class classWEAPON {
public:
    unsigned char _pad_0[0xe0];
    WEP_MODEL * mpModel;                   // +0xe0
};

struct EMFA_FREE {
    classWEAPON * mpWep;                   // +0x00
    int m4;
    float mDist;                           // +0x08
    short mc;                              // +0x0c
    short me;
    float m10;                             // +0x10
    unsigned char _pad_14[2];
    unsigned char mLook;                   // +0x16
    unsigned char m17;                     // +0x17
};

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
    unsigned char _pad_4[0x34 - 4];
    unsigned int m34;                      // +0x34
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;              // +0x020
    unsigned char _pad_28[8];
    unsigned long m30;                     // +0x030
    unsigned char _pad_38[0x90 - 0x38];
    float mPos[4];                         // +0x090
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                          // +0x0b2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE * mpMotion;         // +0x21c
    unsigned char _pad_220[0x380 - 0x220];
    short mLife_max;                       // +0x380
    short mLife;                           // +0x382
    unsigned char _pad_384[0x51c - 0x384];
    classWEAPON * mpWeapon[2];             // +0x51c
    unsigned char _pad_524[0x651 - 0x524];
    unsigned char mCom_attack_tame_flag;   // +0x651
    unsigned char _pad_652[0x738 - 0x652];
    unsigned char mEmnpc_rno0;             // +0x738
    unsigned char mEmnpc_rno1;             // +0x739
    unsigned char mEmnpc_rno2;             // +0x73a
    unsigned char mEmnpc_rno3;             // +0x73b
    unsigned char _pad_73c[0x9a0 - 0x73c];
    EMFA_FREE mFree;                       // +0x9a0
};

extern float DAT_004232f0[];
extern unsigned int DAT_004ec270;

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" void se_call(unsigned int, classEMNPC_EX *, float *, unsigned int, signed char, unsigned char);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" int com_wep_ex_motion_calc(classEMNPC_EX *, int);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void Set_tbl_efc_pos(int, int, int, float *);
extern "C" void Set_hit_particle(float *);
extern "C" int Dir_move(short *, short, short);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, int);
extern "C" void com_attack_param_set(classEMNPC_EX *);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);

static inline void emfa_mode_set(classEMNPC_EX *pEm, unsigned char mode)
{
    pEm->mFree.mLook = 0;
    pEm->mEmnpc_rno0 = mode;
    pEm->mEmnpc_rno1 = 0;
    pEm->mEmnpc_rno2 = 0;
    pEm->mEmnpc_rno3 = 0;
}

static inline unsigned char emfa_attack_ready(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree = &pEm->mFree;

    switch (pEm->mEmnpc_rno3) {
    case 0:
        pFree->m17 = 1;
        com_wep_ex_motion_set(pEm, com_wep_ex_motion_calc(pEm, 0), 0);
        pEm->mpMotion->set(0xa02, 64);
        pEm->mEmnpc_rno3++;
        break;
    case 1:
        if (pFree->mDist < 250.0f) {
            return 1;
        }
        if (pEm->mpMotion->end_check(0)) {
            break;
        }
        break;
    }
    Dir_move(&pEm->mDir_y, pFree->mc, 80);
    return 0;
}

static inline void emfa_attack_next(classEMNPC_EX *pEm, int no, int mot)
{
    pEm->mCondition |= 0x80000000UL;
    com_attack_param_init(pEm, 1, no);
    com_wep_ex_motion_set(pEm, com_wep_ex_motion_calc(pEm, 0), 0);
    pEm->mpMotion->set(mot, 64);
    pEm->mEmnpc_rno2++;
}

unsigned char emfa_move_scimitar_attack_normal(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree = &pEm->mFree;

    pEm->mCondition |= 0x40000000;
    pEm->mCom_attack_tame_flag = 1;
    switch (pEm->mEmnpc_rno2) {
    case 0:
        com_attack_param_init(pEm, 0, 0);
        pEm->mEmnpc_rno2++;
    case 1:
        pEm->mCondition |= 8;
        if (emfa_attack_ready(pEm)) {
            pFree->m17 = 0;
            emfa_attack_next(pEm, 0, 2658);
        }
        break;
    case 2:
        if (frame_no_get(pEm->mpMotion, 0) > 24) {
            emfa_attack_next(pEm, 1, 1379);
        }
        break;
    case 3:
        if (frame_no_get(pEm->mpMotion, 0) > 31) {
            emfa_attack_next(pEm, 2, 1380);
        }
        break;
    case 4:
        if (frame_no_get(pEm->mpMotion, 0) > 30) {
            emfa_attack_next(pEm, 3, 1381);
        }
        break;
    case 5:
        if (frame_no_get(pEm->mpMotion, 0) > 70) {
            if (pEm->mLife < pEm->mLife_max * 2 / 3 && pFree->mDist < 480.0f) {
                emfa_mode_set(pEm, 25);
            }
            else {
                pEm->mEmnpc_rno2++;
            }
        }
    case 6:
        if (pEm->mpMotion->end_check(0)) {
            frame_add_set(pEm->mpMotion, 0, 0);
            return 1;
        }
        break;
    }
    com_attack_param_set(pEm);
    if ((seq_get(pEm->mpMotion, 0) & 0x800000) == 0) {
        Dir_move(&pEm->mDir_y, pFree->mc, 96);
    }
    return 0;
}

#endif
