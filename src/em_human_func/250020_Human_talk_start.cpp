// Recovered from em_human_func.cpp: Human_talk_start at 0x250020, 184 bytes.
// small thread clean C

#ifndef RECOVERED_HUMAN_TALK_START_CPP
#define RECOVERED_HUMAN_TALK_START_CPP

// Human_talk_start  0x250020  (184 bytes)  from em_human_func.cpp
// Hands camera/control to Human_talk_pl_ctrl; on failure ends the talk,
// otherwise suspends the NPC's controller and flags the player as talking.

class classCHARACTER;
class classEMNPC_CORE;
class classEM_CTRLCODE;
class classOBJ_MODEL;

class classPLAYER {
public:
    char pad0[0x20];
    unsigned long long mFlag;
};

class classEM_CONTROLLER {
public:
    char pad0[0x698];
    unsigned char m698;
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[22];
    unsigned char mRno2; // +0x16
    unsigned char mRno3; // +0x17
    unsigned char _pad_18[0xa00 - 0x18];
    classEM_CONTROLLER *mpController_adr; // +0xa00
};

extern classPLAYER *DAT_004e6e60;

extern "C" int aux_control_start(classPLAYER *, classEMNPC_EX *, void *, unsigned int, unsigned int);
extern "C" void talk_quit(classEMNPC_EX *);
extern "C" void thread_all_suspend(classEM_CONTROLLER *);
extern "C" void sensor_suspend(classEM_CONTROLLER *);
extern "C" void Human_talk_pl_ctrl(void);

void Human_talk_start(classEMNPC_EX *pEm)
{
    classPLAYER *pPl = DAT_004e6e60;
    classEM_CONTROLLER *pCtrl = pEm->mpController_adr;

    if (aux_control_start(pPl, pEm, (void *)Human_talk_pl_ctrl, 0, 0) < 0) {
        talk_quit(pEm);
        return;
    }
    if (pCtrl) {
        thread_all_suspend(pCtrl);
        sensor_suspend(pCtrl);
        pCtrl->m698 = 1;
    }
    pEm->mRno2++;
    pEm->mRno3 = 0;
    pPl->mFlag |= 0x20000000000000ULL;
}

#endif
