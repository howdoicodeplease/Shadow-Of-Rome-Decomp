// Recovered from com_attack.cpp: Com_attack_kick at 0x1e2000, 312 bytes.

#ifndef RECOVERED_COM_ATTACK_KICK_CPP
#define RECOVERED_COM_ATTACK_KICK_CPP

// Sibling clone of Com_attack_great_sword_low (0x1e2b00) onto Com_attack_kick (0x1e2000) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// Recovered from com_attack.cpp: Com_attack_kick at 0x1e2b00, 224 bytes.
// group1 clean C

#ifndef RECOVERED_COM_ATTACK_GREAT_SWORD_LOW_CPP
#define RECOVERED_COM_ATTACK_GREAT_SWORD_LOW_CPP

// Recovered from com_attack.cpp: Com_attack_kick at 0x1e2b00, 224 bytes.
// Low great-sword swing: state 0 sets condition bit 31, initialises the attack
// and plays motion 1352/64, then falls into state 1, which charges and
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
    signed char m64d;                    // +0x64d
};

extern "C" void com_attack_param_init(classCHARACTER *, int, int);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void Com_attack_tame_ck(classCHARACTER *, int, int);
extern "C" void com_attack_param_set(classCHARACTER *);
extern "C" int frame_no_get__18classMOTION_SPLINEFUi(classMOTION_SPLINE *, unsigned int);
extern "C" void se_call(unsigned int, void *, void *, unsigned int, signed char, unsigned char);

int Com_attack_kick(classCHARACTER *pCom)
{
    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->mCondition |= 0x80000000UL;
        com_attack_param_init(pCom, 0, 1);
        com_wep_ex_motion_set(pCom, 4, 0);
        if (pCom->m64d)
            pCom->mpMotion_spline->frame_add_set(0xc0548, 64);
        else
            pCom->mpMotion_spline->frame_add_set(1352, 64);
        pCom->mCom_attack_rno0++;
        break;
    case 1:
        if (pCom->mpMotion_spline->v1(0) != 0)
            return 1;
        if (frame_no_get__18classMOTION_SPLINEFUi(pCom->mpMotion_spline, 0) == 20)
            se_call(0xa2f0600, pCom, (char *)pCom + 0x90, 0, 0, 0);
        break;
    }
    com_attack_param_set(pCom);
    return 0;
}

#endif

#endif
