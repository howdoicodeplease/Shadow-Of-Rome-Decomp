// Recovered from com_attack.cpp: Com_attack_morningstar_normal at 0x1e4390, 424 bytes.
// group3 clean C

#ifndef RECOVERED_COM_ATTACK_MORNINGSTAR_NORMAL_CPP
#define RECOVERED_COM_ATTACK_MORNINGSTAR_NORMAL_CPP

// Com_attack_morningstar_normal at 0x1e4390 (com_attack.cpp).

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void frame_add_set(int frame, int blend);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;              // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion_spline;   // +0x21c
    unsigned char _pad_220[0x624 - 0x220];
    signed char mCom_attack_rno0;          // +0x624
    unsigned char _pad_625[0x630 - 0x625];
    unsigned int m630;                     // +0x630
    unsigned char _pad_634[0x64f - 0x634];
    signed char m64f;                      // +0x64f

    void com_wep_ex_motion_set(int no, int mode);
    void com_attack_param_init(int type, int no);
    void com_attack_param_set();
};

int Com_attack_morningstar_normal(classCHARACTER *pCom)
{
    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->mCondition |= 0x80000000UL;
        pCom->com_attack_param_init(1, 0);
        pCom->com_wep_ex_motion_set(1, 0);
        pCom->mpMotion_spline->frame_add_set(2637, 64);
        pCom->mCom_attack_rno0++;
    case 1:
        if (pCom->mpMotion_spline->end_check(0)) {
            pCom->mpMotion_spline->frame_add_set(846, 80);
            pCom->mCom_attack_rno0++;
            pCom->m64f = 1;
        }
        break;
    case 2:
        if (pCom->mpMotion_spline->end_check(0)) {
            pCom->mpMotion_spline->frame_add_set(1615, 64);
            pCom->mCom_attack_rno0++;
            pCom->m64f = 2;
        } else if (pCom->m630 & 0x20000) {
            pCom->mCom_attack_rno0--;
            pCom->m64f = 2;
        }
        break;
    case 3:
        if (pCom->mpMotion_spline->end_check(0)) {
            return 1;
        }
        break;
    }
    pCom->com_attack_param_set();
    return 0;
}

#endif
