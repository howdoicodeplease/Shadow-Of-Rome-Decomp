// Recovered from em09.cpp: em09_damage_pot at 0x300600, 312 bytes.
// group1 clean C

#ifndef RECOVERED_EM09_DAMAGE_POT_CPP
#define RECOVERED_EM09_DAMAGE_POT_CPP

// Recovered from em09.cpp: em09_damage_pot at 0x300600, 312 bytes.
// Enemy 09 hit by a pot: plays motion 2680 with SE 0x400090c, drops the
// lock-on and runs controller thread 3; when the motion ends, goes to
// main state 4.

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
    void frame_set(int frame, unsigned int blend);
};

class classEM_CONTROLLER {
public:
    void target_unlock(int);
    void sys_call_thread_exec(int);
};

class classEMNPC_EX {
public:
    unsigned char m0;
    unsigned char mId;              // +0x01
    unsigned char mType;            // +0x02
    unsigned char _pad_3[0x30 - 0x3];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0x90 - 0x38];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x21c - 0xa0];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x48e - 0x220];
    unsigned char m48e;             // +0x48e
    unsigned char _pad_48f[0x4cd - 0x48f];
    signed char m4cd;               // +0x4cd
    unsigned char _pad_4ce[0x730 - 0x4ce];
    signed char m730;               // +0x730
    unsigned char _pad_731[0x738 - 0x731];
    unsigned char mRno0;            // +0x738
    unsigned char mRno1;            // +0x739
    unsigned char _pad_73a[0xa00 - 0x73a];
    classEM_CONTROLLER *mpController_adr; // +0xa00
};

extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);

void em09_damage_pot(classEMNPC_EX *pEm)
{
    classEM_CONTROLLER *pCtrl = pEm->mpController_adr;

    pEm->m730 |= 4;
    switch (pEm->mRno1) {
    case 0:
        pEm->mpMotion->frame_add_set(2680, 64);
        pEm->m48e = 1;
        pEm->m4cd = -1;
        pCtrl->target_unlock(1);
        pCtrl->sys_call_thread_exec(3);
        pEm->mCondition2 |= 1;
        se_call_setid_com(0x400090c, (unsigned int)pEm, pEm->mId, pEm->mType, pEm->mPos, 0, 0, 0);
        pEm->mRno1++;
    case 1:
        if (pEm->mpMotion->v1(0) != 0) {
            pEm->mpMotion->frame_set(0, 0);
            pEm->mRno0 = 4;
            pEm->mRno1 = 0;
            pEm->mCondition2 |= 0x100000000;
        }
        break;
    }
    pEm->mCondition2 |= 2;
}

#endif
