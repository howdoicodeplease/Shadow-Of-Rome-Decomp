// Recovered from em06.cpp: em06_action_wait at 0x2b4780, 904 bytes.
// group2: from pl03_move_lockon with controller task rnos

// em06_action_wait at 0x2b4780, 904 bytes.

#ifndef RECOVERED_EM06_ACTION_WAIT_CPP
#define RECOVERED_EM06_ACTION_WAIT_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, unsigned int attr);
};

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x2
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                  // +0x90
};

struct EM06_SUB {
    unsigned char _pad_0[0x2c];
    signed char m2c;                // +0x2c
};

struct EM06_INFO {
    unsigned char _pad_0[0x3a4];
    EM06_SUB *m3a4;                 // +0x3a4
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;       // +0x631
    unsigned char mTask_rno2;       // +0x632
    unsigned char _pad_633[0x698 - 0x633];
    unsigned char m698;             // +0x698
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x68];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x12];
    short mDir;                     // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x20];
    unsigned int m240;              // +0x240
    unsigned char _pad_244[0x510 - 0x244];
    float mMotion_rate;             // +0x510
    classCHARACTER *mpTarget;       // +0x514
    unsigned char _pad_518[4];
    classWEAPON *mpWeapon;          // +0x51c
    unsigned char _pad_520[0x9a0 - 0x520];
    EM06_INFO *m9a0;                // +0x9a0
};

extern "C" int Dir_diff_get__Fii(int, int);
extern "C" int Dir_get__Fffff(float, float, float, float);
extern "C" void com_motion_rate_set__14classCHARACTERFfUi(classEMNPC_EX *, float, unsigned int);
extern "C" unsigned int frame_no_get__18classMOTION_SPLINEFUi(classMOTION_SPLINE *, unsigned int);

#define ABS(x) ((x) < 0 ? -(x) : (x))

void em06_action_wait(classEMNPC_EX * pEm, classEM_CONTROLLER * pEmctrl)
{
    classWEAPON * pWep;
    int dir0;
    int dir1;
    unsigned int motion0;
    unsigned int motion1;

    pWep = pEm->mpWeapon;
    if (!pEm->m9a0->m3a4->m2c) {
        switch (pEmctrl->mTask_rno1) {
        case 0:
            pEm->mpMotion->set(2560, 64);
            pEmctrl->mTask_rno1 = 1;
        case 1:
            if (pEm->mpMotion->end_check(0))
                pEmctrl->m698 = 1;
            break;
        }
        pEm->mCondition |= 1;
    } else {
        dir0 = (short)Dir_get__Fffff(pEm->mPos[0], pEm->mPos[2], pEm->mpTarget->mPos[0], pEm->mpTarget->mPos[2]);
        dir1 = Dir_diff_get__Fii(pEm->mDir, dir0);
        if (!pEmctrl->mTask_rno2 || (pEmctrl->mTask_rno2 == 1 && dir1 > 0) || (pEmctrl->mTask_rno2 == 2 && dir1 < 0)) {
            pEmctrl->mTask_rno1 = 0;
            if (dir1 < 0) pEmctrl->mTask_rno2 = 1;
            else pEmctrl->mTask_rno2 = 2;
        }
        switch (pEmctrl->mTask_rno1) {
        case 0:
            if (pWep) {
                switch (pWep->mId) {
                case 18:
                case 225:
                    if (dir1 > 0) dir1 -= 64;
                    else dir1 += 64;
                    break;
                }
                switch (pEmctrl->mTask_rno2) {
                case 1:
                    motion0 = 16;
                    motion1 = 17;
                    pEmctrl->mTask_rno1++;
                    break;
                case 2:
                    motion0 = 20;
                    motion1 = 21;
                    pEmctrl->mTask_rno1++;
                    break;
                case 3:
                    if (dir1 < 0) {
                        motion0 = 18;
                        motion1 = 19;
                        pEmctrl->mTask_rno2 = 1;
                    } else {
                        motion0 = 22;
                        motion1 = 23;
                        pEmctrl->mTask_rno2 = 2;
                    }
                    pEmctrl->mTask_rno1 += 2;
                    break;
                }
            } else {
                pEmctrl->mTask_rno1 += 3;
                motion0 = 0;
                motion1 = 0;
            }
            pEm->mpMotion->set(motion0 | 0x500, 0x50);
            if (motion0 != motion1)
                pEm->mpMotion->set(motion1 | 0x500 | frame_no_get__18classMOTION_SPLINEFUi(pEm->mpMotion, 0) << 16, 0x402);
        case 1:
            if (pEm->mpMotion->end_check(0)) {
                pEmctrl->mTask_rno1 = 0;
                pEmctrl->mTask_rno2 = 3;
            }
        case 2:
            if (pWep) {
                dir1 = ABS(dir1);
                if (dir1 < 512) dir1 = 512;
                if (dir1 > 1536) dir1 = 1536;
                dir0 = dir1 - 512;
                pEm->mMotion_rate = (float)ABS(dir0) / 1024.0f;
                com_motion_rate_set__14classCHARACTERFfUi(pEm, pEm->mMotion_rate, 2);
            }
            break;
        case 3:
            break;
        }
        pEm->mCondition |= 0x4000040;
    }
    pEm->m240 = 0;
}

#endif
