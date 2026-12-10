// Recovered from em22.cpp: em22_catch at 0x355d50, 1872 bytes.
// fable2 clean C

// Recovered from em22.cpp: em22_catch at 0x355d50, 1872 bytes.
// Grab attack of em22: reach out, try to start the paired hold on the player
// (close, facing and not already held), then the throw with its camera, and
// the next battle mode by weapon and life.

#ifndef RECOVERED_EM22_CATCH_CPP
#define RECOVERED_EM22_CATCH_CPP

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId;                     // +0x02
};

class classPLAYER {
public:
    unsigned char _pad_0[0x30];
    unsigned long m30;                     // +0x30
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
    unsigned char m1b;                     // +0x1b
    unsigned char m1c;                     // +0x1c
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
    unsigned char _pad_220[0x248 - 0x220];
    float mSpd_z;                          // +0x248
    unsigned char _pad_24c[0x258 - 0x24c];
    float m258;                            // +0x258
    unsigned char _pad_25c[0x270 - 0x25c];
    short mTimer0;                         // +0x270
    unsigned char _pad_272[0x380 - 0x272];
    short mLife_max;                       // +0x380
    short mLife;                           // +0x382
    unsigned char _pad_384[0x4c9 - 0x384];
    signed char mGuard_flag;               // +0x4c9
    unsigned char _pad_4ca[3];
    signed char mMuteki_flag;              // +0x4cd
    unsigned char _pad_4ce[0x514 - 0x4ce];
    void * mpTarget;                       // +0x514
    unsigned char _pad_518[4];
    classWEAPON * mpWeapon[2];             // +0x51c
    unsigned char _pad_524[0x651 - 0x524];
    unsigned char mCom_attack_tame_flag;   // +0x651
    unsigned char _pad_652[0x739 - 0x652];
    unsigned char mEmnpc_rno1;             // +0x739
    unsigned char m73a;                    // +0x73a
    unsigned char m73b;                    // +0x73b
    unsigned char _pad_73c[0x750 - 0x73c];
    short m750;                            // +0x750
    unsigned char _pad_752[0x9a0 - 0x752];
    EM22_FREE mFree;                       // +0x9a0
};

class classAUX_CAMERA;

extern classPLAYER * DAT_004e6e60;
extern unsigned int DAT_004be564;
extern unsigned int DAT_004ec270;
extern classAUX_CAMERA DAT_00523230;

extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" int aux_control_start(classPLAYER *, classEMNPC_EX *, void (*)(void), int, int);
extern "C" void se_call(unsigned int, classEMNPC_EX *, float *, unsigned int, signed char, unsigned char);
extern "C" void motion_adj_neck_dir(classEMNPC_EX *, int);
extern "C" int FUN_00269370(classAUX_CAMERA *, int, float);
extern "C" int em22_camera_ctrl(classEMNPC_EX *, int, float);
extern "C" void aux_control_end(classAUX_CAMERA *);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void em_com_attack_horming(classEMNPC_EX *, void *, int);
extern "C" void em22_pl_ctrl00(void);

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

static inline int em22_abs(int a) { return a < 0 ? -a : a; }

