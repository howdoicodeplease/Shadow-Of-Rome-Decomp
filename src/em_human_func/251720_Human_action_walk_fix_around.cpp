// Recovered from em_human_func.cpp: Human_action_walk_fix_around at 0x251720, 488 bytes.
// big10 clean C

#ifndef RECOVERED_HUMAN_ACTION_WALK_FIX_AROUND_CPP
#define RECOVERED_HUMAN_ACTION_WALK_FIX_AROUND_CPP

// Recovered from em_human_func.cpp: Human_action_walk_fix_around at 0x251720.
#ifndef RECOVERED_Human_action_walk_fix_around_CPP
#define RECOVERED_Human_action_walk_fix_around_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    float mPos_x;                   // +0x90
    float mPos_y;                   // +0x94
    float mPos_z;                   // +0x98
    unsigned char _pad_9c[0xb2 - 0x9c];
    short mDir;                     // +0xb2
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x20];
    unsigned long long mFlag;       // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    float mPos_x;                   // +0x90
    float mPos_y;                   // +0x94
    float mPos_z;                   // +0x98
    unsigned char _pad_9c[0xb2 - 0x9c];
    short mDir;                     // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x4c4 - 0x220];
    int mScr_adj_flag;              // +0x4c4
    unsigned char _pad_4c8;
    signed char mGuard_flag;        // +0x4c9
};

struct WALK_INFO {
    unsigned char _pad_0[0x39];
    unsigned char mType;            // +0x39
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;       // +0x631
    unsigned char _pad_632[0x698 - 0x632];
    signed char mAction_end_flag;   // +0x698
    unsigned char _pad_699[0x69c - 0x699];
    classCHARACTER *mpTarget;       // +0x69c
    unsigned char _pad_6a0[0xb54 - 0x6a0];
    WALK_INFO *mpInfo;              // +0xb54
};

extern "C" void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);
int Dir_get(float, float, float, float);
extern "C" int Dir_ck(short, short, short);
extern "C" int Dir_move(short *, short, int);

void Human_action_walk_fix_around(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    classCHARACTER *pTgt;
    unsigned int motion;

    pEm->mFlag |= 2;
    pEm->mGuard_flag = 0;
    motion = 0;
    switch (pCtrl->mTask_rno1) {
    case 0:
        switch (pCtrl->mpInfo->mType) {
        case 0:
            motion = 13;
            break;
        case 1:
            motion = 14;
            break;
        case 2:
            pTgt = pCtrl->mpTarget;
            motion = 19;
            if (pTgt != 0) {
                if ((short)Dir_ck(pTgt->mDir, ((short)Dir_get(pEm->mPos_x, pEm->mPos_z, pTgt->mPos_x, pTgt->mPos_z) + 0x800) & 0xfff, 8) <= 0) {
                    motion = 14;
                } else {
                    motion = 13;
                }
            }
            break;
        }
        Human_motion_set(pEm, motion, 10, 64);
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion->end_check(0)) {
            pCtrl->mAction_end_flag = 1;
        }
        if (pEm->mScr_adj_flag) {
            pCtrl->mAction_end_flag = 1;
            Human_motion_set(pEm, 10, 10, 64);
            pCtrl->mTask_rno1 = 2;
        }
        break;
    case 2:
        break;
    }
    switch (pCtrl->mpInfo->mType) {
    case 0:
    case 1:
    case 2:
        if (pCtrl->mpTarget) {
            Dir_move(&pEm->mDir, (short)Dir_get(pEm->mPos_x, pEm->mPos_z, pCtrl->mpTarget->mPos_x, pCtrl->mpTarget->mPos_z), 128);
        }
        break;
    }
}

#endif

#endif
