// Recovered from em06.cpp: em2f_action_throw at 0x2b31b0, 268 bytes.
// em2f_action_throw matched (group2)

#ifndef RECOVERED_EM2F_ACTION_THROW_CPP
#define RECOVERED_EM2F_ACTION_THROW_CPP

// em2f_action_throw at 0x2b31b0 (em06.cpp).

class classCHARACTER;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int motion_end_check(int no);
    virtual void motion_set(int no, int blend);
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x20];
    unsigned long mStatus;          // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x21c - 0xa0];
    classMOTION_SPLINE * mpMotion;  // +0x21c
    unsigned char _pad_220[0x240 - 0x220];
    float mSpd_x;                   // +0x240
    unsigned char _pad_244[0x272 - 0x244];
    short mTimer1;                  // +0x272
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;       // +0x631
    unsigned char _pad_632[0x698 - 0x632];
    unsigned char m698;             // +0x698
};

extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void em2f_weapon_release(classEMNPC_EX *);

void em2f_action_throw(classEMNPC_EX * pEm, classEM_CONTROLLER * pEmctrl)
{
    switch (pEmctrl->mTask_rno1) {
    case 0:
        com_wep_ex_motion_set((classCHARACTER *)pEm, 4, 208);
        pEm->mpMotion->motion_set(2786, 64);
        frame_add_set(pEm->mpMotion, 512, 0);
        pEm->mTimer1 = 19;
        pEmctrl->mTask_rno1++;
    case 1:
        if (--pEm->mTimer1 == 0) {
            se_call(0x112f090a, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
            em2f_weapon_release(pEm);
        }
        if (pEm->mpMotion->motion_end_check(0)) {
            pEmctrl->m698 = 1;
        }
        break;
    }
    pEm->mSpd_x = 0.0f;
    pEm->mStatus |= 0x20000040;
}

#endif
