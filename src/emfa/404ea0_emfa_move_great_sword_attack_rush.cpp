// Recovered from emfa.cpp: emfa_move_great_sword_attack_rush at 0x404ea0, 1480 bytes.
// fable2 clean C

// Recovered from emfa.cpp: emfa_move_great_sword_attack_rush at 0x404ea0, 1480 bytes.
// Great sword rush of emfa: a running swing whose slide speed comes from the
// distance (modes 0-4), and an approach-then-smash variant (modes 10-12).

#ifndef RECOVERED_EMFA_MOVE_GREAT_SWORD_ATTACK_RUSH_CPP
#define RECOVERED_EMFA_MOVE_GREAT_SWORD_ATTACK_RUSH_CPP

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
    unsigned char _pad_220[0x270 - 0x220];
    short mTimer0;                         // +0x270
    unsigned char _pad_272[0x4c8 - 0x272];
    unsigned char m4c8;                    // +0x4c8
    unsigned char _pad_4c9[4];
    signed char mMuteki_flag;              // +0x4cd
    unsigned char _pad_4ce[0x51c - 0x4ce];
    classWEAPON * mpWeapon[2];             // +0x51c
    unsigned char _pad_524[0x651 - 0x524];
    unsigned char mCom_attack_tame_flag;   // +0x651
    unsigned char _pad_652[0x73a - 0x652];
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

static inline float SinF(int a) { return DAT_004232f0[a & 0xfff]; }
static inline float CosF(int a) { return DAT_004232f0[(a + 0x400) & 0xfff]; }

static inline void emfa_pos_add(float *pos, int dir, float spd)
{
    pos[0] += spd * SinF(dir);
    pos[2] += spd * CosF(dir);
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
        if (pFree->mDist < 150.0f) {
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
}

static inline void emfa_wep_dust(classEMNPC_EX *pEm)
{
    Set_tbl_efc_pos(5, 0, 0x8000, pEm->mpWeapon[0]->mpModel->mPos);
    Set_hit_particle(pEm->mpWeapon[0]->mpModel->mPos);
}

unsigned char emfa_move_great_sword_attack_rush(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree = &pEm->mFree;
    short spd;
    float f;

    pEm->mCondition |= 0x40000000;
    pEm->mCom_attack_tame_flag = 1;
    switch (pEm->mEmnpc_rno2) {
    case 0:
        pFree->m17 = 0;
        emfa_attack_next(pEm, 22, 7757);
        pEm->mpMotion->m34 |= 8;
        pEm->mEmnpc_rno2++;
        break;
    case 1:
        if (frame_no_get(pEm->mpMotion, 0) >= 20) {
            f = pFree->mDist - 445.0f;
            if (f > 100.0f) {
                f = 100.0f;
            }
            else if (f < -50.0f) {
                f = -50.0f;
            }
            pFree->m10 = f / 38.0f;
            pEm->m4c8 = 1;
            pEm->mEmnpc_rno2++;
        }
        Dir_move(&pEm->mDir_y, pFree->mc, 80);
        break;
    case 2:
        pEm->m4c8 = 1;
        if (frame_no_get(pEm->mpMotion, 0) >= 40) {
            spd = 0;
        }
        else {
            spd = 16;
        }
        emfa_pos_add(pEm->mPos, pEm->mDir_y, pFree->m10);
        pEm->m30 |= 0x0002000000000000UL;
        if (frame_no_get(pEm->mpMotion, 0) >= 58) {
            pEm->m4c8 = 0;
            emfa_wep_dust(pEm);
            pEm->mEmnpc_rno2++;
        }
        Dir_move(&pEm->mDir_y, pFree->mc, spd);
        break;
    case 3:
        if (frame_no_get(pEm->mpMotion, 0) > 65) {
            pEm->mEmnpc_rno2++;
        }
        break;
    case 4:
        if (pEm->mpMotion->end_check(0)) {
            frame_add_set(pEm->mpMotion, 0, 0);
            return 1;
        }
        if (seq_get(pEm->mpMotion, 0) & 0x800000) {
            Dir_move(&pEm->mDir_y, pFree->mc, 96);
        }
        break;
    case 10:
        if (pEm->mTimer0) {
            pEm->mTimer0--;
        }
        else {
            return 1;
        }
        pEm->mCondition |= 8;
        if (emfa_attack_ready(pEm)) {
            emfa_attack_next(pEm, 23, 2652);
            pEm->mEmnpc_rno2++;
        }
        break;
    case 11:
        if (frame_no_get(pEm->mpMotion, 0) == 46) {
            emfa_wep_dust(pEm);
        }
        if (frame_no_get(pEm->mpMotion, 0) >= 100) {
            pFree->m17 = 1;
            pEm->mEmnpc_rno2++;
        }
    case 12:
        pEm->m30 |= 0x0001000000000000UL;
        if (pEm->mpMotion->end_check(0)) {
            frame_add_set(pEm->mpMotion, 0, 0);
            return 1;
        }
        if (seq_get(pEm->mpMotion, 0) & 0x800000) {
            Dir_move(&pEm->mDir_y, pFree->mc, 96);
        }
        break;
    }
    com_attack_param_set(pEm);
    return 0;
}

#endif
