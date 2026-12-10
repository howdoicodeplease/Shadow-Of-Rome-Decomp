// Recovered from com_attack.cpp: Com_attack_punch_l at 0x1e4d80, 640 bytes.
// group3 clean C

#ifndef RECOVERED_COM_ATTACK_PUNCH_L_CPP
#define RECOVERED_COM_ATTACK_PUNCH_L_CPP

// Com_attack_punch_l at 0x1e4d80, 640 bytes (com_attack.cpp).
// The left punch, the mirror of Com_attack_punch_r.

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int motion, unsigned int attr);
};

class classCHARACTER {
public:
    unsigned char _pad_0[1];
    unsigned char m1;                      // +0x1
    unsigned char _pad_2[0x20 - 2];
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

int Com_attack_punch_l(classCHARACTER *pCom)
{
    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->mCondition |= 0x80000000UL;
        pCom->com_wep_ex_motion_set(1, 0);
        if (pCom->m650 == 0) {
            pCom->m650 = pCom->m620;
            if (pCom->mCom_attack_combo_count_old == 3) {
                pCom->mCom_attack_combo_count = pCom->mCom_attack_combo_count_old;
            }
        }
        if (pCom->m1 == 0) {
            switch (pCom->mCom_attack_combo_count) {
            case 0:
            case 1:
                pCom->com_attack_param_init(0, 4);
                pCom->mpMotion_spline->set(2797, 64);
                break;
            case 3:
                pCom->com_attack_param_init(0, 6);
                pCom->mpMotion_spline->set(2796, 64);
                break;
            default:
                pCom->com_attack_param_init(0, 0);
                pCom->mpMotion_spline->set(2795, 64);
                pCom->mCom_attack_combo_count = -1;
                pCom->mCom_attack_rno0++;
                break;
            }
            pCom->mCom_attack_rno0++;
        } else {
            pCom->com_attack_param_init(0, 0);
            pCom->mpMotion_spline->set(2795, 64);
            pCom->mCom_attack_combo_count = -1;
            pCom->mCom_attack_rno0 += 2;
        }
        break;
    case 1:
        switch (pCom->mCom_attack_combo_count) {
        case 0:
            if (Com_attack_combo_ck(pCom, -1, 0x40000, 11, 16, 1)) {
                pCom->mCom_attack_combo_count++;
                pCom->mCom_attack_rno0--;
            }
            break;
        case 1:
            if (Com_attack_combo_ck(pCom, -1, 0x40000, 11, 16, 3)) {
                pCom->mCom_attack_combo_count = 5;
                pCom->mCom_attack_rno0--;
            }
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
