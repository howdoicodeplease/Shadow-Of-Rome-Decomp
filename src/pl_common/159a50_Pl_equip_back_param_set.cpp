// Recovered from pl_common.cpp: Pl_equip_back_param_set at 0x159a50, 384 bytes.
// exact; failures fall to one return 0

#ifndef RECOVERED_PL_EQUIP_BACK_PARAM_SET_CPP
#define RECOVERED_PL_EQUIP_BACK_PARAM_SET_CPP

// Pl_equip_back_param_set (0x159a50): picks the routine that puts the
// held weapons back on the player's back.

class classWEAPON {
public:
    unsigned char _pad_0[0x4e8];
    unsigned long mAttr;                // +0x4e8
};

class classPLAYER {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;                // +0x14
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char _pad_18[0x51c - 0x18];
    classWEAPON *mpWep_rh;              // +0x51c
    classWEAPON *mpWep_lh;              // +0x520
};

#define RNO_SET(p, v) (*(unsigned int *)&(p)->mRno0 = (p)->mRno0 + (v))

int Pl_equip_back_param_set(classPLAYER *pPl)
{
    classWEAPON *pWep_rh = pPl->mpWep_rh;
    classWEAPON *pWep_lh = pPl->mpWep_lh;

    if (pWep_rh || pWep_lh) {
        if (pWep_rh && pWep_lh) {
            if (pWep_lh->mAttr & 0x80000000) {
                if (pWep_rh->mAttr & 0x80000000) {
                    RNO_SET(pPl, 0x2002700);
                } else {
                    RNO_SET(pPl, 0x1002700);
                }
                return 1;
            }
            if (pWep_rh->mAttr & 0x80000000) {
                RNO_SET(pPl, 0x2700);
                return 1;
            }
        } else if (pWep_rh) {
            if (pWep_rh->mAttr & 0x80000000) {
                if (pWep_rh->mAttr & 2) {
                    RNO_SET(pPl, 0x3002700);
                } else {
                    RNO_SET(pPl, 0x2700);
                }
                return 1;
            }
            if (!(pWep_rh->mAttr & 0x200000)) {
                RNO_SET(pPl, 0x80002a00);
                return 1;
            }
        } else if (pWep_lh->mAttr & 0x80000000) {
            RNO_SET(pPl, 0x1002700);
            return 1;
        }
    }
    return 0;
}

#endif
