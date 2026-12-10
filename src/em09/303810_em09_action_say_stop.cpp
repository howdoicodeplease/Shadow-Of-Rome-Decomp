// Recovered from em09.cpp: em09_action_say_stop at 0x303810, 368 bytes.
// group1 clean C

#ifndef RECOVERED_EM09_ACTION_SAY_STOP_CPP
#define RECOVERED_EM09_ACTION_SAY_STOP_CPP

// Recovered from em09.cpp: em09_action_say_stop at 0x303810, 368 bytes.
// Enemy 09 shouts "stop": plays motion 2738 facing the target, draws weapon
// 0x9f after frame 140 if empty-handed, then plays 1282 and ends.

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
    char pad28[0x90 - 0x28];
    float mPos[4];                  // +0x90
    char padA0[0xb2 - 0xa0];
    short mDir_y;                   // +0xb2
    char padB4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    char pad220[0x51c - 0x220];
    void *mpWeapon;                 // +0x51c
    char pad520[0x750 - 0x520];
    short m750;                     // +0x750
};

class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    char pad1[0x69c - 0x632];
    classEMNPC_EX *mpCharacter_target;
};

extern "C" void motion_adj_neck_dir(classEMNPC_EX *, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void weapon_equip(classEMNPC_EX *, int, int, int, int, float (*)[4], int);
extern "C" int Dir_get(float, float, float, float);
extern "C" void Dir_move(short *, short, short);
extern "C" void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);

void em09_action_say_stop(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    classEMNPC_EX *target = pCtrl->mpCharacter_target;

    pEm->m20 |= 1;
    switch (pCtrl->mTask_rno1) {
    case 0:
        motion_adj_neck_dir(pEm, -1);
        pEm->m750 = 0;
        pEm->mpMotion->frame_add_set(2738, 64);
        pCtrl->mTask_rno1 = 1;
    case 1:
        if (frame_no_get(pEm->mpMotion, 0) > 140) {
            if (pEm->mpWeapon == 0) {
                weapon_equip(pEm, 0x9f, 0, 0, 0, 0, -1);
            }
            pCtrl->mTask_rno1++;
        }
    case 2:
        if (target != 0) {
            Dir_move(&pEm->mDir_y, (short)Dir_get(pEm->mPos[0], pEm->mPos[2], target->mPos[0], target->mPos[2]), 128);
        }
        if (pEm->mpMotion->v1(0) != 0) {
            pEm->mpMotion->frame_add_set(1282, 64);
            Human_action_end(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    }
}

#endif
