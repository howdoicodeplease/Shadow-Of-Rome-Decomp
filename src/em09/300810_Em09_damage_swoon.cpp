// Recovered from em09.cpp: Em09_damage_swoon at 0x300810, 992 bytes.
// group1 clean C

#ifndef RECOVERED_EM09_DAMAGE_SWOON_CPP
#define RECOVERED_EM09_DAMAGE_SWOON_CPP

// Recovered from em09.cpp: Em09_damage_swoon at 0x300810, 992 bytes.
// Swooning: starts damage 33 and runs the damage move (1). A grab (+0x9a0)
// goes to the held loop (20/21, motion 0xacc), a hit (+0x78a) to the hit
// reaction (10/11, motion 0xac6). While held, a release state (+0x9a1) of 0
// restarts and 3 goes to the wake-up (30/31, motion 0xac7), which quits the
// damage, resumes the controller and returns it to thread 1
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
    void frame_add_set(int frame, unsigned int blend);
};

struct SWOON_WORK {
    signed char mGrab;              // +0x0
    signed char mState;             // +0x1
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x30];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0x21c - 0x38];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x270 - 0x220];
    short mTimer;                   // +0x270
    unsigned char _pad_272[0x48e - 0x272];
    unsigned char m48e;             // +0x48e
    unsigned char _pad_48f[0x4cd - 0x48f];
    signed char m4cd;               // +0x4cd
    unsigned char _pad_4ce[0x514 - 0x4ce];
    int m514;                       // +0x514
    unsigned char _pad_518[0x738 - 0x518];
    unsigned char mRno0;            // +0x738
    unsigned char mRno1;            // +0x739
    unsigned char mRno2;            // +0x73a
    unsigned char mDmg_type;        // +0x73b
    unsigned char _pad_73c[0x78a - 0x73c];
    signed char mHit;               // +0x78a
    unsigned char _pad_78b[0x9a0 - 0x78b];
    SWOON_WORK mSwoon;              // +0x9a0
    unsigned char _pad_9a2[0xa00 - 0x9a2];
    classEM_CONTROLLER *mpController_adr; // +0xa00
};

extern "C" void damage_quit(classEMNPC_EX *, int);
extern "C" int com_damage_move(classEMNPC_EX *);
void Human_com_damage_set(classEMNPC_EX *, int, int, int, int, int);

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

inline int Em09_swoon_release(classEMNPC_EX *pEm, SWOON_WORK *pW)
{
    if (pW->mState == 0) {
        pEm->mRno1 = 0;
        return 1;
    }
    if (pW->mState == 3) {
        pEm->mRno1 = 30;
        return 1;
    }
    return 0;
}

void Em09_damage_swoon(classEMNPC_EX *pEm)
{
    classEM_CONTROLLER *pCtrl = pEm->mpController_adr;
    SWOON_WORK *pW = &pEm->mSwoon;

    switch (pEm->mRno1) {
    case 0:
        Human_com_damage_set(pEm, 33, pEm->mDmg_type, pEm->mTimer, 6, 0);
        pW->mGrab = 0;
        pEm->mHit = 0;
        pEm->m514 = 0;
        pEm->mTimer = 10;
        pEm->mRno1++;
    case 1:
        if (com_damage_move(pEm)) {
            pEm->m48e = 1;
            pEm->mRno1++;
        }
        if (pW->mGrab) {
            pEm->m48e = 1;
            pEm->mRno1 = 20;
        }
        if (pEm->mHit) {
            pEm->m48e = 1;
            pEm->mRno1 = 10;
            pEm->mHit = 0;
        }
        break;
    case 10:
        pEm->mpMotion->set(0xac6, 64);
        pEm->mRno1++;
    case 11:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->frame_add_set(0, 0);
            pEm->mRno1 = 30;
        }
        break;
    case 20:
        if (Em09_swoon_release(pEm, pW)) {
            break;
        }
        if (pW->mState == 1) {
            pEm->mpMotion->set(0xacc, 64);
            pEm->mRno1++;
        }
        pEm->mCondition2 |= 0x100000008;
        pW->mState = 0;
        break;
    case 21:
        if (Em09_swoon_release(pEm, pW)) {
            break;
        }
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->frame_add_set(0, 0);
            pEm->mRno1 = 20;
        }
        pEm->mCondition2 |= 0x100000008;
        pW->mState = 0;
        break;
    case 30:
        pEm->mpMotion->set(0xac7, 64);
        pEm->mRno1++;
    case 31:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->frame_add_set(0, 0);
            pEm->m48e = 0;
            pEm->m4cd = 0;
            damage_quit(pEm, 1);
            pCtrl->ctrl_resume();
            Em09_swoon_resume(pEm, pCtrl);
        }
        break;
    }
}

#endif
