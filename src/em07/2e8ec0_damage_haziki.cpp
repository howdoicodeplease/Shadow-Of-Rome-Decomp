// Recovered from em07.cpp: damage_haziki at 0x2e8ec0, 192 bytes.
// small thread clean C

#ifndef RECOVERED_DAMAGE_HAZIKI_CPP
#define RECOVERED_DAMAGE_HAZIKI_CPP

// damage_haziki  0x2e8ec0  (192 bytes)  from em07.cpp
// Knock-back damage: start motion 132 invincible, turn toward the guard
// direction each frame, and resume control once the motion ends.

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int motion, unsigned int attr);
};

class classEM_CONTROLLER;

class classEMNPC_EX {
public:
    unsigned char _pad_0[48];
    unsigned long long mCondition2; // +0x30
    unsigned char _pad_38[0xb2 - 0x38];
    short mRot_y; // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion; // +0x21c
    unsigned char _pad_220[0x4cd - 0x220];
    signed char mMuteki_flag; // +0x4cd
    unsigned char _pad_4ce[48];
    short mGuard_dir_y; // +0x4fe
    unsigned char _pad_500[0x71d - 0x500];
    unsigned char mAttack_hit_flag; // +0x71d
    unsigned char _pad_71e[27];
    unsigned char mEmnpc_rno1; // +0x739
    unsigned char _pad_73a[0xa00 - 0x73a];
    classEM_CONTROLLER *mpController_adr; // +0xa00
};

int Dir_move(short *, short, short);
extern "C" void move_start(classEMNPC_EX *, int);
extern "C" void ctrl_resume(classEM_CONTROLLER *);

void damage_haziki(classEMNPC_EX *pEm)
{
    classEM_CONTROLLER *pCtrl = pEm->mpController_adr;

    if (pEm->mEmnpc_rno1 == 0) {
        pEm->mpMotion->set(132, 64);
        pEm->mMuteki_flag = -1;
        pEm->mEmnpc_rno1++;
    }
    Dir_move(&pEm->mRot_y, pEm->mGuard_dir_y, 256);
    if (pEm->mpMotion->end_check(0)) {
        pEm->mAttack_hit_flag &= 0x3f;
        pEm->mMuteki_flag = 0;
        move_start(pEm, 1);
        ctrl_resume(pCtrl);
    }
    pEm->mCondition2 |= 2;
}

#endif
