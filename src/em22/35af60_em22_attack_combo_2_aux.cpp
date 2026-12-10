// Recovered from em22.cpp: em22_attack_combo_2_aux at 0x35af60, 1728 bytes.
// fable2 clean C

// Recovered from em22.cpp: em22_attack_combo_2_aux at 0x35af60, 1728 bytes.
// Fist combo 2 of em22 with the grab: two punches, then if the second one
// lands on a standing target in front it takes control of the target (aux
// control with the camera cut) and finishes with the throw-off punch.

#ifndef RECOVERED_EM22_ATTACK_COMBO_2_AUX_CPP
#define RECOVERED_EM22_ATTACK_COMBO_2_AUX_CPP

class classEMNPC_EX;
class classCAMERA_CTRL;

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x30];
    unsigned long m30;                     // +0x30
    unsigned char _pad_38[0x584 - 0x38];
    classEMNPC_EX *mpAux_control;          // +0x584
};

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

class classWEAPON {
public:
    unsigned char _pad_0[0x382];
    short mLife;                           // +0x382
};

struct EM22_FREE {
    unsigned char _pad_0[0xc];
    float mDist;                           // +0x0c
    short m10;                             // +0x10
    short m12;                             // +0x12
    unsigned char _pad_14[0x18 - 0x14];
    unsigned char m18;                     // +0x18

    unsigned char m19;                     // +0x19
    unsigned char m1a;                     // +0x1a
    unsigned char _pad_1b[0x1d - 0x1b];
    unsigned char m1d;                     // +0x1d
    unsigned char m1e;                     // +0x1e
    unsigned char _pad_1f[0x23 - 0x1f];
    unsigned char m23;                     // +0x23
    unsigned short m24;                    // +0x24
    unsigned char _pad_26[0x2c - 0x26];
    unsigned char m2c;                     // +0x2c
    unsigned char _pad_2d[0x35 - 0x2d];
    unsigned char m35;                     // +0x35
    unsigned char m36;                     // +0x36
    unsigned char m37;                     // +0x37
    unsigned char m38;                     // +0x38
    unsigned char m39;                     // +0x39
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;                   // +0x016
    unsigned char mRno3;                   // +0x017
    unsigned char _pad_18[8];
    unsigned long mCondition;              // +0x020
    unsigned char _pad_28[0x90 - 0x28];
    float mPos[4];                         // +0x090
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                          // +0x0b2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE * mpMotion;         // +0x21c
    unsigned char _pad_220[0x270 - 0x220];
    short mTimer0;                         // +0x270
    short mTimer1;                         // +0x272
    unsigned char _pad_274[0x468 - 0x274];
    unsigned short mDamage_dir;            // +0x468
    unsigned char _pad_46a[0x4c9 - 0x46a];
    signed char mGuard_flag;               // +0x4c9
    unsigned char _pad_4ca[3];
    signed char mMuteki_flag;              // +0x4cd
    unsigned char _pad_4ce[0x514 - 0x4ce];
    classOBJ_MODEL * mpTarget;             // +0x514
    unsigned char _pad_518[4];
    classWEAPON * mpWeapon[2];             // +0x51c
    unsigned char _pad_524[0x651 - 0x524];
    unsigned char mCom_attack_tame_flag;   // +0x651
    unsigned char _pad_652[0x71d - 0x652];
    unsigned char mAttack_result;          // +0x71d
    unsigned char _pad_71e[0x739 - 0x71e];
    unsigned char mEmnpc_rno1;             // +0x739
    unsigned char m73a;                    // +0x73a
    unsigned char _pad_73b[0x9a0 - 0x73b];
    EM22_FREE mFree;                       // +0x9a0
};

extern float DAT_004232f0[];
extern char DAT_00523230;
extern unsigned int DAT_004be564;
extern "C" int aux_control_start(classOBJ_MODEL *, classEMNPC_EX *, void *, unsigned int, int);
extern "C" int aux_control_end(classCAMERA_CTRL *);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" int FUN_00269370(classCAMERA_CTRL *, float, unsigned char);
extern "C" unsigned char em22_camera_ctrl(classEMNPC_EX *, unsigned short, float);
extern "C" void FUN_001ba1e0(classOBJ_MODEL *, int);
extern "C" unsigned int em22_pl_ctrl00(classOBJ_MODEL *);

extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" void se_call(unsigned int, classEMNPC_EX *, float *, unsigned int, signed char, unsigned char);
extern "C" int Dir_ck(short, short, short);
extern "C" void em22_wep_break_ck(classEMNPC_EX *, int);
extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void com_attack_param_set(classEMNPC_EX *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, classOBJ_MODEL *, int);

extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

static inline void em22_battle_mode_set(classEMNPC_EX * pEm, int no, int flag = 0)
{
    EM22_FREE * pFree = &pEm->mFree;

    pEm->mRno2 = no;
    pEm->mRno3 = 0;
    pEm->mEmnpc_rno1 = 0;
    pEm->mGuard_flag = 0;
    pFree->m2c = 0;
    pFree->m35 = flag;
    if (pEm->mMuteki_flag < 0) {
        pEm->mMuteki_flag = 1;
    }
    if (pFree->m38) {
        pFree->m38--;
    }
    if (pFree->m39) {
        pFree->m39--;
    }
}

static inline float SinF(int a) { return DAT_004232f0[a & 0xfff]; }
static inline float CosF(int a) { return DAT_004232f0[(a + 0x400) & 0xfff]; }

static inline void em22_pos_add(float *pos, int dir, float spd)
{
    pos[0] += spd * SinF(dir);
    pos[2] += spd * CosF(dir);
}

static inline void em22_attack_init_r(classEMNPC_EX * pEm, int no)
{
    EM22_FREE * pFree = &pEm->mFree;

    com_attack_param_init(pEm, (pFree->m24 & 0x10) ? 1 : 0, no);
    pEm->mCom_attack_tame_flag = 1;
}

static inline void em22_attack_init_l(classEMNPC_EX * pEm, int no)
{
    EM22_FREE * pFree = &pEm->mFree;

    com_attack_param_init(pEm, (pFree->m24 & 0x1000) ? 2 : 0, no);
    pEm->mCom_attack_tame_flag = 1;
}

#define CAMERA ((classCAMERA_CTRL *)&DAT_00523230)
#define ABS(x) ((x) < 0 ? -(x) : (x))

static inline unsigned char em22_aux_check(classOBJ_MODEL *p, classEMNPC_EX *pEm)
{
    unsigned char r = 1;
    if (p) {
        if (p->mpAux_control != pEm) {
            r = 0;
        }
    } else {
        r = 0;
    }
    return r;
}

static inline unsigned char em22_grab_ck(classEMNPC_EX * pEm, EM22_FREE * pFree)
{
    unsigned char r = 0;

    if ((pEm->mAttack_result & 0x20) && !(pEm->mAttack_result & 0x80)
        && (pEm->mpTarget->m30 & 2) && pFree->mDist < 250.0f && ABS(pFree->m12) < 512) {
        r = 1;
    }
    return r;
}

