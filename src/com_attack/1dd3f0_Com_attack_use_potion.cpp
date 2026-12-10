// Recovered from com_attack.cpp: Com_attack_use_potion at 0x1dd3f0, 532 bytes.
// inline_miner clean C

#ifndef RECOVERED_COM_ATTACK_USE_POTION_CPP
#define RECOVERED_COM_ATTACK_USE_POTION_CPP

// Com_attack_use_potion at 0x1dd3f0 (com_attack.cpp): an AI character
// drinks a potion. Starts the drink motion, loops the swallow motion three
// times, then plays the end motion; at frame 91 it throws the left-hand
// item (the bottle) away and returns 1 when the motion ends.

class classOBJ_MODEL;

class classWEAPON {
public:
    void throw_param_set(int no, classOBJ_MODEL *pModel);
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
    unsigned char _pad_0[0x20];
    unsigned long mCondition;              // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion_spline;   // +0x21c
    unsigned char _pad_220[0x51c - 0x220];
    classWEAPON *mWep;                     // +0x51c
    classWEAPON *mWep2;                    // +0x520
    unsigned char _pad_524[0x622 - 0x524];
    short m622;                            // +0x622
    signed char mCom_attack_rno0;          // +0x624

    void com_wep_ex_motion_set(int no, int mode);
};

int Com_attack_use_potion(classCHARACTER *pCom)
{
    classWEAPON *pWep_lh = pCom->mWep2;

    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->com_wep_ex_motion_set(0, 0);
        pCom->mpMotion_spline->set(2778, 64);
        pCom->m622 = 3;
        pCom->mCom_attack_rno0++;
    case 1:
        if (pCom->mpMotion_spline->end_check(0)) {
            pCom->mpMotion_spline->set(0x100000da, 64);
            pCom->mCom_attack_rno0++;
        }
        break;
    case 2:
        if (pCom->mpMotion_spline->end_check(0)) {
            if (--pCom->m622) {
                pCom->mpMotion_spline->set(0x100000da, 64);
            } else {
                pCom->mpMotion_spline->set(0x200000da, 64);
                pCom->mCom_attack_rno0++;
            }
        }
        break;
    case 3:
        if (pCom->mpMotion_spline->frame_no_get(0) > 90) {
            if (pWep_lh) {
                pWep_lh->throw_param_set(4, (classOBJ_MODEL *)pWep_lh);
            }
            pCom->mCom_attack_rno0++;
        }
        break;
    case 4:
        if (pCom->mpMotion_spline->end_check(0)) {
            return 1;
        }
        break;
    }
    pCom->mCondition &= ~0x40000000UL;
    pCom->mCondition |= 0x40001;
    return 0;
}

#endif
