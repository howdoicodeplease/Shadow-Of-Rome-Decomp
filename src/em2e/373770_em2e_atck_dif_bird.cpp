// Recovered from em2e.cpp: em2e_atck_dif_bird at 0x373770, 248 bytes.
// small thread: em2e_atck_dif_bird

#ifndef RECOVERED_EM2E_ATCK_DIF_BIRD_CPP
#define RECOVERED_EM2E_ATCK_DIF_BIRD_CPP

// em2e_atck_dif_bird  0x373770  (248 bytes)  from em2e.cpp
// Bird-handler attack: on entry target the player, play the attack motion
// and its sound; while it runs the enemy is flagged as attacking until
// frame 60. Homes on the target every frame.

class classOBJ_MODEL;

class classCHARACTER {
public:
    void com_wep_ex_motion_set(int, int);
};

class classEMNPC_CORE {
public:
    void em_com_attack_horming(classOBJ_MODEL *pTarget, int spd);
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int motion, unsigned int attr);
    unsigned int frame_no_get(unsigned int no);
};

struct EM2E_FREE {
    unsigned char _pad_0[0x31];
    unsigned char m31; // +0x31
    unsigned char _pad_32[0x3a - 0x32];
    unsigned char m3a; // +0x3a
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x17];
    unsigned char mRno3; // +0x17
    unsigned char _pad_18[2];
    unsigned char mFree2; // +0x1a
    unsigned char _pad_1b[0x90 - 0x1b];
    float mPos[4]; // +0x90
    unsigned char _pad_a0[0x21c - 0xa0];
    classMOTION_SPLINE *mpMotion; // +0x21c
    unsigned char _pad_220[0x514 - 0x220];
    classOBJ_MODEL *mpTarget; // +0x514
    unsigned char _pad_518[0x739 - 0x518];
    unsigned char mEmnpc_rno1; // +0x739
    unsigned char _pad_73a[0x9a0 - 0x73a];
    EM2E_FREE mFree; // +0x9a0
};

extern classOBJ_MODEL *DAT_004e6e60;

void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void em2e_atck_dif_bird(classEMNPC_EX *pEm)
{
    EM2E_FREE *pFree = &pEm->mFree;

    switch (pEm->mRno3) {
    case 0:
        pFree->m3a = 0;
        pFree->m31 = 0;
        pEm->mpTarget = DAT_004e6e60;
        ((classCHARACTER *)pEm)->com_wep_ex_motion_set(4, 111);
        pEm->mpMotion->set(2768, 64);
        se_call(0x2d2e090c, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
        pEm->mRno3++;
        break;
    case 1:
        pEm->mFree2 |= 1;
        if (pEm->mpMotion->frame_no_get(0) >= 60) {
            pEm->mFree2 &= ~1;
            pEm->mEmnpc_rno1 = 1;
        }
        break;
    }
    if (pEm->mpTarget)
        ((classEMNPC_CORE *)pEm)->em_com_attack_horming(pEm->mpTarget, 69);
}

#endif
