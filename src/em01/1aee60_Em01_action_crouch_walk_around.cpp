// Recovered from em01.cpp: Em01_action_crouch_walk_around at 0x1aee60, 648 bytes.
// tooling clean C

#ifndef RECOVERED_EM01_ACTION_CROUCH_WALK_AROUND_CPP
#define RECOVERED_EM01_ACTION_CROUCH_WALK_AROUND_CPP

// Em01_action_crouch_walk_around at 0x1aee60 (648 bytes, em01.cpp).

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int motion_end_check(int no);
    virtual void motion_set(int no, int blend);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    float mPos_x;              // +0x90
    unsigned char _pad_94[4];
    float mPos_z;              // +0x98
    unsigned char _pad_9c[0xb2 - 0x9c];
    short mDir_y;              // +0xb2
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[32];
    unsigned long mCondition;  // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    float mPos_x;              // +0x90
    unsigned char _pad_94[4];
    float mPos_z;              // +0x98
    unsigned char _pad_9c[0xb2 - 0x9c];
    short mDir_y;              // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE * mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x4c9 - 0x220];
    signed char mGuard_flag;   // +0x4c9
    signed char mCarry_flag;   // +0x4ca
    unsigned char _pad_4cb[0x4f5 - 0x4cb];
    signed char mWaist_dir_ctrl_flag; // +0x4f5
};

struct EM_ROUTE {
    unsigned char _pad_0[0x39];
    unsigned char m39;         // +0x39
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[1585];
    unsigned char mTask_rno1;  // +0x631
    unsigned char _pad_632[0x69c - 0x632];
    classCHARACTER * mpCharacter_target; // +0x69c
    unsigned char _pad_6a0[0xb54 - 0x6a0];
    EM_ROUTE * mpRoute;        // +0xb54
};

extern "C" unsigned int attr_get(classMOTION_SPLINE *, unsigned int);
extern "C" short Dir_get(float, float, float, float);
extern "C" short Dir_ck(short, short, short);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" int Dir_move(short *, short, short);
extern "C" unsigned int DAT_004ec270;

#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

void Em01_action_crouch_walk_around(classEMNPC_EX * pEm, classEM_CONTROLLER * pCtrl)
{
    classCHARACTER * pChr;
    int dir;
    int step;
    unsigned int now_attr;
    unsigned int attr;
    unsigned int mot;

    step = 0;
    now_attr = attr_get(pEm->mpMotion_spline, 0) & ~0x10;
    pEm->mCondition |= 2;
    pChr = pCtrl->mpCharacter_target;
    pEm->mGuard_flag = 0;
    switch (pCtrl->mTask_rno1) {
    case 0:
        switch (pCtrl->mpRoute->m39) {
        case 0:
            step = 18;
            break;
        case 1:
            step = 19;
            break;
        case 2:
            step = 19;
            if (pChr) {
                if (Dir_ck(pChr->mDir_y, (short)((Dir_get(pEm->mPos_x, pEm->mPos_z, pChr->mPos_x, pChr->mPos_z) + 2048) & 0xfff), 8) <= 0) {
                    step = 19;
                } else {
                    step = 18;
                }
            }
            break;
        case 3:
            step = (unsigned char)((RAND_STEP() & 0xf) < 8 ? 19 : 18);
            break;
        }
        com_wep_ex_motion_set(pEm, 0, 0);
        mot = pEm->mCarry_flag ? 197 : 38;
        if (step == 19) {
            attr = 64;
            if (!(now_attr & 0x80))
                attr |= 0x10;
            pEm->mpMotion_spline->motion_set(mot | 0x500, attr);
        } else {
            attr = 192;
            if (now_attr & 0x80)
                attr |= 0x10;
            pEm->mpMotion_spline->motion_set(mot | 0xfff0500, attr);
        }
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion_spline->motion_end_check(0)) {
            Human_action_end(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
        break;
    }
    if (pChr) {
        pEm->mWaist_dir_ctrl_flag = 1;
        dir = Dir_get(pEm->mPos_x, pEm->mPos_z, pChr->mPos_x, pChr->mPos_z);
        Dir_move(&pEm->mDir_y, dir, 128);
    }
}

#endif
