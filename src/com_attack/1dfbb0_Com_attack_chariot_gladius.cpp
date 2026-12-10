// Recovered from com_attack.cpp: Com_attack_chariot_gladius at 0x1dfbb0, 652 bytes.
// group3 clean C

#ifndef RECOVERED_COM_ATTACK_CHARIOT_GLADIUS_CPP
#define RECOVERED_COM_ATTACK_CHARIOT_GLADIUS_CPP

// Com_attack_chariot_gladius at 0x1dfbb0, 652 bytes (com_attack.cpp).
// The gladius swing from a chariot: the side is picked from the target
// direction, then up to three swings.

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
    unsigned char _pad_28[0x90 - 0x28];
    float mPos[4];                         // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                          // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion_spline;   // +0x21c
    unsigned char _pad_220[0x4e3 - 0x220];
    unsigned char m4e3;                    // +0x4e3
    unsigned char _pad_4e4[0x514 - 0x4e4];
    classCHARACTER *mpTarget;              // +0x514
    unsigned char _pad_518[0x51c - 0x518];
    classWEAPON *mWep;                     // +0x51c
    classWEAPON *mWep2;                    // +0x520
    unsigned char _pad_524[0x620 - 0x524];
    signed char m620;                      // +0x620
    signed char m621;                      // +0x621
    short m622;                            // +0x622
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
int Dir_diff_get(int dir0, int dir1);
short Dir_get(float x0, float z0, float x1, float z1);

int Com_attack_chariot_gladius(classCHARACTER *pCom)
{
    int mot;
    int dir;

    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->mCondition |= 0x80000000UL;
        switch (pCom->mCom_attack_combo_count) {
        default:
            pCom->mCom_attack_combo_count = 0;
        case 0:
            if (pCom->mpTarget != 0) {
                dir = Dir_get(pCom->mPos[0], pCom->mPos[2], pCom->mpTarget->mPos[0], pCom->mpTarget->mPos[2]);
            } else {
                dir = pCom->mDir_y;
            }
            if (Dir_diff_get(pCom->mDir_y, dir) < 0) {
                pCom->m622 = 0;
            } else {
                pCom->m622 = 1;
            }
            if (pCom->m622 == 0) {
                mot = 66;
            } else {
                mot = 68;
            }
            break;
        case 1:
            if (pCom->m622 == 0) {
                mot = 67;
            } else {
                mot = 69;
            }
            break;
        case 2:
            if (pCom->m622 == 0) {
                mot = 64;
            } else {
                mot = 65;
            }
            break;
        }
        pCom->com_attack_param_init(1, 0);
        pCom->mpMotion_spline->set(mot | 0xa00, 64);
        pCom->mCom_attack_rno0++;
        break;
    case 1:
        if (pCom->mpTarget == 0) {
            pCom->mCom_attack_combo_count = -1;
            pCom->mCom_attack_rno0++;
            break;
        }
        switch (pCom->mCom_attack_combo_count) {
        case 0:
            if (Com_attack_combo_ck(pCom, 0, 0x200000, 20, 35, 1)) {
                pCom->mCom_attack_combo_count++;
                pCom->mCom_attack_rno0--;
            }
            break;
        case 1:
            if (Com_attack_combo_ck(pCom, 0, 0x200000, 20, 35, 1)) {
                pCom->mCom_attack_combo_count++;
                pCom->mCom_attack_rno0--;
            }
            break;
        case 2:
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
    pCom->mCondition |= 0x40;
    return 0;
}

#endif
