// Recovered from com_attack.cpp: Com_attack_scimitar_normal at 0x1e4740, 804 bytes.
// group3 clean C

#ifndef RECOVERED_COM_ATTACK_SCIMITAR_NORMAL_CPP
#define RECOVERED_COM_ATTACK_SCIMITAR_NORMAL_CPP

// Com_attack_scimitar_normal at 0x1e4740, 804 bytes (com_attack.cpp).
// The scimitar combo: four swings, charged by Com_attack_tame_ck.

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
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion_spline;   // +0x21c
    unsigned char _pad_220[0x51c - 0x220];
    unsigned int mWep;                     // +0x51c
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

    void com_wep_ex_motion_set(int no, int mode);
    void com_attack_param_init(int type, int no);
    void com_attack_param_set();
};

int Com_attack_combo_ck(classCHARACTER *pCom, int no, unsigned int flag, int start, int end, int mode);
int Com_attack_tame_ck(classCHARACTER *pCom, int frame, int mode);

int Com_attack_scimitar_normal(classCHARACTER *pCom)
{
    unsigned int wep = pCom->mWep;

    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->mCondition |= 0x80000000UL;
        pCom->com_wep_ex_motion_set(1, 0);
        switch (pCom->mCom_attack_combo_count) {
        default:
            pCom->mCom_attack_combo_count = 0;
        case 0:
            pCom->com_attack_param_init(1, 0);
            pCom->mpMotion_spline->set(1378, 64);
            break;
        case 1:
            pCom->com_attack_param_init(1, 1);
            pCom->mpMotion_spline->set(1379, 64);
            pCom->m64f = 2;
            break;
        case 2:
            pCom->com_attack_param_init(1, 2);
            pCom->mpMotion_spline->set(1380, 64);
            Com_attack_tame_ck(pCom, 0, 0);
            pCom->m64f = 4;
            break;
        case 3:
            pCom->com_attack_param_init(1, 3);
            pCom->mpMotion_spline->set(1369, 64);
            pCom->m64f = 6;
            break;
        }
        pCom->mCom_attack_rno0++;
        break;
    case 1:
        switch (pCom->mCom_attack_combo_count) {
        case 0:
            Com_attack_tame_ck(pCom, 2, 0);
            if (Com_attack_combo_ck(pCom, 0, 0x20000, 12, 22, 1)) {
                pCom->mCom_attack_combo_count++;
                pCom->mCom_attack_rno0--;
            }
            break;
        case 1:
            Com_attack_tame_ck(pCom, 5, 0);
            if (Com_attack_combo_ck(pCom, 0, 0x20000, 14, 27, 3)) {
                pCom->mCom_attack_combo_count++;
                pCom->mCom_attack_rno0--;
            }
            break;
        case 2:
            Com_attack_tame_ck(pCom, 1, 0);
            if (Com_attack_combo_ck(pCom, 0, 0x20000, 16, 29, 5)) {
                pCom->mCom_attack_combo_count++;
                pCom->mCom_attack_rno0--;
            }
            break;
        case 3:
            Com_attack_tame_ck(pCom, 10, 0);
            if (pCom->mpMotion_spline->frame_no_get(0) >= 17 || wep == 0) {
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