unsigned char em22_catch(classEMNPC_EX *pEm)
{
    classPLAYER *pPl;
    EM22_FREE *pFree;
    unsigned char flag;
    unsigned char rate;

    pPl = DAT_004e6e60;
    pFree = &pEm->mFree;
    switch (pEm->mRno3) {
    case 0:
        pFree->m37 = 0;
        pFree->m19 = 0;
        pFree->m23 = 3;
        pEm->mRno3++;
        pEm->mSpd_z = 0.0f;
        pEm->m258 = 0.0f;
        break;
    case 1:
        pEm->mRno3++;
        com_wep_ex_motion_set(pEm, 4, 112);
        pEm->mpMotion->set(2624, 64);
        com_attack_param_init(pEm, 0, 0);
        pEm->mCom_attack_tame_flag = 1;
        pEm->mCondition |= 0xc0000000UL;
        break;
    case 2:
    case 3:
        if (seq_get(pEm->mpMotion, 0) & 0x40000000) {
            flag = 0;
            if (!(pPl->m30 & 8)) {
                if (pFree->mDist < 150.0f && em22_abs(pFree->m12) < 300) {
                    pFree->m10 &= 0xfff;
                    pEm->mDir_y &= 0xfff;
                    if (!(DAT_004be564 & 0x800)) {
                        pFree->m18 = 0;
                        if (aux_control_start(pPl, pEm, em22_pl_ctrl00, 0, -1) == 0) {
                            flag = 1;
                        }
                    }
                }
                switch (pEm->m73a) {
                case 0:
                    pFree->m19 = 1;
                    pFree->m23 = 0;
                    break;
                case 1:
                case 2:
                    if (pFree->m24 & 0xf) {
                        rate = 100;
                    }
                    else if (pFree->m24 & 0x10) {
                        rate = 80;
                    }
                    else if (pFree->m24 & 0xf00) {
                        rate = 70;
                    }
                    else if (pFree->m24 & 0x1000) {
                        rate = 60;
                    }
                    if (RAND_STEP() % 100 < rate) {
                        pFree->m19 = 1;
                    }
                    else {
                        pFree->m19 = 0;
                    }
                    pFree->m23 = 0;
                    break;
                }
                if (flag) {
                    se_call(0x3322090b, pEm, pEm->mPos, 0, 0, 0);
                    pFree->m1e = 1;
                    pFree->m1c = 1;
                    com_wep_ex_motion_set(pEm, 4, 112);
                    pEm->mpMotion->set(2625, 64);
                    motion_adj_neck_dir(pEm, -1);
                    pEm->m750 = 1;
                    pEm->mRno3 = 10;
                    if (FUN_00269370(&DAT_00523230, 0, 1.0f) == 1) {
                        pFree->m1d = 1;
                        if (em22_camera_ctrl(pEm, 18, 1.0f) == 0) {
                            aux_control_end(&DAT_00523230);
                            pFree->m1d = 0;
                        }
                    }
                }
                else {
                    pEm->mRno3 = 20;
                }
            }
        }
        pEm->mCondition |= 0x40000000;
        if (pEm->mpMotion->end_check(0)) {
            return 1;
        }
        break;
    case 10:
        pEm->mCondition |= 0x0020001040000000UL;
        if (pFree->m1e == 0) {
            if (pFree->m1d) {
                aux_control_end(&DAT_00523230);
                pFree->m1d = 0;
            }
            return 1;
        }
        if (frame_no_get(pEm->mpMotion, 0) == 27) {
            se_call(0x2f22090b, pEm, pEm->mPos, 0, 0, 0);
        }
        pFree->m1c = 1;
        if (pEm->mpMotion->end_check(0)) {
            if (pFree->m1d) {
                em22_camera_ctrl(pEm, 18, 0.1f);
                aux_control_end(&DAT_00523230);
                pFree->m1d = 0;
            }
            pEm->mpMotion->set(2560, 64);
            pEm->mTimer0 = 20;
            pEm->mRno3++;
        }
        break;
    case 11:
        if (pFree->m1e == 0) {
            if (pFree->m1d) {
                aux_control_end(&DAT_00523230);
                pFree->m1d = 0;
            }
            return 1;
        }
        if (pEm->mpMotion->end_check(0) | (unsigned char)!(pEm->mTimer0 != 0)) {
            if (pEm->mpWeapon[0] && pEm->mpWeapon[0]->mId != 188) {
                em22_battle_mode_set(pEm, 19);
            }
            else if (pEm->mLife > pEm->mLife_max / 2) {
                em22_battle_mode_set(pEm, 15);
            }
            else {
                em22_battle_mode_set(pEm, 16);
            }
            return 0;
        }
        else {
            pEm->mTimer0--;
        }
        break;
    case 20:
        if (frame_no_get(pEm->mpMotion, 0) > 90) {
            pFree->m19 = 1;
            pEm->mCondition |= 0x100000000UL;
        }
        else {
            pEm->mCondition |= 0x40000000;
        }
        if (pEm->mpMotion->end_check(0)) {
            return 1;
        }
        break;
    }
    em_com_attack_horming(pEm, pEm->mpTarget, 96);
    return 0;
}

#endif
