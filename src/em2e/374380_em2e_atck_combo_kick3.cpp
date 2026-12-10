// Recovered from em2e.cpp: em2e_atck_combo_kick3 at 0x374380, 956 bytes.
// group3 clean C

#ifndef RECOVERED_EM2E_ATCK_COMBO_KICK3_CPP
#define RECOVERED_EM2E_ATCK_COMBO_KICK3_CPP

class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, unsigned int attr);
};

struct EM2E_FREE {
    float mDist;                // +0x0
    unsigned char _pad_4[8];
    float mSpd;                 // +0xc
    unsigned char _pad_10[0x21];
    unsigned char mFlag;        // +0x31
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x17];
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[8];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x68];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x168];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x50];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x2a2];
    classOBJ_MODEL *mpTarget;       // +0x514
    unsigned char _pad_518[0x221];
    unsigned char m739;             // +0x739
    unsigned char _pad_73a[0x266];
    EM2E_FREE mFree;                // +0x9a0
};

extern float DAT_004232f0[];

inline float SinF(int a)
{
    return DAT_004232f0[a & 0xfff];
}

inline float CosF(int a)
{
    return DAT_004232f0[(a + 1024) & 0xfff];
}

extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void com_attack_param_set(classEMNPC_EX *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, classOBJ_MODEL *, int);

extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void em2e_atck_combo_kick3(classEMNPC_EX *pEm)
{
    EM2E_FREE *pFree = &pEm->mFree;
    bool flag = false;

    pEm->mFree.mFlag = 4;
    switch (pEm->mRno3) {
    case 0:
        pFree->mFlag |= 2;
        if (pFree->mDist > 250.0f) {
            pEm->mCondition |= 10;
            com_wep_ex_motion_set(pEm, 4, 111);
            pEm->mpMotion->set(0xa10, 64);
            pEm->mTimer0 = 120;
            pEm->mRno3 = 10;
        } else {
            pEm->mCondition |= 10;
            com_wep_ex_motion_set(pEm, 4, 111);
            pEm->mpMotion->set(0xa26, 64);
            frame_add_set(pEm->mpMotion, 304, 0);
            pEm->mRno3 = 20;
        }
        break;
    case 10:
        pEm->mCondition |= 10;
        if (pEm->mTimer0 != 0) {
            pEm->mTimer0--;
            if (pEm->mpTarget && pFree->mDist < 200.0f) {
                flag = true;
            }
        } else {
            flag = true;
        }
        if (flag) {
            pEm->mCondition |= 0x80000000UL;
            com_attack_param_init(pEm, 0, 5);
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->set(0xa0538, 64);
            frame_add_set(pEm->mpMotion, 256, 0);
            pFree->mFlag &= 0xfd;
            se_call(0x162e090a, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
            pEm->mCondition |= 0xc0000000UL;
            pEm->mRno3++;
        }
        if (pEm->mpTarget) {
            em_com_attack_horming(pEm, pEm->mpTarget, 96);
        }
        break;
    case 11:
        pEm->mCondition |= 0x40000000;
        if (pEm->mpMotion->end_check(0)) {
            frame_add_set(pEm->mpMotion, 0, 0);
            pEm->m739 = 1;
        }
        com_attack_param_set(pEm);
        break;
    case 20:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mCondition |= 0x80000000UL;
            com_attack_param_init(pEm, 0, 5);
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->set(0xa0738, 64);
            frame_add_set(pEm->mpMotion, 256, 0);
            se_call(0x162e090a, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
            pFree->mFlag &= 0xfd;
            pEm->mCondition |= 0xc0000000UL;
            pEm->mRno3++;
        }
        break;
    case 21:
        if (pEm->mpMotion->end_check(0)) {
            frame_add_set(pEm->mpMotion, 0, 0);
            pEm->m739 = 1;
        }
        com_attack_param_set(pEm);
        break;
    }
}

#endif
