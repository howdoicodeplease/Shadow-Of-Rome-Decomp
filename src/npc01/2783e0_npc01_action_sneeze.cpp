// Recovered from npc01.cpp: npc01_action_sneeze at 0x2783e0, 216 bytes.
// Sneeze: state 0 runs motion_adj_neck_dir(pNpc,-1), m750=0, frame 2600/64; state 1 plays 1280/64, sets m698 and advances; tail ORs 2 into +0x30.

#ifndef RECOVERED_NPC01_ACTION_SNEEZE_CPP
#define RECOVERED_NPC01_ACTION_SNEEZE_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classEMNPC_EX {
public:
    char pad0[0x21c];
    classMOTION_SPLINE *mpMotion;
    char pad1[0x750 - 0x220];
    short m750;
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    char pad1[0x698 - 0x632];
    unsigned char m698;
};
extern "C" void motion_adj_neck_dir(void *, int);

void npc01_action_sneeze(classEMNPC_EX *pNpc, classEM_CONTROLLER *pCtrl)
{
    switch (pCtrl->mTask_rno1) {
    case 0:
        motion_adj_neck_dir(pNpc, -1);
        pNpc->m750 = 0;
        pNpc->mpMotion->frame_add_set(2600, 64);
        pCtrl->mTask_rno1++;
    case 1:
        if (pNpc->mpMotion->v1(0) != 0) {
            pNpc->mpMotion->frame_add_set(1280, 64);
            pCtrl->m698 = 1;
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
        break;
    }
    *(unsigned long long *)((char *)pNpc + 0x30) |= 2;
}

#endif
