// Recovered from em09.cpp: Em09_damage_drag at 0x300bf0, 404 bytes.
// group1 clean C

#ifndef RECOVERED_EM09_DAMAGE_DRAG_CPP
#define RECOVERED_EM09_DAMAGE_DRAG_CPP

// Recovered from em09.cpp: Em09_damage_drag at 0x300bf0, 404 bytes.
// Being dragged: starts damage 32 with the hit's damage type, then runs the
// damage move. When it ends standing (2) it quits the damage, resumes the
// controller and returns it to thread 1 (Em09_swoon_resume, inlined); when
// it ends down (1) it keeps the down time and goes to main state 4.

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
    unsigned char _pad_220[0x270 - 0x220];
    short mTimer;                   // +0x270
    unsigned char _pad_272[0x4cd - 0x272];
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

void Em09_damage_drag(classEMNPC_EX *pEm)
{
    classEM_CONTROLLER *pCtrl = pEm->mpController_adr;

    switch (pEm->mRno1) {
    case 0:
        Human_com_damage_set(pEm, 32, pEm->mDmg_type, 600, 6, 0);
        pEm->mRno1++;
    case 1:
        switch (com_damage_move(pEm)) {
        case 1:
            pEm->mTimer = pEm->mDown_time;
            pEm->mCondition2 |= 0x100000008;
            *(int *)&pEm->mRno0 = 4;
            break;
        case 2:
            pEm->m4cd = 0;
            damage_quit(pEm, 1);
            pCtrl->ctrl_resume();
            Em09_swoon_resume(pEm, pCtrl);
            break;
        }
        break;
    }
}

#endif
