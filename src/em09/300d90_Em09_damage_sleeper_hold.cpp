// Recovered from em09.cpp: Em09_damage_sleeper_hold at 0x300d90, 408 bytes.
// group1 clean C

#ifndef RECOVERED_EM09_DAMAGE_SLEEPER_HOLD_CPP
#define RECOVERED_EM09_DAMAGE_SLEEPER_HOLD_CPP

// Recovered from em09.cpp: Em09_damage_sleeper_hold at 0x300d90, 408 bytes.
// Held in a sleeper hold: starts damage 31 and runs the damage move. When it
// ends, if the holder (+0x484) let go with state 1 it runs controller thread
// 3, keeps the down time and goes to main state 4 (sub state 1); otherwise
// it quits the hold, resumes the controller and returns it to thread 1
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
    void sys_call_thread_exec(int);
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, int blend);
};

class classHOLDER {
public:
    unsigned char _pad_0[0x621];
    signed char mHold_state;        // +0x621
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x30];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0x21c - 0x38];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x270 - 0x220];
    short mTimer;                   // +0x270
    unsigned char _pad_272[0x484 - 0x272];
    classHOLDER *mpHolder;          // +0x484
    unsigned char _pad_488[0x4cd - 0x488];
    signed char m4cd;               // +0x4cd
    unsigned char _pad_4ce[0x666 - 0x4ce];
    short mDown_time;               // +0x666
    unsigned char _pad_668[0x738 - 0x668];
    unsigned char mRno0;            // +0x738
    unsigned char mRno1;            // +0x739
    unsigned char mRno2;            // +0x73a
    unsigned char mDmg_type;        // +0x73b
    unsigned char _pad_73c[0xa00 - 0x73c];
    classEM_CONTROLLER *mpController_adr; // +0xa00
};

extern "C" void hold_damage_quit(classEMNPC_EX *);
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

void Em09_damage_sleeper_hold(classEMNPC_EX *pEm)
{
    classEM_CONTROLLER *pCtrl = pEm->mpController_adr;
    classHOLDER *pHold = pEm->mpHolder;

    switch (pEm->mRno1) {
    case 0:
        Human_com_damage_set(pEm, 31, 0, 0, 6, 0);
        pEm->mRno1++;
    case 1:
        if (com_damage_move(pEm)) {
            switch (pHold->mHold_state) {
            case 1:
                pCtrl->sys_call_thread_exec(3);
                pEm->mTimer = pEm->mDown_time;
                *(int *)&pEm->mRno0 = 0x1000004;
                break;
            case 2:
            default:
                pEm->m4cd = 0;
                hold_damage_quit(pEm);
                pCtrl->ctrl_resume();
                Em09_swoon_resume(pEm, pCtrl);
                break;
            }
        }
        break;
    }
}

#endif
