// Recovered from npc01.cpp: Npc01_action_down at 0x2784c0, 384 bytes.
// big10 clean C

// Recovered from npc01.cpp: Npc01_action_down at 0x2784c0, 384 bytes.
// npc01 lies down: plays the down motion (one of two variants) for the
// time given by the current task parameter, then the get-up motion, then
// the recovery motion, and flags the action as ended.

#ifndef RECOVERED_NPC01_ACTION_DOWN_CPP
#define RECOVERED_NPC01_ACTION_DOWN_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void set(unsigned int no, unsigned int attr);
};
struct NPC01_FREE {
    char pad0[4];
    signed char m4;                 // +0x4
};
struct EMC_TASK_PARAM {
    char pad0[0x3c];
    int m3c;                        // +0x3c
};
class classEMNPC_EX {
public:
    char pad0[0x21c];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    char pad1[0x270 - 0x220];
    short mTimer0;                  // +0x270
    char pad2[0x9a0 - 0x272];
    NPC01_FREE mFree;               // +0x9a0
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;       // +0x631
    char pad1[0x698 - 0x632];
    signed char mAction_end_flag;   // +0x698
    char pad2[0xb54 - 0x699];
    EMC_TASK_PARAM *mpCurrent_param; // +0xb54
};

void Npc01_action_down(classEMNPC_EX *pNpc, classEM_CONTROLLER *pCtrl)
{
    NPC01_FREE *pFree = &pNpc->mFree;

    switch (pCtrl->mTask_rno1) {
    case 0:
        if (pFree->m4) {
            pNpc->mpMotion->set(301, 64);
        } else {
            pNpc->mpMotion->set(300, 64);
        }
        pNpc->mTimer0 = pCtrl->mpCurrent_param->m3c;
        pCtrl->mTask_rno1++;
    case 1:
        if (--pNpc->mTimer0 == 0) {
            if (pFree->m4) {
                pNpc->mpMotion->set(303, 64);
            } else {
                pNpc->mpMotion->set(302, 64);
            }
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
        if (pNpc->mpMotion->v1(0)) {
            pNpc->mpMotion->set(1280, 64);
            pCtrl->mAction_end_flag = 1;
            pCtrl->mTask_rno1++;
        }
        break;
    case 3:
        break;
    }
}

#endif