unsigned char em22_attack_combo_2_aux(classEMNPC_EX *pEm)
{
    EM22_FREE *pFree;
    classOBJ_MODEL *pChr;

    pFree = &pEm->mFree;
    if (pEm->mpTarget) {
        pChr = pEm->mpTarget;
    }
    else {
        if (pFree->m1d) {
            aux_control_end(CAMERA);
            pFree->m1d = 0;
        }
        em22_battle_mode_set(pEm, 0);
    }
    pFree->m19 = 0;
    pEm->mCondition |= 0x40000000;
    switch (pEm->mRno3) {
    case 0:
        if (pFree->m24 != 0) {
            pFree->m23 = 3;
        }
        else {
            pFree->m23 = 1;
        }
        pFree->m19 = 0;
        com_attack_param_init(pEm, 0, 0);
        pEm->mCom_attack_tame_flag = 1;
        pEm->mpMotion->set(1347, 64);
        pEm->mAttack_result = 0;
        pEm->mRno3++;
    case 1:
        if (frame_no_get(pEm->mpMotion, 0) > 55) {
            em22_attack_init_l(pEm, 15);
            pEm->mpMotion->set(0x80538, 64);
            pEm->mRno3++;
        }
        com_attack_param_set(pEm);
        break;
    case 2:
        if (frame_no_get(pEm->mpMotion, 0) > 40) {
            if (em22_grab_ck(pEm, pFree)) {
                em22_attack_init_r(pEm, 16);
                pEm->mpMotion->set(0x2053a, 64);
                frame_add_set(pEm->mpMotion, 128, 0);
                pEm->mTimer0 = 50;
                pEm->mTimer1 = 55;
                pEm->mRno3++;
            }
            else {
                pFree->m23 = 0;
                if (pFree->m24 != 0) {
                    pFree->m19 = 1;
                }
                else {
                    pFree->m19 = 0;
                }
                pEm->mRno3 = 6;
                return 0;
            }
        }
        com_attack_param_set(pEm);
        break;
    case 3:
        if (pEm->mTimer0 != 0) {
            pEm->mTimer0--;
            if (!(DAT_004be564 & 0x800)) {
                if (!aux_control_start(pChr, pEm, (void *)em22_pl_ctrl00, 0, 0)) {
                    pEm->mCondition |= 0x1000000000UL;
                    pEm->mTimer0 = 300;
                    pFree->m1e = 1;
                    pFree->m18 = 16;
                    com_attack_param_init(pEm, 0, 0);
                    pEm->mCom_attack_tame_flag = 1;
                    if (FUN_00269370(CAMERA, 1.0f, 0) == 1) {
                        if (em22_camera_ctrl(pEm, 1, 1.0f)) {
                            pFree->m1d = 1;
                        }
                        else {
                            aux_control_end(CAMERA);
                        }
                    }
                    pEm->mRno3++;
                }
            }
            else {
                pFree->m19 = 0;
                pFree->m23 = 1;
            }
            if (pEm->mpMotion->end_check(0)) {
                pEm->mpMotion->set(1328, 64);
                pEm->mRno3 = 6;
                return 0;
            }
        }
        else {
            return 1;
        }
    case 4:
        if (frame_no_get(pEm->mpMotion, 0) > 27) {
            frame_add_set(pEm->mpMotion, 0, 0);
        }
        if (pEm->mTimer1 != 0) {
            pEm->mTimer1--;
        }
        else if (pEm->mRno3 == 4) {
            pEm->mCondition |= 0x1000000000UL;
            frame_add_set(pEm->mpMotion, 256, 0);
            pEm->mTimer1 = 5;
            pEm->mRno3++;
        }
        break;
    case 5:
        if (pFree->m1e == 0) {
            return 1;
        }
        if (pEm->mTimer0 == 0) {
            if (pFree->m1e != 0) {
                if (em22_aux_check(pEm->mpTarget, pEm)) {
                    FUN_001ba1e0(pChr, 0);
                    pFree->m1e = 0;
                }
            }
            return 1;
        }
        pEm->mTimer0--;
        if (frame_no_get(pEm->mpMotion, 0) > 116) {
            em22_attack_init_r(pEm, 17);
            pEm->mpMotion->set(2619, 64);
            pFree->m18 = 0;
            pEm->mRno3++;
        }
        pEm->mCondition |= 0x1000000000UL;
        break;
    case 6:
        if (pFree->m1d && !em22_camera_ctrl(pEm, 32, 1.0f)) {
            aux_control_end(CAMERA);
        }
        if (frame_no_get(pEm->mpMotion, 0) == 33) {
            se_call(0x2e22090b, pEm, pEm->mPos, 0, 0, 0);
        }
        if (pEm->mpMotion->end_check(0)) {
            if (pFree->m1d) {
                aux_control_end(CAMERA);
                pFree->m1d = 0;
            }
            return 1;
        }
        com_attack_param_set(pEm);
        break;
    }
    em_com_attack_horming(pEm, pEm->mpTarget, 40);
    return 0;
}

#endif
