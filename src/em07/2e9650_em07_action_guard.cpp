// Recovered from em07.cpp: em07_action_guard at 0x2e9650, 216 bytes.
// exact

#ifndef RECOVERED_EM07_ACTION_GUARD_CPP
#define RECOVERED_EM07_ACTION_GUARD_CPP

// em07_action_guard (0x2e9650): holds the guard motion and keeps turning
// toward the guard target.

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, int attr);
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x90];
    float mPos_x;                       // +0x90
    float mPos_y;                       // +0x94
    float mPos_z;                       // +0x98
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x20];
    unsigned long mFlag;                // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    float mPos_x;                       // +0x90
    float mPos_y;                       // +0x94
    float mPos_z;                       // +0x98
    unsigned char _pad_9c[0xb2 - 0x9c];
    short mDir;                         // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;       // +0x21c
    unsigned char _pad_220[0x4c9 - 0x220];
    unsigned char mGuard;               // +0x4c9
};

class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    char pad632[0x698 - 0x632];
    unsigned char m698;
    char pad699[0x69c - 0x699];
    classOBJ_MODEL *mpTgt;              // +0x69c
};

short Dir_get(float, float, float, float);
int Dir_move(short *, short, short);

void em07_action_guard(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    classOBJ_MODEL *pObj = pCtrl->mpTgt;
    int tdir;

    pEm->mFlag |= 1;
    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->mpMotion->set(0xa30, 80);
        pEm->mGuard = 2;
        pCtrl->mTask_rno1 = 1;
    case 1:
        if (pEm->mpMotion->end_check(0))
            pCtrl->m698 = 1;
        break;
    }
    if (pObj) {
        tdir = Dir_get(pEm->mPos_x, pEm->mPos_z, pObj->mPos_x, pObj->mPos_z);
        Dir_move(&pEm->mDir, tdir, 128);
    }
}

#endif
