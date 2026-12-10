// Recovered from em09.cpp: em09_action_drive_away at 0x302ff0, 264 bytes.
// Identical body to em09_action_sword_fake (0x302d30) with the state-0 frame changed from 2753 to 2750; the two retail functions differ by exactly that immediate.

#ifndef RECOVERED_EM09_ACTION_DRIVE_AWAY_CPP
#define RECOVERED_EM09_ACTION_DRIVE_AWAY_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};

class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long long m20;
    char pad1[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;
};

class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    char pad1[0x69c - 0x632];
    void *mpCharacter_target;
};

extern "C" void func_1b6f40(classEMNPC_EX *);
extern "C" int Dir_get(float, float, float, float);
extern "C" void Dir_move(short *, short, short);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);

void em09_action_drive_away(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    void *target = pCtrl->mpCharacter_target;

    *(unsigned long long *)((char *)pEm + 0x20) |= 1;
    switch (pCtrl->mTask_rno1) {
    case 0:
        func_1b6f40(pEm);
        pEm->mpMotion->frame_add_set(2750, 64);
        pCtrl->mTask_rno1 = 1;
    case 1:
        if (target != 0) {
            Dir_move((short *)((char *)pEm + 0xb2),
                     (short)Dir_get(*(float *)((char *)pEm + 0x90),
                             *(float *)((char *)pEm + 0x98),
                             *(float *)((char *)target + 0x90),
                             *(float *)((char *)target + 0x98)), 128);
        }
        if (pEm->mpMotion->v1(0) != 0) {
            pEm->mpMotion->frame_add_set(2560, 64);
            func_253ba0(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    }
}

#endif
