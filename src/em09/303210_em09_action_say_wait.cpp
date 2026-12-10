// Recovered from em09.cpp: em09_action_say_wait at 0x303210, 256 bytes.
// Say wait: same as say wait end but the second frame request is replaced by func_23e230(motion,0,0).

#ifndef RECOVERED_EM09_ACTION_SAY_WAIT_CPP
#define RECOVERED_EM09_ACTION_SAY_WAIT_CPP

// Recovered from em09.cpp: em09_action_say_wait at 0x303100, 264 bytes.
// Cloned from em09_action_sword_fake (0x302d30); same body and constants, only the function name differs.

#ifndef RECOVERED_EM09_ACTION_SAY_WAIT_END_CPP
#define RECOVERED_EM09_ACTION_SAY_WAIT_END_CPP

// Recovered from em09.cpp: em09_action_say_wait at 0x302d30, 264 bytes.
// ORs 1 into pEm+0x20 and caches pCtrl->mpCharacter_target. State 0 calls func_1b6f40 and requests frame 2748/blend 64, then falls through. State 1, when the target is non-null, calls Dir_move(&pEm+0xb2, (short)Dir_get(pEm+0x90,pEm+0x98,target+0x90,target+0x98), 128); when the second motion virtual is nonzero it requests frame 2560/blend 64, calls func_253ba0 and advances.

#ifndef RECOVERED_EM09_ACTION_SWORD_FAKE_CPP
#define RECOVERED_EM09_ACTION_SWORD_FAKE_CPP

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
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);

void em09_action_say_wait(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    void *target = pCtrl->mpCharacter_target;

    *(unsigned long long *)((char *)pEm + 0x20) |= 1;
    switch (pCtrl->mTask_rno1) {
    case 0:
        func_1b6f40(pEm);
        pEm->mpMotion->frame_add_set(2748, 64);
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
            func_23e230(pEm->mpMotion, 0, 0);
            func_253ba0(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    }
}

#endif

#endif

#endif
