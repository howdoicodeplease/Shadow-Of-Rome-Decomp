// Recovered from em40.cpp: smooth_walk_init at 0x33a380, 472 bytes.
// em40 smooth walk setup; no helpers

// smooth_walk_init  0x33a380  (472 bytes)
// Em40 smooth walk setup: remembers the turn direction and, when already
// walking the other way, starts the turn-in motion from the current walk
// phase (state 1 right, 2 left); otherwise blends straight into the walk.

#ifndef RECOVERED_SMOOTH_WALK_INIT_CPP
#define RECOVERED_SMOOTH_WALK_INIT_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void mot_set(unsigned int mot, unsigned int attr);
    int motion_no_get(unsigned int no);
    unsigned int frame_no_get(unsigned int no);
};

struct EM40_FREE {
    unsigned char _pad_0[0x11];
    signed char mWalk_alt;          // +0x11
    signed char mWalk_alt_old;      // +0x12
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

void smooth_walk_init(classEMNPC_EX *pEm, classEM_CONTROLLER *, short turn_dir)
{
    EM40_FREE *pFree;
    int frame_no;

    pFree = &pEm->mFree;
    pFree->mWalk_alt_old = pFree->mWalk_alt;
    pFree->mWalk_rno = 0;
    pFree->mBlend_dir = turn_dir;
    if (turn_dir <= 0) {
        pFree->mWalk_alt = 0;
        if ((unsigned char)pEm->mpMot->motion_no_get(0) == 1 && pFree->mWalk_alt_old != 0) {
            frame_no = (pEm->mpMot->frame_no_get(0) + 1) % 90 + 180;
            if (pEm->mpMot->end_check(0)) {
                frame_no = 0;
            }
            pEm->motion_adj_neck_dir(-1);
            pEm->m750 = 3;
            pEm->mpMot->mot_set((frame_no << 16) | 0xa01, 64);
            pFree->mWalk_rno = 1;
        } else {
            smooth_walk_blend_r(pEm, turn_dir);
        }
    } else {
        pFree->mWalk_alt = 1;
        if ((unsigned char)pEm->mpMot->motion_no_get(0) == 1 && pFree->mWalk_alt_old == 0) {
            frame_no = (pEm->mpMot->frame_no_get(0) + 1) % 90;
            if (pEm->mpMot->end_check(0)) {
                frame_no = 0;
            }
            pEm->motion_adj_neck_dir(-1);
            pEm->m750 = 3;
            pEm->mpMot->mot_set((frame_no << 16) | 0xa01, 64);
            pFree->mWalk_rno = 2;
        } else {
            smooth_walk_blend_l(pEm, turn_dir);
        }
    }
}


#endif
