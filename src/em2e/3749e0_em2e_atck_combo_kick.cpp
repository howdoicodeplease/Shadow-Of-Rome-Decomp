// Recovered from em2e.cpp: em2e_atck_combo_kick at 0x3749e0, 928 bytes.
// group3 clean C

#ifndef RECOVERED_EM2E_ATCK_COMBO_KICK_CPP
#define RECOVERED_EM2E_ATCK_COMBO_KICK_CPP

class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, unsigned int attr);
};

struct EM2E_FREE {
    unsigned char _pad_0[12];
    float mSpd; // +0xc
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
    unsigned char _pad_220[0x2f4];
    classOBJ_MODEL *mpTarget;       // +0x514
    unsigned char _pad_518[0x221];
    unsigned char m739;             // +0x739
    unsigned char _pad_73a[0x266];
    EM2E_FREE mFree;                // +0x9a0
    unsigned char _pad_9b0[0x21];
    unsigned char m9d1;             // +0x9d1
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

extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

void em2e_atck_combo_kick(classEMNPC_EX *pEm)
{
    pEm->m9d1 = 4;
    pEm->mCondition |= 0x40000000;
    switch (pEm->mRno3) {
    case 0:
        pEm->mCondition |= 0x80000000UL;
        com_attack_param_init(pEm, 0, 1);
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->set(1332, 64);
        frame_add_set(pEm->mpMotion, 288, 0);
        pEm->mRno3++;
    case 1:
        if (frame_no_get(pEm->mpMotion, 0) > 39) {
            pEm->mCondition |= 0x80000000UL;
            com_attack_param_init(pEm, 0, 2);
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->set(0x100535, 64);
            frame_add_set(pEm->mpMotion, 288, 0);
            pEm->mRno3++;
        }
        break;
    case 2:
        if (frame_no_get(pEm->mpMotion, 0) > 38) {
            pEm->mCondition |= 0x80000000UL;
            if (RAND_STEP() & 1) {
                com_attack_param_init(pEm, 0, 0);
                pEm->mRno3 = 5;
            } else {
                com_attack_param_init(pEm, 0, 6);
                pEm->mRno3++;
            }
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->set(0xd0533, 64);
            frame_add_set(pEm->mpMotion, 288, 0);
        }
        break;
    case 3:
        if (frame_no_get(pEm->mpMotion, 0) > 47) {
            pEm->mCondition |= 0x80000000UL;
            com_attack_param_init(pEm, 0, 3);
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->set(1334, 64);
            frame_add_set(pEm->mpMotion, 288, 0);
            pEm->mRno3++;
        }
        break;
    case 4:
        if (frame_no_get(pEm->mpMotion, 0) > 20) {
            pEm->mCondition |= 0x80000000UL;
            com_attack_param_init(pEm, 0, 3);
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->set(1335, 64);
            frame_add_set(pEm->mpMotion, 288, 0);
            pEm->mRno3++;
        }
        break;
    case 5:
        if (pEm->mpMotion->end_check(0)) {
            frame_add_set(pEm->mpMotion, 0, 0);
            pEm->m739 = 1;
        }
        break;
    }
    com_attack_param_set(pEm);
    if (pEm->mpTarget) {
        em_com_attack_horming(pEm, pEm->mpTarget, 64);
    }
}

#endif
