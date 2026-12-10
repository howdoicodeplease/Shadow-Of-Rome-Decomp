// Recovered from emfa.cpp: emfa_move_great_sword_attack_jump at 0x404740, 1060 bytes.
// fable2 clean C

// Recovered from emfa.cpp: emfa_move_great_sword_attack_jump at 0x404740, 1060 bytes.
// Great sword jump attack of emfa: hop back, leap toward the target at a
// speed taken from the distance, then land with a dust effect at the blade.

#ifndef RECOVERED_EMFA_MOVE_GREAT_SWORD_ATTACK_JUMP_CPP
#define RECOVERED_EMFA_MOVE_GREAT_SWORD_ATTACK_JUMP_CPP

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
    unsigned char _pad_220[0x4c8 - 0x220];
    unsigned char m4c8;                    // +0x4c8
    unsigned char _pad_4c9[4];
    signed char mMuteki_flag;              // +0x4cd
    unsigned char _pad_4ce[0x51c - 0x4ce];
    classWEAPON * mpWeapon[2];             // +0x51c
    unsigned char _pad_524[0x651 - 0x524];
    unsigned char mCom_attack_tame_flag;   // +0x651
    unsigned char _pad_652[0x73a - 0x652];
    unsigned char mEmnpc_rno2;             // +0x73a
    unsigned char _pad_73b[0x9a0 - 0x73b];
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

unsigned char emfa_move_great_sword_attack_jump(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree = &pEm->mFree;

    pEm->mCom_attack_tame_flag = 1;
    switch (pEm->mEmnpc_rno2) {
    case 0:
        pFree->m17 = 0;
        if (RAND_STEP() & 1) {
            se_call(0x28fa0900, pEm, pEm->mPos, 0, 0, 0);
        }
        pEm->mpMotion->set(2786, 64);
        pEm->mpMotion->m34 |= 0x28;
        pEm->mMuteki_flag = 25;
        pEm->mEmnpc_rno2++;
        break;
    case 1:
        if (frame_no_get(pEm->mpMotion, 0) >= 8) {
            emfa_pos_add(pEm->mPos, pEm->mDir_y, -10.0f);
        }
        if (frame_no_get(pEm->mpMotion, 0) >= 20) {
            pEm->mCondition |= 0x80000000UL;
            com_attack_param_init(pEm, 1, 22);
            com_wep_ex_motion_set(pEm, com_wep_ex_motion_calc(pEm, 0), 0);
            pEm->mpMotion->set(2638, 64);
            pEm->mpMotion->m34 |= 0x28;
            pEm->mMuteki_flag = 36;
            pEm->m4c8 = 1;
            se_call(0x2ffa0900, pEm, pEm->mPos, 0, 0, 0);
            pEm->mEmnpc_rno2++;
        }
        break;
    case 2:
        pEm->m4c8 = 1;
        if (frame_no_get(pEm->mpMotion, 0) >= 12) {
            pFree->m10 = (pFree->mDist - 330.0f) / 30.0f;
            if (pFree->m10 > 10.0f) {
                pFree->m10 = 10.0f;
            }
            pEm->mEmnpc_rno2++;
        }
        break;
    case 3:
        pEm->m4c8 = 1;
        pEm->m30 |= 0x0002000000000000UL;
        if (frame_no_get(pEm->mpMotion, 0) == 16) {
            se_call(0x29fa0900, pEm, pEm->mPos, 0, 0, 0);
        }
        emfa_pos_add(pEm->mPos, pEm->mDir_y, pFree->m10);
        if (frame_no_get(pEm->mpMotion, 0) >= 44) {
            pEm->m4c8 = 0;
            Set_tbl_efc_pos(5, 0, 0x8000, pEm->mpWeapon[0]->mpModel->mPos);
            Set_hit_particle(pEm->mpWeapon[0]->mpModel->mPos);
            pEm->mEmnpc_rno2++;
        }
        Dir_move(&pEm->mDir_y, pFree->mc, 16);
        break;
    case 4:
        if (pEm->mpMotion->end_check(0)) {
            frame_add_set(pEm->mpMotion, 0, 0);
            return 1;
        }
        com_attack_param_set(pEm);
        if ((seq_get(pEm->mpMotion, 0) & 0x800000) == 0) {
            Dir_move(&pEm->mDir_y, pFree->mc, 64);
        }
        break;
    }
    return 0;
}

#endif
