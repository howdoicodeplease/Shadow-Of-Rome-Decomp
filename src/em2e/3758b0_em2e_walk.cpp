// Recovered from em2e.cpp: em2e_walk at 0x3758b0, 752 bytes.
// group3 clean C

#ifndef RECOVERED_EM2E_WALK_CPP
#define RECOVERED_EM2E_WALK_CPP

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
    unsigned char _pad_0[0x16];
    unsigned char mRno2;            // +0x16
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

extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

int em2e_run_sub(classEMNPC_EX *, float *, float, unsigned char);

void em2e_walk(classEMNPC_EX *pEm)
{
    EM2E_FREE *pFree = &pEm->mFree;

    pEm->mCondition |= 2;
    switch (pEm->mRno3) {
    case 0: {
        unsigned char rno;
        int mot;
        int attr;
        unsigned char sub = 0;

        pFree->mFlag = 5;
        if (RAND_STEP() % 3) {
            pFree->mFlag |= 2;
        }
        switch (pEm->mRno2) {
        case 1:
        case 8:
            rno = 20;
            break;
        case 9:
            rno = 10;
            mot = 49;
            attr = 192;
            sub = 39;
            break;
        case 10:
            rno = 10;
            mot = 50;
            attr = 64;
            break;
        case 11:
            mot = 50;
            attr = 192;
            sub = 39;
            rno = 10;
            break;
        }
        switch (rno) {
        case 10:
            com_wep_ex_motion_set(pEm, 4, 96);
            pEm->mpMotion->set(mot | 0xa00 | (sub << 16), attr);
            frame_add_set(pEm->mpMotion, 288, 0);
            break;
        case 20:
            pEm->mTimer0 = RAND_STEP() % 60 + 30;
            em2e_run_sub(pEm, (float *)((char *)pEm->mpTarget + 0x90), 150.0f, 1);
            break;
        }
        pEm->mRno3 = rno;
        break;
    }
    case 10:
        if (pEm->mpMotion->end_check(0)) {
            pEm->m739 = 1;
        }
        if (pEm->mpTarget) {
            em_com_attack_horming(pEm, pEm->mpTarget, 90);
        }
        break;
    case 20: {
        unsigned char r = em2e_run_sub(pEm, (float *)((char *)pEm->mpTarget + 0x90), 150.0f, 1);
        if (pEm->mTimer0 != 0) {
            pEm->mTimer0--;
        } else {
            r = 1;
        }
        if (r) {
            pEm->mRno3++;
        }
        break;
    }
    case 21:
        if (pEm->mpMotion->end_check(0)) {
            pEm->m739 = 1;
        }
        break;
    }
}

#endif
