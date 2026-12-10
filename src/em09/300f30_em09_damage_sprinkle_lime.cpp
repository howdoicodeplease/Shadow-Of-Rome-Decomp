// Recovered from em09.cpp: em09_damage_sprinkle_lime at 0x300f30, 360 bytes.
// group1 clean C

#ifndef RECOVERED_EM09_DAMAGE_SPRINKLE_LIME_CPP
#define RECOVERED_EM09_DAMAGE_SPRINKLE_LIME_CPP

// Recovered from em09.cpp: em09_damage_sprinkle_lime at 0x300f30, 360 bytes.
// Hit by thrown lime: plays 0xaa1 and, when it ends, quits the damage,
// resumes the controller and switches it back to thread 1
// (Em09_swoon_resume, inlined).

class classEMNPC_EX;
struct EMC_THREAD_WORK {
    char pad0[4];
    unsigned char m4;
    char pad5[0x4c - 5];
    unsigned int m4c;
    char pad50[0xb4 - 0x50];
};
struct EMC_DATA {
    signed char m0;
    char pad1[4];
    signed char m5;
    char pad6[0x28 - 6];
    unsigned int mTbl[1];
};
class classEM_CONTROLLER {
public:
    char pad0[0x24];
    EMC_THREAD_WORK mThread[8];
    EMC_DATA *mpData;
    short mThread_no;
    char pad2;
    unsigned char m5cb;
    char pad3[0x634 - 0x5cc];
    signed char m634;
    void thread_signal(int);
    void thread_reset(int);
    void thread_flow_reset(int);
    void ctrl_resume();
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, int blend);
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x30];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0x21c - 0x38];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x4cd - 0x220];
    signed char m4cd;               // +0x4cd
    unsigned char _pad_4ce[0x739 - 0x4ce];
    unsigned char mRno1;            // +0x739
    unsigned char _pad_73a[0xa00 - 0x73a];
    classEM_CONTROLLER *mpController_adr; // +0xa00
};

extern "C" void damage_quit(classEMNPC_EX *, int);

inline void Em09_swoon_resume(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    short no = pCtrl->mThread_no;
    EMC_THREAD_WORK *pTh = &pCtrl->mThread[no];
    EMC_DATA *pData;
    if (no != 1) {
        pTh->m4 = 2;
        pCtrl->mThread_no = 1;
        pData = pCtrl->mpData;
        if (pData->m0 != 0 && pCtrl->m634 == 0) {
            pTh->m4c = pData->mTbl[pData->m5];
        }
        pCtrl->thread_signal(pCtrl->mThread_no);
    }
    pCtrl->m5cb = 1;
    pCtrl->thread_reset(0);
    pCtrl->thread_reset(1);
    pCtrl->thread_flow_reset(1);
    pCtrl->m5cb = 2;
}

void em09_damage_sprinkle_lime(classEMNPC_EX *pEm)
{
    classEM_CONTROLLER *pCtrl = pEm->mpController_adr;

    switch (pEm->mRno1) {
    case 0:
        pEm->mpMotion->set(0xaa1, 64);
        pEm->mCondition2 |= 1;
        pEm->mRno1++;
    case 1:
        if (pEm->mpMotion->end_check(0)) {
            pEm->m4cd = 0;
            damage_quit(pEm, 1);
            pCtrl->ctrl_resume();
            Em09_swoon_resume(pEm, pCtrl);
        }
        break;
    }
    pEm->mCondition2 |= 2;
}

#endif
