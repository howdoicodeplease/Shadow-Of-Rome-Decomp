// Recovered from com_attack.cpp: Com_attack_punch_r at 0x1e5000, 528 bytes.
// group3 clean C

#ifndef RECOVERED_COM_ATTACK_PUNCH_R_CPP
#define RECOVERED_COM_ATTACK_PUNCH_R_CPP

// Com_attack_punch_r at 0x1e5000, 528 bytes (com_attack.cpp).
// The right punch. State 0 sets the attack condition, picks the punch
// motion from the combo count (after taking over a queued combo count) and
// moves on. State 1 checks for the next combo hit (count 0 or 2) and goes
// back to state 0 on a hit; any other count ends the combo. State 2
// returns 1 when the motion ends. The attack parameters are updated while
// the punch runs.

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int motion, unsigned int attr);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;              // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion_spline;   // +0x21c
    unsigned char _pad_220[0x620 - 0x220];
    signed char m620;                      // +0x620
    unsigned char _pad_621[3];
    signed char mCom_attack_rno0;          // +0x624
    unsigned char _pad_625[0x64c - 0x625];
    signed char mCom_attack_combo_count;   // +0x64c
    signed char mCom_attack_combo_count_old; // +0x64d
    unsigned char _pad_64e[2];
    signed char m650;                      // +0x650

    void com_wep_ex_motion_set(int no, int mode);
    void com_attack_param_init(int type, int no);
    void com_attack_param_set();
};

int Com_attack_combo_ck(classCHARACTER *pCom, int no, unsigned int flag, int start, int end, int mode);

int Com_attack_punch_r(classCHARACTER *pCom)
{
    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->mCondition |= 0x80000000UL;
        pCom->com_wep_ex_motion_set(0, 0);
        if (pCom->m650 == 1) {
            pCom->m650 = pCom->m620;
            if (pCom->mCom_attack_combo_count_old == 2 || pCom->mCom_attack_combo_count_old == 4) {
                pCom->mCom_attack_combo_count = pCom->mCom_attack_combo_count_old;
            }
        }
        switch (pCom->mCom_attack_combo_count) {
        case 0:
        case 2:
            pCom->com_attack_param_init(0, 5);
            pCom->mpMotion_spline->set(2615, 64);
            break;
        case 4:
            pCom->com_attack_param_init(0, 7);
            pCom->mpMotion_spline->set(2745, 64);
            break;
        default:
            pCom->com_attack_param_init(0, 8);
            pCom->mpMotion_spline->set(2747, 64);
            break;
        }
        pCom->mCom_attack_rno0++;
        break;
    case 1:
        switch (pCom->mCom_attack_combo_count) {
        case 0:
        case 2:
            if (Com_attack_combo_ck(pCom, -1, 0x20000, 25, 30, 1)) {
                pCom->mCom_attack_combo_count++;
                pCom->mCom_attack_rno0--;
            }
            break;
        default:
            pCom->mCom_attack_combo_count = -1;
            pCom->mCom_attack_rno0++;
            break;
        }
    case 2:
        if (pCom->mpMotion_spline->end_check(0)) {
            return 1;
        }
        break;
    }
    pCom->com_attack_param_set();
    return 0;
}

#endif
