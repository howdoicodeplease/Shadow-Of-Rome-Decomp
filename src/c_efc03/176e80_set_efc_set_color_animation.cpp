// Recovered from c_efc03.cpp: set_efc_set_color_animation at 0x176e80, 832 bytes.
// big10 clean C

// set_efc_set_color_animation at 0x176e80, 832 bytes.

#ifndef RECOVERED_SET_EFC_SET_COLOR_ANIMATION_CPP
#define RECOVERED_SET_EFC_SET_COLOR_ANIMATION_CPP

// Starts a colour animation for an effect. Param packs the table number
// (bits 0-3, tables 8-15 come from the effect's own data when it has one),
// the speed (bits 4-7), the step (bits 8-11), the play mode (bits 12-13) and
// the start position mode (bits 14-15). Returns the first colour.

struct EFC_COL_HEAD {
    unsigned char m0;
    unsigned char mLoop;
    unsigned char _pad_2[2];
    unsigned int mCol[256];
    unsigned char _pad_404[4];
};

struct EFC_COL_DATA {
    EFC_COL_HEAD *mpHead;
};

class classEFFECT {
public:
    unsigned char _pad_0[0x3c];
    EFC_COL_DATA *mpCol;            // +0x3c
};

class classEFC_COL_ANM {
public:
    unsigned char mAttr;
    unsigned char mSpd;
    unsigned char mStep;
    unsigned char mNo;
    unsigned int *mpCol;
};

extern EFC_COL_HEAD *DAT_004e74b4;
extern EFC_COL_HEAD *DAT_004e74bc;

static inline EFC_COL_HEAD *col_head_get(EFC_COL_HEAD *pEx, int no)
{
    if (no < 8) {
        return &DAT_004e74b4[no];
    }
    return &pEx[no - 8];
}

static inline EFC_COL_HEAD *col_head_get_sys(int no)
{
    if (no < 8) {
        return &DAT_004e74b4[no];
    }
    no -= 8;
    return &DAT_004e74bc[no];
}

static inline int col_anm_start(classEFC_COL_ANM *pAnm, unsigned short Param, unsigned int Rand)
{
    unsigned int mask;

    mask = 255 >> ((pAnm->mAttr & 0x30) >> 4);
    pAnm->mNo = 0;
    switch ((unsigned char)((Param & 0xc000) >> 14)) {
    case 1:
        pAnm->mNo = Rand & (mask >> 1);
        break;
    case 2:
        pAnm->mNo = (mask >> 1) + 1 + (Rand & (mask >> 1));
        break;
    case 3:
        pAnm->mNo = Rand & mask;
        break;
    }
    return pAnm->mpCol[pAnm->mNo] & 0xffffff;
}

int set_efc_set_color_animation(classEFFECT *pEfc, classEFC_COL_ANM *pAnm, unsigned short Param, unsigned char Col, unsigned int Rand)
{
    EFC_COL_HEAD *pHead;
    unsigned char spd;
    unsigned char step;

    pHead = 0;
    if (Param & 0x3000) {
        if (pEfc->mpCol && pEfc->mpCol->mpHead) {
            pHead = col_head_get(pEfc->mpCol->mpHead, Param & 0xf);
        }
        if (!pHead) {
            pHead = col_head_get_sys(Param & 0xf);
        }
        if (Param & 0x1000) {
            spd = (Param & 0xf0) >> 4;
            step = (Param & 0xf00) >> 8;
            pAnm->mAttr = pHead->mLoop ? 192 : 64;
            pAnm->mSpd = spd > 4 ? 1 : 1 << (4 - spd);
            if (step == 0) {
                pAnm->mAttr |= 1;
            } else {
                pAnm->mAttr |= step & 0xf;
            }
            pAnm->mStep = pAnm->mAttr & 0xf;
            pAnm->mpCol = pHead->mCol;
            return col_anm_start(pAnm, Param, Rand);
        }
        if (pHead) {
            spd = (Param & 0xf0) >> 4;
            step = (Param & 0xf00) >> 8;
            pAnm->mAttr = pHead->mLoop ? 128 : 0;
            pAnm->mSpd = spd > 4 ? 1 : 1 << (4 - spd);
            if (step == 0) {
                pAnm->mAttr |= 1;
            } else {
                pAnm->mAttr |= step & 0xf;
            }
            pAnm->mStep = pAnm->mAttr & 0xf;
            pAnm->mpCol = pHead->mCol;
            pAnm->mNo = 0;
        } else {
            pAnm->mAttr = 0;
            pAnm->mpCol = 0;
            pAnm->mNo = 0;
        }
        return col_anm_start(pAnm, Param, Rand);
    }
    pAnm->mAttr = 0;
    pAnm->mpCol = 0;
    pAnm->mNo = 0;
    return 0;
}

#endif
