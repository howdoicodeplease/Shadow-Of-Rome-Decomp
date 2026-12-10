// Recovered from com_attack.cpp: Com_attack_halbert_low at 0x1e3e80, 944 bytes.
// tooling clean C

#ifndef RECOVERED_COM_ATTACK_HALBERT_LOW_CPP
#define RECOVERED_COM_ATTACK_HALBERT_LOW_CPP

// Com_attack_halbert_low at 0x1e3e80 (com_attack.cpp): the AI low halbert
// combo. Two sweeps; the second chains into a finishing pair of motions only
// when its hit connected.

class classHIT;

struct HIT_WORK {
    unsigned char _pad_0[0x78];
    unsigned long m78;                     // +0x78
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
    unsigned long m28;                     // +0x28
    unsigned char _pad_30[0x21c - 0x30];
    classMOTION_SPLINE *mpMotion_spline;   // +0x21c
    unsigned char _pad_220[0x620 - 0x220];
    signed char m620;                      // +0x620
    signed char m621;                      // +0x621
    unsigned char _pad_622[2];
    signed char mCom_attack_rno0;          // +0x624
    unsigned char _pad_625[0x638 - 0x625];
    classHIT *m638;                        // +0x638
    unsigned char _pad_63c[1];
    unsigned char mCom_attack_work_no;     // +0x63d
    unsigned char _pad_63e[0x64c - 0x63e];
    signed char mCom_attack_combo_count;   // +0x64c
    signed char mCom_attack_combo_count_old; // +0x64d
    unsigned char _pad_64e[1];
    signed char m64f;                      // +0x64f

    void com_attack_param_init(int type, int no);
    void com_attack_param_set();
};

int Com_attack_combo_ck(classCHARACTER *pCom, int no, unsigned int flag, int start, int end, int mode);
extern "C" HIT_WORK *get_hit_work_adr(classHIT *, int);

int Com_attack_halbert_low(classCHARACTER *pCom)
{
    HIT_WORK *pHit_wk;

    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->mCondition |= 0x80000000UL;
        switch (pCom->mCom_attack_combo_count) {
        default:
            pCom->mCom_attack_combo_count = 0;
        case 0:
            pCom->com_attack_param_init(1, 2);
            pCom->mpMotion_spline->set(((pCom->m1 == 0 ? ((pCom->m28 & 0x40000000) ? 7 : 5) : 0) << 16) | 0x54d, 64);
            break;
        case 1:
            pCom->com_attack_param_init(1, 3);
            pCom->mpMotion_spline->set(1358, 64);
            pCom->m64f = 2;
            break;
        }
        pCom->m621 = 0;
        pCom->mCom_attack_rno0++;
        break;
    case 1:
        switch (pCom->mCom_attack_combo_count) {
        case 0:
            if (Com_attack_combo_ck(pCom, 0, 0x40000, 30, 35, 1)) {
                pCom->mCom_attack_combo_count++;
                pCom->mCom_attack_rno0--;
                break;
            }
            if (pCom->mpMotion_spline->frame_no_get(0) > 45) {
                pCom->mCom_attack_combo_count = -1;
                pCom->mCom_attack_rno0 = 10;
            }
            break;
        case 1:
            pHit_wk = get_hit_work_adr(pCom->m638, pCom->mCom_attack_work_no);
            if ((pHit_wk->m78 & 0x8000000000000000UL) && (pHit_wk->m78 & 0x00f0000000000000UL))
                pCom->m621 = 1;
            if (Com_attack_combo_ck(pCom, 0, 0x40000, 30, 35, 3)) {
                if (pCom->m621) {
                    pCom->com_attack_param_init(1, 8);
                    pCom->mpMotion_spline->set(1382, 64);
                    pCom->mCondition |= 0x10000000000UL;
                    pCom->mCom_attack_rno0++;
                }
                break;
            }
            if (pCom->mpMotion_spline->frame_no_get(0) > 35) {
                pCom->mCom_attack_combo_count = -1;
                pCom->mCom_attack_rno0 = 10;
            }
            break;
        }
        break;
    case 2:
        if (pCom->mpMotion_spline->end_check(0)) {
            pCom->mpMotion_spline->set(0x10000166, 64);
            pCom->m64f = 4;
            pCom->mCom_attack_rno0++;
        }
        break;
    case 3:
        if (Com_attack_combo_ck(pCom, 0, 0x40000, 0, 60, 5)) {
            pCom->mCom_attack_rno0--;
            break;
        }
        if (pCom->mpMotion_spline->end_check(0)) {
            pCom->mpMotion_spline->set(0x20000166, 64);
            pCom->mCom_attack_rno0 = 10;
        }
        break;
    case 10:
        if (pCom->mpMotion_spline->end_check(0)) {
            return 1;
        }
        break;
    }
    pCom->com_attack_param_set();
    return 0;
}

#endif
