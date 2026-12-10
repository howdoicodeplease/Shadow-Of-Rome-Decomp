// Recovered from npc01.cpp: Npc01_action_article_reaction at 0x278850, 480 bytes.
// big10 clean C

// Recovered from npc01.cpp: Npc01_action_article_reaction at 0x278850, 480 bytes.
// npc01 reacts to an article: one of two reaction motions (the second holds
// its neck still); when the task parameter asks for it, it follows with a
// second motion once the first reaches frame 71 (or 91), then ends the
// action when the last motion ends.

#ifndef RECOVERED_NPC01_ACTION_ARTICLE_REACTION_CPP
#define RECOVERED_NPC01_ACTION_ARTICLE_REACTION_CPP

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
    char pad0[0x39];
    unsigned char m39;              // +0x39
};
class classEMNPC_EX {
public:
    char pad0[0x30];
    unsigned long mCondition2;      // +0x30
    char pad1[0x21c - 0x38];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    char pad2[0x750 - 0x220];
    short mNeck_adj_flag;           // +0x750
    char pad3[0x9a0 - 0x752];
    NPC01_FREE mFree;               // +0x9a0
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;       // +0x631
    char pad1[0xb54 - 0x632];
    EMC_TASK_PARAM *mpCurrent_param; // +0xb54
};

extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, int);
extern "C" void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);

void Npc01_action_article_reaction(classEMNPC_EX *pNpc, classEM_CONTROLLER *pCtrl)
{
    NPC01_FREE *pFree = &pNpc->mFree;

    switch (pCtrl->mTask_rno1) {
    case 0:
        if (pFree->m4) {
            pNpc->mpMotion->set(0xa0a23, 64);
            pNpc->mNeck_adj_flag = 1;
            pCtrl->mTask_rno1 = 2;
        } else {
            pNpc->mpMotion->set(0xa0a22, 64);
            pCtrl->mTask_rno1 = 1;
        }
        break;
    case 1:
        if (pCtrl->mpCurrent_param->m39) {
            if (frame_no_get(pNpc->mpMotion, 0) > 70) {
                pNpc->mpMotion->set(50, 64);
                pCtrl->mTask_rno1 = 10;
            }
        } else {
            pCtrl->mTask_rno1 = 10;
        }
        break;
    case 2:
        if (pCtrl->mpCurrent_param->m39) {
            if (frame_no_get(pNpc->mpMotion, 0) > 90) {
                pNpc->mpMotion->set(51, 64);
                pNpc->mNeck_adj_flag = 1;
                pCtrl->mTask_rno1 = 10;
            }
        } else {
            pCtrl->mTask_rno1 = 10;
        }
        break;
    case 10:
        if (pNpc->mpMotion->v1(0)) {
            frame_add_set(pNpc->mpMotion, 0, 0);
            Human_action_end(pNpc, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    case 11:
        break;
    }
    pNpc->mCondition2 |= 2;
}

#endif
