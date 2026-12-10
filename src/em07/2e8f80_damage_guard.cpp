// Recovered from em07.cpp: damage_guard at 0x2e8f80, 260 bytes.
// small thread: damage_guard

#ifndef RECOVERED_DAMAGE_GUARD_CPP
#define RECOVERED_DAMAGE_GUARD_CPP

// damage_guard  0x2e8f80  (260 bytes)  from em07.cpp
// Blocked-hit reaction: on entry play the guard motion with a hit spark
// and a backward push of 15, which eases back by 0.75 each frame while
// the enemy turns to its guard direction. When the motion ends the enemy
// leaves the damage state and control resumes.

class classEM_CONTROLLER;
class classEMNPC_CORE;
class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int motion, unsigned int attr);
};

struct MODEL_WORK {
    unsigned char _pad_0[0x80];
    float mHit_pos[4]; // +0x80
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition2; // +0x20
    unsigned char _pad_28[0xb2 - 0x28];
    short mRot_y; // +0xb2
    unsigned char _pad_b4[0xe0 - 0xb4];
    MODEL_WORK *mpModel; // +0xe0
    unsigned char _pad_e4[0x21c - 0xe4];
    classMOTION_SPLINE *mpMotion; // +0x21c
    unsigned char _pad_220[0x4cd - 0x220];
    signed char mMuteki_flag; // +0x4cd
    unsigned char _pad_4ce[0x4fe - 0x4ce];
    short mGuard_dir_y; // +0x4fe
    float mPush_spd; // +0x500
    unsigned char _pad_504[0x739 - 0x504];
    unsigned char mEmnpc_rno1; // +0x739
    unsigned char _pad_73a[0xa00 - 0x73a];
    classEM_CONTROLLER *mpController_adr; // +0xa00
};

void Set_hit_particle(float *pos);
void Pos_set(classOBJ_MODEL *pModel, float x, float y, float z);
void Dir_move(short *pDir, short tgt, short add);
extern "C" void damage_quit(classEMNPC_CORE *, int);
extern "C" void ctrl_resume(classEM_CONTROLLER *);

void damage_guard(classEMNPC_EX *pEm)
{
    classEM_CONTROLLER *pCtrl = pEm->mpController_adr;

    if (pEm->mEmnpc_rno1 == 0) {
        pEm->mpMotion->set(59, 64);
        pEm->mPush_spd = -15.0f;
        Set_hit_particle(pEm->mpModel->mHit_pos);
        pEm->mEmnpc_rno1++;
    }
    if (pEm->mPush_spd != 0.0f) {
        Pos_set((classOBJ_MODEL *)pEm, 0.0f, 0.0f, pEm->mPush_spd);
        pEm->mPush_spd += 0.75f;
        if (pEm->mPush_spd > 0.0f)
            pEm->mPush_spd = 0.0f;
    }
    Dir_move(&pEm->mRot_y, pEm->mGuard_dir_y, 256);
    if (pEm->mpMotion->end_check(0)) {
        pEm->mMuteki_flag = 0;
        damage_quit((classEMNPC_CORE *)pEm, 1);
        ctrl_resume(pCtrl);
    }
    pEm->mCondition2 |= 0x20000000;
}

#endif
