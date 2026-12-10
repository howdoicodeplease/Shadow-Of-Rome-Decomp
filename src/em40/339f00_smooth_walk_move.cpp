// Recovered from em40.cpp: smooth_walk_move at 0x339f00, 372 bytes.
// smooth_walk_move

#ifndef RECOVERED_SMOOTH_WALK_MOVE_CPP
#define RECOVERED_SMOOTH_WALK_MOVE_CPP

// smooth_walk_move  0x339f00  (372 bytes)
// Em40 smooth walk: state 0 starts the turn-in motion once the walk motion
// ends (or reaches frame 43 for the alternate walk) and returns 1; states 1
// and 2 blend into the right or left walk when their motion is done.

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void mot_set(unsigned int mot, unsigned int attr);
    unsigned int frame_no_get(unsigned int no);
};

struct EM40_FREE {
    unsigned char _pad_0[0x11];
    signed char mWalk_alt;          // +0x11
    unsigned char _pad_12;
    signed char mWalk_rno;          // +0x13
    short mBlend_dir;               // +0x14
    unsigned char mWalk_on;         // +0x16
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x21c];
    classMOTION_SPLINE *mpMot;      // +0x21c
    unsigned char _pad_220[0x750 - 0x220];
    short m750;                     // +0x750
    void motion_adj_neck_dir(int);
};

class classEMNPC_EX : public classEMNPC_CORE {
public:
    unsigned char _pad_754[0x9a0 - 0x754];
    EM40_FREE mFree;                // +0x9a0
};

class classEM_CONTROLLER;

void smooth_walk_blend_r(classEMNPC_EX *pEm, short dir);
void smooth_walk_blend_l(classEMNPC_EX *pEm, short dir);

int smooth_walk_move(classEMNPC_EX *pEm, classEM_CONTROLLER *)
{
    EM40_FREE *pFree;

    pFree = &pEm->mFree;
    switch (pFree->mWalk_rno) {
    case 0:
        pFree->mWalk_on = 1;
        pEm->mpMot->end_check(2);
        if (pFree->mWalk_alt == 0) {
            if (pEm->mpMot->end_check(0)) {
                pEm->motion_adj_neck_dir(-1);
                pEm->m750 = 3;
                pEm->mpMot->mot_set(0xa01, 64);
                return 1;
            }
        } else {
            if (pEm->mpMot->frame_no_get(0) == 43) {
                pEm->motion_adj_neck_dir(-1);
                pEm->m750 = 3;
                pEm->mpMot->mot_set(0x2c0a01, 64);
                return 1;
            }
        }
        break;
    case 1:
        if (pEm->mpMot->end_check(0)) {
            smooth_walk_blend_r(pEm, pFree->mBlend_dir);
            pFree->mWalk_rno = 0;
        }
        break;
    case 2:
        if (pEm->mpMot->frame_no_get(0) >= 44) {
            smooth_walk_blend_l(pEm, pFree->mBlend_dir);
            pFree->mWalk_rno = 0;
        }
        break;
    }
    return 0;
}

#endif
