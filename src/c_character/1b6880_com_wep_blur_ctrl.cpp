// Recovered from c_character.cpp: com_wep_blur_ctrl at 0x1b6880, 312 bytes.
// small thread: com_wep_blur_ctrl

#ifndef RECOVERED_COM_WEP_BLUR_CTRL_CPP
#define RECOVERED_COM_WEP_BLUR_CTRL_CPP

// classCHARACTER::com_wep_blur_ctrl  0x1b6880  (312 bytes)  from c_character.cpp
// Clear the blur state of all four weapons, then switch blur on for the
// right/left weapon of the current attack set while the motion sequence
// flags (bit 29 right, bit 28 left) ask for it.

class classWEAPON {
public:
    unsigned char _pad_0[0x4f9];
    unsigned char mWep_blur_status; // +0x4f9
    unsigned char mWep_blur_flag;   // +0x4fa
    unsigned char mWep_blur_start;  // +0x4fb
};

class classMOTION_SPLINE {
public:
    unsigned int seq_get(unsigned int no);
    int frame_add_get(unsigned int no);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x21c];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x51c - 0x220];
    classWEAPON *mpWeapon[2];            // +0x51c
    unsigned char _pad_524[0x53c - 0x524];
    classWEAPON *mpWeapon_sub[2];        // +0x53c
    unsigned char _pad_544[0x63c - 0x544];
    signed char mCom_attack_mode;        // +0x63c
    void com_wep_blur_ctrl(void);
};

void classCHARACTER::com_wep_blur_ctrl(void)
{
    classWEAPON *pWep_rh;
    classWEAPON *pWep_lh;

    pWep_rh = mpWeapon_sub[0];
    if (pWep_rh) {
        pWep_rh->mWep_blur_status = 0;
        pWep_rh->mWep_blur_start = 0;
    }
    pWep_lh = mpWeapon_sub[1];
    if (pWep_lh) {
        pWep_lh->mWep_blur_status = 0;
        pWep_lh->mWep_blur_start = 0;
    }
    pWep_rh = mpWeapon[0];
    if (pWep_rh) {
        pWep_rh->mWep_blur_status = 0;
        pWep_rh->mWep_blur_start = 0;
    }
    pWep_lh = mpWeapon[1];
    if (pWep_lh) {
        pWep_lh->mWep_blur_status = 0;
        pWep_lh->mWep_blur_start = 0;
    }
    if (mCom_attack_mode <= 0) {
        pWep_rh = mpWeapon_sub[0];
        pWep_lh = mpWeapon_sub[1];
    } else {
        pWep_rh = mpWeapon[0];
        pWep_lh = mpWeapon[1];
    }
    if (pWep_rh && (mpMotion_spline->seq_get(0) & 0x20000000)) {
        pWep_rh->mWep_blur_status = 1;
        if (mpMotion_spline->frame_add_get(0) < 256)
            pWep_rh->mWep_blur_start = 1;
    }
    if (pWep_lh && (mpMotion_spline->seq_get(0) & 0x10000000)) {
        pWep_lh->mWep_blur_status = 1;
        if (mpMotion_spline->frame_add_get(0) < 256)
            pWep_lh->mWep_blur_start = 1;
    }
}

#endif
