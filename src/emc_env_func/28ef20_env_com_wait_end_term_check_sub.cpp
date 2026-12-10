#ifndef RECOVERED_ENV_COM_WAIT_END_TERM_CHECK_SUB_CPP
#define RECOVERED_ENV_COM_WAIT_END_TERM_CHECK_SUB_CPP

// Recovered from emc_env_func.cpp: env_com_wait_end_term_check_sub at
// 0x28ef20, 280 bytes.  Loads the +0x640 model up front, then switches on id:
// 0 returns 1; 1/3 either decrement the +0xb70 timer or clear +0x634 when it
// is already <= 0; 2 checks the +0x63c state (0: +0xca4 bit 0, 1: second
// motion virtual) and then decrements +0xb70, clearing +0x634 when it reaches
// 0; default returns 0.  The 1/3 arm must be written as `if (mB70 <= 0) clear;
// else mB70--;` so MWCC emits retail's bgtz into the decrement path.

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};

class classCHARACTER {
public:
    char pad0[0x21c];
    classMOTION_SPLINE *mpMotion;
    char pad1[0xca4 - 0x220];
    signed char mCA4;
};

class classEM_CONTROLLER {
public:
    char pad0[0x634];
    unsigned char m634;
    char pad1[0x63c - 0x635];
    signed char m63c;
    char pad2[0x640 - 0x63d];
    classCHARACTER *mpObj;
    char pad3[0xb70 - 0x644];
    short mB70;
};

int env_com_wait_end_term_check_sub(classEM_CONTROLLER *pCtrl, int id)
{
    classCHARACTER *pObj = pCtrl->mpObj;

    switch (id) {
    case 0:
        break;
    case 1:
    case 3:
        if (pCtrl->mB70 <= 0)
            pCtrl->m634 = 0;
        else
            pCtrl->mB70--;
        break;
    case 2:
        switch (pCtrl->m63c) {
        case 0:
            if (pObj->mCA4 & 1) {
                pCtrl->mB70--;
                if (pCtrl->mB70 <= 0)
                    pCtrl->m634 = 0;
            }
            break;
        case 1:
            if (pObj->mpMotion->v1(0) != 0) {
                pCtrl->mB70--;
                if (pCtrl->mB70 <= 0)
                    pCtrl->m634 = 0;
            }
            break;
        }
        break;
    default:
        return 0;
    }
    return 1;
}

#endif
