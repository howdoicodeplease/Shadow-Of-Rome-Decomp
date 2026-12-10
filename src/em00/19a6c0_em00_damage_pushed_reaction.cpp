// Recovered from em00.cpp: em00_damage_pushed_reaction at 0x19a6c0, 376 bytes.
// group3 clean C

#ifndef RECOVERED_EM00_DAMAGE_PUSHED_REACTION_CPP
#define RECOVERED_EM00_DAMAGE_PUSHED_REACTION_CPP

// Recovered from em00.cpp: em00_damage_pushed_reaction at 0x19a6c0,
// 376 bytes.
// Reaction to being pushed: step 0 plays a push motion picked from where
// the pusher stands (78 in front, 49 behind, 50/79 to the side), step 1 waits
// for it to end, then quits the damage and resumes the controller.

#define ABS(x) ((x) < 0 ? -(x) : (x))

class classEM_CONTROLLER {
public:
    void ctrl_resume();
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, int blend);
    void frame_add_set(int frame, unsigned int blend);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    float mPos_x;                       // +0x90
    float mPos_y;                       // +0x94
    float mPos_z;                       // +0x98
    unsigned char _pad_9c[0xb2 - 0x9c];
    short mDir;                         // +0xb2
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x90];
    float mPos_x;                       // +0x90
    float mPos_y;                       // +0x94
    float mPos_z;                       // +0x98
    unsigned char _pad_9c[0xb2 - 0x9c];
    short mDir;                         // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;       // +0x21c
    unsigned char _pad_220[0x739 - 0x220];
    unsigned char mDmg_rno;             // +0x739
    unsigned char _pad_73a[0x750 - 0x73a];
    short m750;                         // +0x750
    unsigned char _pad_752[0xa00 - 0x752];
    classEM_CONTROLLER *mpCtrl;         // +0xa00
};

extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" classCHARACTER *pushed_work_get(classEMNPC_EX *);
extern "C" void motion_adj_neck_dir(classEMNPC_EX *, int);
extern "C" void damage_quit(classEMNPC_EX *, int);
short Dir_get(float, float, float, float);
int Dir_diff_get(int, int);

void em00_damage_pushed_reaction(classEMNPC_EX *pEm)
{
    classEM_CONTROLLER *pCtrl = pEm->mpCtrl;
    classCHARACTER *pPush;
    unsigned int motion;
    int diff;

    switch (pEm->mDmg_rno) {
    case 0:
        motion = 78;
        com_wep_ex_motion_set(pEm, 0, 0);
        pPush = pushed_work_get(pEm);
        if (pPush != 0) {
            diff = Dir_diff_get(pEm->mDir, Dir_get(pEm->mPos_x, pEm->mPos_z, pPush->mPos_x, pPush->mPos_z));
            if (ABS(diff) > 0x400) {
                motion = 49;
            }
            if (ABS(diff) > 0x300 && ABS(diff) < 0x500) {
                motion = 50;
                if (diff < 0) {
                    motion = 79;
                }
            }
        }
        pEm->mpMotion->set(motion | 0xa00, 64);
        motion_adj_neck_dir(pEm, -1);
        pEm->m750 = 1;
        pEm->mDmg_rno++;
    case 1:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->frame_add_set(0, 0);
            damage_quit(pEm, 1);
            pCtrl->ctrl_resume();
            pEm->mDmg_rno++;
        }
        break;
    }
}

#endif
