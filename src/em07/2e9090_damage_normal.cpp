// Recovered from em07.cpp: damage_normal at 0x2e9090, 180 bytes.
// small thread: damage_normal

#ifndef RECOVERED_DAMAGE_NORMAL_CPP
#define RECOVERED_DAMAGE_NORMAL_CPP

// damage_normal  0x2e9090  (180 bytes)  from em07.cpp
// Plain hit reaction: on entry play the damage motion and the hit sound,
// then once the motion ends clear invincibility, quit the damage state
// and give control back to the controller.

class classEM_CONTROLLER;
class classEMNPC_CORE;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int motion, unsigned int attr);
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x1
    unsigned char mId; // +0x2
    unsigned char _pad_3[0x90 - 0x3];
    float mPos[4]; // +0x90
    unsigned char _pad_a0[0x21c - 0xa0];
    classMOTION_SPLINE *mpMotion; // +0x21c
    unsigned char _pad_220[0x4cd - 0x220];
    signed char mMuteki_flag; // +0x4cd
    unsigned char _pad_4ce[0x739 - 0x4ce];
    unsigned char mEmnpc_rno1; // +0x739
    unsigned char _pad_73a[0xa00 - 0x73a];
    classEM_CONTROLLER *mpController_adr; // +0xa00
};

void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void damage_quit(classEMNPC_CORE *, int);
extern "C" void ctrl_resume(classEM_CONTROLLER *);

void damage_normal(classEMNPC_EX *pEm)
{
    classEM_CONTROLLER *pCtrl = pEm->mpController_adr;
    if (pEm->mEmnpc_rno1 == 0) {
        pEm->mpMotion->set(880, 64);
        pEm->mEmnpc_rno1++;
        se_call_setid_com(0x500090d, (unsigned int)pEm, pEm->mGroup, pEm->mId, pEm->mPos, 0, 0, 0);
    }
    if (pEm->mpMotion->end_check(0)) {
        pEm->mMuteki_flag = 0;
        damage_quit((classEMNPC_CORE *)pEm, 1);
        ctrl_resume(pCtrl);
    }
}

#endif
