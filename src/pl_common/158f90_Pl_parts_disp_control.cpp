// Recovered from pl_common.cpp: Pl_parts_disp_control at 0x158f90, 312 bytes.
// Pl_parts_disp_control

#ifndef RECOVERED_PL_PARTS_DISP_CONTROL_CPP
#define RECOVERED_PL_PARTS_DISP_CONTROL_CPP

// Pl_parts_disp_control at 0x158f90 (312 bytes, pl_common.cpp).

class classMODEL;

class classWEAPON {
public:
    unsigned char _pad_0[0x4e8];
    unsigned long mAttr;       // +0x4e8
};

class classPLAYER {
public:
    unsigned char _pad_0[2];
    unsigned char mId;         // +0x2
    unsigned char _pad_3[29];
    unsigned long mCondition;  // +0x20
    unsigned char _pad_28[40];
    unsigned int mModel_attr;  // +0x50 (classMODEL)
    unsigned char _pad_54[0x51c - 0x54];
    classWEAPON * mpWeapon_rh; // +0x51c
    classWEAPON * mpWeapon_lh; // +0x520
    unsigned char _pad_524[0x544 - 0x524];
    classWEAPON * mpWeapon_hd; // +0x544
};

extern "C" void parts_disp_right_hand(classMODEL *, int);
extern "C" void parts_disp_left_hand(classMODEL *, int);
extern "C" void parts_disp_change(classMODEL *, int, int);

void Pl_parts_disp_control(classPLAYER * pPl)
{
    classWEAPON * pWep_rh;
    classWEAPON * pWep_lh;
    classWEAPON * pWep_hd;
    int status_r;
    int status_l;

    pWep_rh = pPl->mpWeapon_rh;
    pWep_lh = pPl->mpWeapon_lh;
    pWep_hd = pPl->mpWeapon_hd;
    status_r = 0;
    status_l = 0;
    if (pWep_rh && (pWep_rh->mAttr & 1)) {
        status_r = 1;
        if (pWep_rh->mAttr & 2)
            status_l = status_r;
    }
    if (pWep_lh && (pWep_lh->mAttr & 2))
        status_l = 1;
    parts_disp_right_hand((classMODEL *)&pPl->mModel_attr, status_r);
    parts_disp_left_hand((classMODEL *)&pPl->mModel_attr, status_l);
    if (pWep_hd)
        parts_disp_change((classMODEL *)&pPl->mModel_attr, 1, 9);
    else
        parts_disp_change((classMODEL *)&pPl->mModel_attr, 0, 9);
    if (pPl->mCondition & 0x10000008001000UL) {
        pPl->mModel_attr |= 0x200;
    } else if (pPl->mId == 23 && (pPl->mCondition & 0x100)) {
        pPl->mCondition |= 0x1000000000000UL;
        pPl->mModel_attr |= 0x80;
    }
}

#endif
