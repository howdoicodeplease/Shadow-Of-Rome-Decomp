// Recovered from com_attack.cpp: Com_attack_shield at 0x1e1c90, 880 bytes.
// group3 clean C

#ifndef RECOVERED_COM_ATTACK_SHIELD_CPP
#define RECOVERED_COM_ATTACK_SHIELD_CPP

// Com_attack_shield at 0x1e1c90, 880 bytes (com_attack.cpp).
// The shield bash, with an optional follow-up swing.

struct WEP_MODEL {
    unsigned char _pad_0[0xf0];
    float mPos[4];                         // +0xf0
};

class classWEAPON {
public:
    unsigned char _pad_0[1];
    unsigned char m1;                      // +0x1
    unsigned char m2;                      // +0x2
    unsigned char _pad_3[0x90 - 3];
    float mPos[4];                         // +0x90
    unsigned char _pad_a0[0xe0 - 0xa0];
    WEP_MODEL *mpModel;                    // +0xe0
    unsigned char _pad_e4[0x4e8 - 0xe4];
    unsigned long m4e8;                    // +0x4e8
};

class classMOTION_SPLINE {
public:
    unsigned int frame_no_get(unsigned int no);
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
    unsigned char _pad_28[0xb2 - 0x28];
    short mDir_y;                          // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion_spline;   // +0x21c
    unsigned char _pad_220[0x4e3 - 0x220];
    unsigned char m4e3;                    // +0x4e3
    unsigned char _pad_4e4[0x51c - 0x4e4];
    classWEAPON *mWep;                     // +0x51c
    classWEAPON *mWep2;                    // +0x520
    unsigned char _pad_524[0x620 - 0x524];
    signed char m620;                      // +0x620
    signed char m621;                      // +0x621
    unsigned char _pad_622[2];
    signed char mCom_attack_rno0;          // +0x624
    unsigned char _pad_625[0x64c - 0x625];
    signed char mCom_attack_combo_count;   // +0x64c
    signed char mCom_attack_combo_count_old; // +0x64d
    unsigned char _pad_64e[1];
    signed char m64f;                      // +0x64f
    signed char m650;                      // +0x650
    unsigned char _pad_651[0x6b0 - 0x651];
    float m6b0;                            // +0x6b0
    unsigned char _pad_6b4[0x6bc - 0x6b4];
    short m6bc;                            // +0x6bc
    unsigned char _pad_6be[0x6cc - 0x6be];
    unsigned int m6cc;                     // +0x6cc

    void com_wep_ex_motion_set(int no, int mode);
    void com_attack_param_init(int type, int no);
    void com_attack_param_set();
};

int Com_attack_combo_ck(classCHARACTER *pCom, int no, unsigned int flag, int start, int end, int mode);

int Com_attack_shield(classCHARACTER *pCom)
{
    classWEAPON *wep = pCom->mWep;
    classWEAPON *wep2 = pCom->mWep2;

    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->mCondition |= 0x80000000UL;
        pCom->com_wep_ex_motion_set(1, 0);
        if (pCom->mCom_attack_combo_count_old == 0) {
            if (wep != 0) {
                pCom->com_attack_param_init(2, 0);
                pCom->mpMotion_spline->set(2811, 64);
                if (pCom->m4e3 != 8 && (wep->m4e8 & 0x1000000) != 0) {
                    pCom->mCom_attack_rno0 = 1;
                } else {
                    pCom->mCom_attack_rno0 = 3;
                }
            } else {
                pCom->com_attack_param_init(2, 1);
                pCom->mpMotion_spline->set(2810, 64);
                pCom->mCom_attack_rno0 = 2;
            }
        } else {
            pCom->com_attack_param_init(2, 2);
            pCom->mpMotion_spline->set(0x1405ff, 64);
            pCom->mCom_attack_rno0 = 3;
        }
        break;
    case 1:
        if (pCom->mpMotion_spline->frame_no_get(0) >= 56 || wep == 0) {
            pCom->mCom_attack_rno0 = 3;
        } else if (Com_attack_combo_ck(pCom, 0, 0x20000, 25, 30, -1)) {
            if (pCom->m1 == 0) {
                pCom->m6cc = (pCom->m6cc & ~0x33) | 0x11;
            }
            pCom->com_attack_param_init(1, 4);
            pCom->mpMotion_spline->set(0xc0a34, 64);
            pCom->mCom_attack_rno0 = 3;
        }
        break;
    case 2:
        if (pCom->mpMotion_spline->frame_no_get(0) > 50) {
            pCom->mCom_attack_rno0 = 3;
        } else if (Com_attack_combo_ck(pCom, -1, 0x20000, 30, 35, -1)) {
            if (pCom->m1 == 0) {
                pCom->m6cc = (pCom->m6cc & ~0x33) | 0x11;
            }
            if (wep2 != 0 && (wep2->m4e8 & 0x20000000) != 0) {
                pCom->com_attack_param_init(2, 7);
                pCom->com_wep_ex_motion_set(1, 0);
                pCom->mpMotion_spline->set(0x120aff, 64);
            } else {
                pCom->com_attack_param_init(0, 2);
                pCom->com_wep_ex_motion_set(4, 0);
                pCom->mpMotion_spline->set(0x1e0a47, 64);
            }
            pCom->mCom_attack_rno0 = 3;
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
