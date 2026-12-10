// Recovered from com_attack.cpp: Com_attack_great_sword_normal at 0x1e2be0, 1012 bytes.
// group3 clean C

#ifndef RECOVERED_COM_ATTACK_GREAT_SWORD_NORMAL_CPP
#define RECOVERED_COM_ATTACK_GREAT_SWORD_NORMAL_CPP

// Com_attack_great_sword_normal at 0x1e2be0, 1012 bytes (com_attack.cpp).
// The great sword combo: three swings; the last one plays the hit sound
// and the maul effect.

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
    unsigned char _pad_220[0x51c - 0x220];
    classWEAPON *mWep;                     // +0x51c
    unsigned char _pad_520[0x620 - 0x520];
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

    void com_wep_ex_motion_set(int no, int mode);
    void com_attack_param_init(int type, int no);
    void com_attack_param_set();
};

int Com_attack_combo_ck(classCHARACTER *pCom, int no, unsigned int flag, int start, int end, int mode);
int Com_attack_tame_ck(classCHARACTER *pCom, int frame, int mode);
int Dir_value_get(int dir);
void se_call_setid_com(unsigned int id, unsigned int obj, unsigned char a, unsigned char b, float *pos, unsigned int c, signed char d, unsigned char e);
void Set_maul_efc(float *pos);

#define ABS(x) (((x) < 0) ? -(x) : (x))

int Com_attack_great_sword_normal(classCHARACTER *pCom)
{
    classWEAPON *wep = pCom->mWep;

    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->mCondition |= 0x80000000UL;
        pCom->com_wep_ex_motion_set(1, 0);
        switch (pCom->mCom_attack_combo_count) {
        default:
            pCom->mCom_attack_combo_count = 0;
        case 0:
            pCom->com_attack_param_init(1, 1);
            pCom->mpMotion_spline->set((((pCom->m1 == 0) ? 13 : 0) << 16) | 0xa33, 64);
            break;
        case 1:
            pCom->com_attack_param_init(1, 2);
            pCom->mpMotion_spline->set((((pCom->m1 == 0) ? 10 : 0) << 16) | 0x334, 64);
            pCom->m64f = 2;
            break;
        case 2:
            pCom->com_attack_param_init(1, 7);
            pCom->mpMotion_spline->set(2613, 64);
            pCom->m64f = 4;
            break;
        }
        pCom->mCom_attack_rno0++;
        break;
    case 1:
        switch (pCom->mCom_attack_combo_count) {
        case 0:
            Com_attack_tame_ck(pCom, 15, 0);
            if (Com_attack_combo_ck(pCom, 0, 0x20000, 25, 35, 1)) {
                pCom->mCom_attack_combo_count++;
                pCom->mCom_attack_rno0--;
            }
            break;
        case 1:
            Com_attack_tame_ck(pCom, 12, 0);
            if (pCom->mpMotion_spline->frame_no_get(0) >= 54 || wep == 0) {
                pCom->mCom_attack_combo_count = -1;
                pCom->mCom_attack_rno0++;
            } else if (pCom->m1 == 0) {
                if (!(pCom->m6b0 < 9.0f) && ABS(Dir_value_get(pCom->mDir_y - pCom->m6bc)) < 1024) {
                    if (Com_attack_combo_ck(pCom, 0, 0x20000, 35, 45, 3)) {
                        pCom->mCom_attack_combo_count++;
                        pCom->mCom_attack_rno0--;
                    }
                }
            } else {
                if (Com_attack_combo_ck(pCom, 0, 0x20000, 35, 45, 3)) {
                    pCom->mCom_attack_combo_count++;
                    pCom->mCom_attack_rno0--;
                }
            }
            break;
        case 2:
            Com_attack_tame_ck(pCom, 5, 0);
            if (wep == 0) {
                pCom->mCom_attack_combo_count = -1;
                pCom->mCom_attack_rno0++;
            } else if (pCom->mpMotion_spline->frame_no_get(0) > 39) {
                se_call_setid_com(pCom->m1 == 0 ? 0x10000600L : 0x2e000600L, (unsigned int)wep, wep->m1, wep->m2, wep->mPos, 0, 0, 0);
                Set_maul_efc(wep->mpModel->mPos);
                pCom->mCom_attack_combo_count = -1;
                pCom->mCom_attack_rno0++;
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
