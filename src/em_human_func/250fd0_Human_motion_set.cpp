// Recovered from em_human_func.cpp: Human_motion_set at 0x250fd0, 256 bytes.

#ifndef RECOVERED_HUMAN_MOTION_SET_CPP
#define RECOVERED_HUMAN_MOTION_SET_CPP

// Human_motion_set  0x250fd0  (256 bytes)  from em_human_func.cpp
// Starts a human enemy motion through its motion callback; keeps the
// no-reset attribute (0x10) only when the attributes are unchanged and the
// current frame step is at least 256.

class classMOTION_SPLINE {
public:
    unsigned int attr_get(unsigned int no);
    int frame_add_get(unsigned int no);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x21c];
    classMOTION_SPLINE *mpMot;      // +0x21c
    unsigned char _pad_220[0x750 - 0x220];
    short m750;                     // +0x750
    void com_wep_motion_set();
    int com_wep_ex_motion_calc(int);
    void com_wep_ex_motion_set(int, int);
};

class classEMNPC_CORE : public classCHARACTER {
public:
    void motion_adj_neck_dir(int);
};

class classEMNPC_EX;
typedef void (*MOT_SET_FUNC)(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);

class classEMNPC_EX : public classEMNPC_CORE {
public:
    unsigned char _pad_754[0xa18 - 0x754];
    MOT_SET_FUNC mpMot_set;         // +0xa18
    unsigned char _pad_a1c[4];
    unsigned int mMot_no;           // +0xa20
};

static inline unsigned int mask_attr(unsigned int a)
{
    return a & ~0x10;
}

void Human_motion_set(classEMNPC_EX *pEm, unsigned int mot, unsigned int hframe, unsigned int attr)
{
    unsigned int now_attr;
    unsigned int mot_set;
    unsigned int no_reset_attr;

    now_attr = pEm->mpMot->attr_get(0);
    unsigned int masked_attr = mask_attr(attr);
    no_reset_attr = attr & 0x10;
    unsigned int masked_now = mask_attr(now_attr);
    if (masked_now != masked_attr)
        no_reset_attr = 0;
    mot_set = *(volatile unsigned int *)&pEm->mpMot_set;
    if (mot_set) {
        pEm->motion_adj_neck_dir(-1);
        pEm->m750 = 0;
        pEm->com_wep_motion_set();
        pEm->com_wep_ex_motion_set(pEm->com_wep_ex_motion_calc(0), 0);
        if (no_reset_attr) {
            if (pEm->mpMot->frame_add_get(0) < 256)
                no_reset_attr = 0;
        }
        pEm->mpMot_set(pEm, mot, hframe, (attr & ~0x10) | no_reset_attr);
        pEm->mMot_no = mot;
    } else {
        pEm->m750 = 0;
    }
}

#endif
