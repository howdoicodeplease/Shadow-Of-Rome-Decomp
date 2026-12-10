// Recovered from em22.cpp: em22_chohatsu at 0x3564a0, 632 bytes.
// em22_chohatsu: switch cases in reverse, pFree assigned before the condition or

#ifndef RECOVERED_EM22_CHOHATSU_CPP
#define RECOVERED_EM22_CHOHATSU_CPP

// em22_chohatsu (0x3564a0): the taunt. On entry it picks the taunt motion
// for the current attack kind, plays the taunt voice every fourth taunt,
// counts the taunt and starts the motion; it then waits for the motion to
// end (returns 1) while homing on the target.

class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(int motion, int blend);
};

class EM22_FREE {
public:
    unsigned char _pad_0[0x19];
    unsigned char guard_flag;       // +0x19
    unsigned char _pad_1a[0x23 - 0x1a];
    unsigned char super_armor_flag; // +0x23
    unsigned char _pad_24[0x2d - 0x24];
    unsigned char chohatsu_cnt;     // +0x2d
    unsigned char _pad_2e[0x37 - 0x2e];
    unsigned char reaction_allow_flag; // +0x37
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno0;            // +0x16
    unsigned char mRno1;            // +0x17
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x514 - 0x220];
    classOBJ_MODEL *mpTarget;       // +0x514
    unsigned char _pad_518[0x9a0 - 0x518];
    EM22_FREE mFree;                // +0x9a0
};

extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void em_com_attack_horming(classEMNPC_EX *, classOBJ_MODEL *, int);

unsigned char em22_chohatsu(classEMNPC_EX *pEm)
{
    EM22_FREE *pFree;
    unsigned short motion;

    pFree = &pEm->mFree;
    pEm->mCondition |= 0x2000002;
    switch (pEm->mRno1) {
    case 0:
        pFree->reaction_allow_flag = 0;
        switch (pEm->mRno0) {
        case 35:
            motion = 181;
            if (pFree->chohatsu_cnt % 4 == 0) {
                se_call(0x2222090a, (unsigned int)pEm, (float *)((char *)pEm + 0x90), 0, 0, 0);
            }
            break;
        case 36:
            motion = 187;
            if (pFree->chohatsu_cnt % 4 == 0) {
                se_call(0x2222090a, (unsigned int)pEm, (float *)((char *)pEm + 0x90), 0, 0, 0);
            }
            break;
        case 38:
            motion = 202;
            if (pFree->chohatsu_cnt % 4 == 0) {
                se_call(0x2d22090b, (unsigned int)pEm, (float *)((char *)pEm + 0x90), 0, 0, 0);
            }
            break;
        case 39:
            motion = 182;
            if (pFree->chohatsu_cnt % 4 == 0) {
                se_call(0x2d22090b, (unsigned int)pEm, (float *)((char *)pEm + 0x90), 0, 0, 0);
            }
            break;
        }
        if (pFree->chohatsu_cnt < 255) {
            pFree->chohatsu_cnt++;
        } else {
            pFree->chohatsu_cnt = 0;
        }
        pFree->guard_flag = 1;
        pFree->super_armor_flag = 0;
        pEm->mpMotion->set(motion | 0xa00, 64);
        pEm->mRno1++;
        break;
    case 1:
        if (pEm->mpMotion->end_check(0)) {
            return 1;
        }
        break;
    }
    em_com_attack_horming(pEm, pEm->mpTarget, 64);
    return 0;
}

#endif
