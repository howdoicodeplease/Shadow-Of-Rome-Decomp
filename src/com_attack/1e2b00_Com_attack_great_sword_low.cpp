// Recovered from com_attack.cpp: Com_attack_great_sword_low at 0x1e2b00, 224 bytes.
// group1 clean C

#ifndef RECOVERED_COM_ATTACK_GREAT_SWORD_LOW_CPP
#define RECOVERED_COM_ATTACK_GREAT_SWORD_LOW_CPP

// Recovered from com_attack.cpp: Com_attack_great_sword_low at 0x1e2b00, 224 bytes.
// Low great-sword swing: state 0 sets condition bit 31, initialises the attack
// and plays motion 2614/64, then falls into state 1, which charges and
// returns 1 when the motion ends.

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classWEAPON;

class classCHARACTER {
public:
    unsigned char _pad_0[32];
    unsigned long mCondition; // +0x20
    unsigned char _pad_28[500];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[764];
    classWEAPON *mpWeapon; // +0x51c
    unsigned char _pad_520[260];
    signed char mCom_attack_rno0; // +0x624
    unsigned char _pad_625[39];
    signed char mCom_attack_combo_count; // +0x64c
};

extern "C" void com_attack_param_init(classCHARACTER *, int, int);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void Com_attack_tame_ck(classCHARACTER *, int, int);
extern "C" void com_attack_param_set(classCHARACTER *);

int Com_attack_great_sword_low(classCHARACTER *pCom)
{
    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->mCondition |= 0x80000000UL;
        com_attack_param_init(pCom, 1, 0);
        com_wep_ex_motion_set(pCom, 0, 0);
        pCom->mpMotion_spline->frame_add_set(2614, 64);
        pCom->mCom_attack_combo_count = -1;
        pCom->mCom_attack_rno0++;
    case 1:
        Com_attack_tame_ck(pCom, 4, 1);
        if (pCom->mpMotion_spline->v1(0) != 0)
            return 1;
        break;
    }
    com_attack_param_set(pCom);
    return 0;
}

#endif
