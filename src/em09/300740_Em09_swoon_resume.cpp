// Recovered from em09.cpp: Em09_swoon_resume at 0x300740, 204 bytes.
// thread pointer taken before the compare

// Recovered from em09.cpp: Em09_swoon_resume at 0x300740, 204 bytes.
// Unless thread 1 is current: mark the current thread 2, switch to thread 1,
// copy its wait value from the action table and signal it. Then reset
// threads 0 and 1 with +0x5cb set to 1 during the reset and 2 after.

#ifndef RECOVERED_EM09_SWOON_RESUME_CPP
#define RECOVERED_EM09_SWOON_RESUME_CPP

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
};

void Em09_swoon_resume(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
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

#endif
