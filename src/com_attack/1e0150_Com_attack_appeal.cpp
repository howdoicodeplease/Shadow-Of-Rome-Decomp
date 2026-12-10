// Recovered from com_attack.cpp: Com_attack_appeal at 0x1e0150, 364 bytes.
// group3 clean C

#ifndef RECOVERED_COM_ATTACK_APPEAL_CPP
#define RECOVERED_COM_ATTACK_APPEAL_CPP

// Com_attack_appeal at 0x1e0150 (com_attack.cpp).

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};

class classSAVEDATA {
public:
    void gain_career(int no, int add);
};

class classCHARACTER {
public:
    unsigned char m0;
    unsigned char m1; // +0x1
    unsigned char m2; // +0x2
    unsigned char _pad_3[29];
    unsigned long mCondition; // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x4ca - 0x220];
    signed char m4ca; // +0x4ca
    unsigned char _pad_4cb[0x51c - 0x4cb];
    void *mpWeapon_r; // +0x51c
    void *mpWeapon_l; // +0x520
    unsigned char _pad_524[0x624 - 0x524];
    signed char mCom_attack_rno0; // +0x624
    void com_wep_ex_motion_set(int a, int b);
};

extern classSAVEDATA DAT_00551c00;

int Com_attack_appeal(classCHARACTER *pCom)
{
    int mot;

    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->mCondition |= 0x80000000UL;
        if (pCom->m1 == 0) {
            if (pCom->m4ca) {
                mot = 155;
            } else if (pCom->m2 == 6 && !pCom->mpWeapon_r && !pCom->mpWeapon_l) {
                mot = 154;
            } else {
                mot = 42;
            }
            DAT_00551c00.gain_career(23, 1);
        } else {
            mot = 42;
        }
        pCom->com_wep_ex_motion_set(0, 0);
        pCom->mpMotion_spline->frame_add_set(mot | 0xa00, 64);
        pCom->mCom_attack_rno0++;
        break;
    case 1:
        if (pCom->mpMotion_spline->v1(0)) {
            return 1;
        }
        break;
    }
    pCom->mCondition &= ~0x40000000UL;
    pCom->mCondition |= 0x2000000;
    return 0;
}

#endif
