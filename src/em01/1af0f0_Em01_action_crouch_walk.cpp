// Recovered from em01.cpp: Em01_action_crouch_walk at 0x1af0f0, 336 bytes.
// Em01_action_crouch_walk

#ifndef RECOVERED_EM01_ACTION_CROUCH_WALK_CPP
#define RECOVERED_EM01_ACTION_CROUCH_WALK_CPP

// Em01_action_crouch_walk at 0x1af0f0 (336 bytes, em01.cpp).

class classCHARACTER;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int motion_end_check(int no);
    virtual void motion_set(int no, int blend);
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[32];
    unsigned long mCondition;  // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE * mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x4c9 - 0x220];
    signed char mGuard_flag;   // +0x4c9
    signed char mCarry_flag;   // +0x4ca
};

struct EM_ROUTE {
    unsigned char _pad_0[0x39];
    unsigned char m39;         // +0x39
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[1585];
    unsigned char mTask_rno1;  // +0x631
    unsigned char _pad_632[0xb54 - 0x632];
    EM_ROUTE * mpRoute;        // +0xb54
};

extern "C" unsigned int attr_get(classMOTION_SPLINE *, unsigned int);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);

void Em01_action_crouch_walk(classEMNPC_EX * pEm, classEM_CONTROLLER * pCtrl)
{
    unsigned int now_attr;
    unsigned int attr;
    unsigned int mot;

    pEm->mCondition |= 2;
    now_attr = attr_get(pEm->mpMotion_spline, 0) & ~0x10;
    pEm->mGuard_flag = 0;
    switch (pCtrl->mTask_rno1) {
    case 0:
        com_wep_ex_motion_set((classCHARACTER *)pEm, 0, 0);
        mot = pEm->mCarry_flag ? 205 : 37;
        if (!pCtrl->mpRoute->m39) {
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
}

#endif
