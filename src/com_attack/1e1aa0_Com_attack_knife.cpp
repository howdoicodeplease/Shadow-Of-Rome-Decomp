// Recovered from com_attack.cpp: Com_attack_knife at 0x1e1aa0, 256 bytes.
// group1 clean C

#ifndef RECOVERED_COM_ATTACK_KNIFE_CPP
#define RECOVERED_COM_ATTACK_KNIFE_CPP

// Recovered from com_attack.cpp: Com_attack_knife at 0x1e1aa0, 256 bytes.
// Knife stab: state 0 sets condition bit 31, initialises the attack with
// the weapon motion and plays motion 0xaf1 (start frame 5 when status bit 30
// is set), clears the control code and ends any combo past 1; state 1
// returns 1 when the motion ends.

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};

class classCHARACTER {
public:
    unsigned char _pad_0[32];
    unsigned long mCondition;               // +0x20
    unsigned long mStatus;                  // +0x28
    unsigned char _pad_30[0x21c - 0x30];
    classMOTION_SPLINE *mpMotion_spline;    // +0x21c
    unsigned char _pad_220[0x624 - 0x220];
    signed char mCom_attack_rno0;           // +0x624
    unsigned char _pad_625[0x64c - 0x625];
    signed char mCom_attack_combo_count;    // +0x64c
    unsigned char _pad_64d[2];
    signed char mEm_ctrl_no;                // +0x64f
};

extern "C" void com_attack_param_init(classCHARACTER *, int, int);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void com_attack_param_set(classCHARACTER *);

int Com_attack_knife(classCHARACTER *pCom)
{
    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->mCondition |= 0x80000000UL;
        com_attack_param_init(pCom, 2, 0);
        com_wep_ex_motion_set(pCom, 1, 0);
        pCom->mpMotion_spline->frame_add_set(((pCom->mStatus & 0x40000000) ? 5 : 0) << 16 | 0xaf1, 64);
        pCom->mEm_ctrl_no = 0;
        if (pCom->mCom_attack_combo_count >= 2) {
            pCom->mCom_attack_combo_count = -1;
        }
        pCom->mCom_attack_rno0++;
        break;
    case 1:
        if (pCom->mpMotion_spline->v1(0) != 0)
            return 1;
        break;
    }
    com_attack_param_set(pCom);
    return 0;
}

#endif
