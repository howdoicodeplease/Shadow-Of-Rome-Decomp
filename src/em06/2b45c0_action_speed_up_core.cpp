// Recovered from em06.cpp: action_speed_up_core at 0x2b45c0, 284 bytes.
// action_speed_up_core

#ifndef RECOVERED_ACTION_SPEED_UP_CORE_CPP
#define RECOVERED_ACTION_SPEED_UP_CORE_CPP

// action_speed_up_core at 0x2b45c0 (284 bytes, em06.cpp).

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int motion_end_check(int no);
    virtual void motion_set(int no, int blend);
    unsigned char _pad_4[0x34 - 4];
    unsigned int mAttr;             // +0x34
};

struct CTRL01_FREE {
    unsigned char _pad_0[0x3c];
    int m3c;                        // +0x3c
    int m40;                        // +0x40
};

struct EMNPC_FREE_HEAD {
    unsigned char _pad_0[0x3a4];
    CTRL01_FREE * pCf;              // +0x3a4
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[32];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE * mpMotion_spline; // +0x21c
    unsigned char _pad_220[32];
    float mSpd_x;                   // +0x240
    unsigned char _pad_244[0x9a0 - 0x244];
    EMNPC_FREE_HEAD * mpCtrl;       // +0x9a0
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[1587];
    unsigned char mTask_rno3;       // +0x633
};

extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);

int action_speed_up_core(classEMNPC_EX * pEm, classEM_CONTROLLER * pEmctrl)
{
    CTRL01_FREE * pCf;

    pCf = pEm->mpCtrl->pCf;
    if (pCf->m40 < (pCf->m3c >> 2))
        return 1;
    switch (pEmctrl->mTask_rno3) {
    case 0:
        pEm->mpMotion_spline->motion_set(2569, 64);
        pEmctrl->mTask_rno3 = 1;
    case 1:
        if (frame_no_get(pEm->mpMotion_spline, 0) > 20) {
            pEm->mCondition |= 4;
            pEmctrl->mTask_rno3 = 2;
        }
        break;
    case 2:
        if (pEm->mpMotion_spline->motion_end_check(0))
            return 1;
        break;
    }
    pEm->mpMotion_spline->mAttr |= 8;
    pEm->mSpd_x = 0.0f;
    pEm->mCondition |= 2;
    return 0;
}

#endif
