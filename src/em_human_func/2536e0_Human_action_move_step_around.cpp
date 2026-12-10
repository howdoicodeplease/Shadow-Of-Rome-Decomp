// Recovered from em_human_func.cpp: Human_action_move_step_around at 0x2536e0, 188 bytes.
// int step ternary gives movz

// Recovered from em_human_func.cpp: Human_action_move_step_around at 0x2536e0, 188 bytes.
// Sidestep, unmask the thread, and for action types 0-2 turn toward the
// target (step 128 when +0xbab is 0, else 1).

#ifndef RECOVERED_HUMAN_ACTION_MOVE_STEP_AROUND_CPP
#define RECOVERED_HUMAN_ACTION_MOVE_STEP_AROUND_CPP

class classCHARACTER {
public:
    char pad0[0x90];
    float mPos[4];
};
class classEMNPC_EX {
public:
    char pad0[0x90];
    float mPos[4];
    char padA0[0xb2 - 0xa0];
    short mb2;
    char padB4[0x4f5 - 0xb4];
    unsigned char m4f5;
};
struct EM_ACTION_DATA {
    char pad0[0x39];
    unsigned char m39;
};
class classEM_CONTROLLER {
public:
    char pad0[0x69c];
    classCHARACTER *mpTarget;
    char pad1[0xb54 - 0x6a0];
    EM_ACTION_DATA *mpAction;
    char pad2[0xbab - 0xb58];
    signed char mbab;
};
extern "C" void Human_action_move_sidestep(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void thread_unmask(classEM_CONTROLLER *, int);
extern "C" int Dir_get(float, float, float, float);
extern "C" int Dir_move(short *, short, short);

void Human_action_move_step_around(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    classCHARACTER *pTgt;
    short dir;
    int step;
    Human_action_move_sidestep(pEm, pCtrl);
    thread_unmask(pCtrl, 0);
    switch (pCtrl->mpAction->m39) {
    case 0:
    case 1:
    case 2:
        pTgt = pCtrl->mpTarget;
        if (pTgt != 0) {
            pEm->m4f5 = 1;
            dir = Dir_get(pEm->mPos[0], pEm->mPos[2], pTgt->mPos[0], pTgt->mPos[2]);
            step = pCtrl->mbab != 0 ? 1 : 0x80;
            Dir_move(&pEm->mb2, dir, step);
        }
        break;
    }
}

#endif
