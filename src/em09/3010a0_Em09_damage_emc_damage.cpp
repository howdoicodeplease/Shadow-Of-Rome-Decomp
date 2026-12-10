// Recovered from em09.cpp: Em09_damage_emc_damage at 0x3010a0, 668 bytes.
// small clean C

// Em09_damage_emc_damage  0x3010a0  (668 bytes)
// Controller-script damage for em09: runs the controller's special thread
// (sp1) each frame and, while requested, the enemy's task, until the script
// flags the end. Then it counterattacks with the weapon in hand, or quits
// the damage state and switches the controller back to thread 1
// (Em09_swoon_resume, inlined); after the weapon action ends it quits and
// switches back too.

#ifndef RECOVERED_EM09_DAMAGE_EMC_DAMAGE_CPP
#define RECOVERED_EM09_DAMAGE_EMC_DAMAGE_CPP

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

class classEM_CTRLCODE {
public:
    char pad0[0x24];
    EMC_THREAD_WORK mThread[8];
    EMC_DATA *mpData;               // +0x5c4
    short mThread_no;               // +0x5c8
    char pad2;
    unsigned char m5cb;             // +0x5cb
    char pad3[0x634 - 0x5cc];
    signed char m634;               // +0x634
    char pad4[0x63f - 0x635];
    unsigned char mSp1_exec;        // +0x63f
    char pad5[0xb8b - 0x640];
    signed char mSp1_end;           // +0xb8b
    void thread_signal(int);
    void thread_reset(int);
    void thread_flow_reset(int);
    int emc_main_sp1_exec();
};

class classEM_CONTROLLER : public classEM_CTRLCODE {
public:
    void after_sp1();
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x4cd];
    signed char m4cd;               // +0x4cd
    unsigned char _pad_4ce[0x739 - 0x4ce];
    unsigned char mRno1;            // +0x739
    unsigned char _pad_73a[0xa00 - 0x73a];
    classEM_CONTROLLER *mpController_adr; // +0xa00
    unsigned char _pad_a04[0xa14 - 0xa04];
    void (*mpTask)(classEMNPC_EX *); // +0xa14
};

void Human_damage_quit(classEMNPC_EX *pEm);
void Human_task(classEMNPC_EX *pEm);
int Human_wep_hand_check(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);
void Human_wep_hand_init(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl, int type);
int Human_wep_action_move(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);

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

void Em09_damage_emc_damage(classEMNPC_EX *pEm)
{
    classEM_CONTROLLER *pCtrl;
    int type;

    pCtrl = pEm->mpController_adr;
    if (!pCtrl) {
        Human_damage_quit(pEm);
        return;
    }
    switch (pEm->mRno1) {
    case 0:
        pCtrl->thread_reset(4);
        pCtrl->mSp1_end = 0;
        pEm->mRno1++;
    case 1:
        pCtrl->mSp1_exec = 1;
        pCtrl->emc_main_sp1_exec();
        pCtrl->after_sp1();
        if (!pCtrl->mSp1_end && (pCtrl->m634 != 0) != 0) {
            if (!pEm->mpTask)
                Human_task(pEm);
            else
                pEm->mpTask(pEm);
        }
        if (pCtrl->mSp1_end) {
            pEm->m4cd = 0;
            type = Human_wep_hand_check(pEm, pCtrl);
            if (type) {
                Human_wep_hand_init(pEm, pCtrl, type - 1);
                pEm->mRno1 = 2;
            } else {
                Human_damage_quit(pEm);
                Em09_swoon_resume(pEm, pCtrl);
            }
        }
        break;
    case 2:
        if (Human_wep_action_move(pEm, pCtrl)) {
            Human_damage_quit(pEm);
            Em09_swoon_resume(pEm, pCtrl);
        }
        break;
    }
}

#endif
