// Recovered from em06.cpp: em06_atck_normal_r at 0x2b2fd0, 456 bytes.
// exact; shift stored in dir1 before the or

#ifndef RECOVERED_EM06_ATCK_NORMAL_R_CPP
#define RECOVERED_EM06_ATCK_NORMAL_R_CPP

// em06_atck_normal_r (0x2b2fd0): right-hand normal attack; after the swing
// turns toward the target with a blended follow-up motion.

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, int attr);
    unsigned int frame_no_get(unsigned int);
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[2];
    unsigned char mType;                // +0x02
    unsigned char _pad_3[0x90 - 3];
    float mPos_x;                       // +0x90
    float mPos_y;                       // +0x94
    float mPos_z;                       // +0x98
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    float mPos_x;                       // +0x90
    float mPos_y;                       // +0x94
    float mPos_z;                       // +0x98
    unsigned char _pad_9c[0xb2 - 0x9c];
    short mDir;                         // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;       // +0x21c
    unsigned char _pad_220[0x510 - 0x220];
    float mMotion_rate;                 // +0x510
    classOBJ_MODEL *mpTgt;              // +0x514
    unsigned char _pad_518[0x51c - 0x518];
    classOBJ_MODEL *mpWep;              // +0x51c
    unsigned char _pad_520[0x622 - 0x520];
    short m622;                         // +0x622

    void com_attack_init(int, int, int);
    int com_attack_move();
    void com_motion_rate_set(float, unsigned int);
};

class classEMNPC_EX : public classCHARACTER {
};

class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    unsigned char mTask_rno2;
    char pad633[0x698 - 0x633];
    unsigned char m698;
};

short Dir_get(float, float, float, float);
int Dir_diff_get(int, int);

void em06_atck_normal_r(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    int dir0;
    int dir1;
    unsigned int motion0;
    unsigned int motion1;

    if (!pEm->mpTgt || !pEm->mpWep) {
        pCtrl->m698 = 1;
        pCtrl->mTask_rno1 = 2;
        return;
    }
    switch (pCtrl->mTask_rno1) {
    case 0:
        switch (pEm->mpWep->mType) {
        case 18:
        case 225:
            pEm->com_attack_init(28, 0, pEm->m622);
            break;
        case 20:
            pEm->com_attack_init(28, 1, pEm->m622);
            break;
        default:
            pEm->com_attack_init(27, 0, pEm->m622);
            break;
        }
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->com_attack_move()) {
            dir0 = Dir_diff_get(pEm->mDir, Dir_get(pEm->mPos_x, pEm->mPos_z, pEm->mpTgt->mPos_x, pEm->mpTgt->mPos_z));
            if (dir0 < 0) {
                motion0 = 18;
                motion1 = 19;
            } else {
                motion0 = 22;
                motion1 = 23;
            }
            pEm->mpMotion->set(motion0 | 0x500, 80);
            dir1 = pEm->mpMotion->frame_no_get(0) << 16;
            pEm->mpMotion->set(motion1 | 0x500 | dir1, 0x402);
            pEm->com_motion_rate_set(pEm->mMotion_rate, 2);
            pCtrl->m698 = 1;
            pCtrl->mTask_rno1 = 0;
            pCtrl->mTask_rno2 = 3;
        }
        break;
    }
}

#endif
