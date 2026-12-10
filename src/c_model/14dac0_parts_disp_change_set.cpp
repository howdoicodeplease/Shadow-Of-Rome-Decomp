// Recovered from c_model.cpp: parts_disp_change_set at 0x14dac0, 944 bytes.
// tooling clean C

#ifndef RECOVERED_PARTS_DISP_CHANGE_SET_CPP
#define RECOVERED_PARTS_DISP_CHANGE_SET_CPP

// classMODEL::parts_disp_change_set (0x14dac0): hides or shows every part
// by comparing its display flags with the model's part display attributes.

struct MOD_PARTS_TBL {
    char pad0[0x3c];
    unsigned int mDisp_kind_flag;
    unsigned int mFlag;
    char pad44[0x50 - 0x44];
};

struct MOD_HEAD {
    char pad0[0x10];
    MOD_PARTS_TBL parts[1];
};

struct MD_PARTS_WORK {
    unsigned int m0;
    unsigned int Attribute;
    char pad8[384 - 8];
};

class classMODEL {
public:
    char pad0[0x68];
    unsigned short mParts_num;
    char pad6a[0x78 - 0x6a];
    MOD_HEAD *mpHead;
    MD_PARTS_WORK *mpParts;
    char pad80[0x128 - 0x80];
    unsigned int mParts_disp_attr;
    char pad12c[0x132 - 0x12c];
    unsigned char mDisp_kind;

    void parts_disp_change_set();
};

void classMODEL::parts_disp_change_set()
{
    MOD_PARTS_TBL *pPt;
    MD_PARTS_WORK *pPw;
    int i;
    int flg;
    unsigned int flag;
    unsigned int attr;

    pPt = mpHead->parts;
    pPw = mpParts;
    for (i = 0; i < mParts_num; i++, pPt++, pPw++) {
        flag = pPt->mFlag;
        flg = 0;
        if (flag & 0x54) {
            attr = mParts_disp_attr & 0xf;
            if (attr == 0) {
                if (!(flag & 0x10)) {
                    flg = 1;
                    goto check;
                }
            } else if (attr == 1) {
                if (!(flag & 0x4)) {
                    flg = 1;
                    goto check;
                }
            } else if (attr == 2) {
                if (!(flag & 0x40)) {
                    flg = 1;
                    goto check;
                }
            }
        }
        if (flag & 0xa8) {
            attr = mParts_disp_attr & 0xf0;
            if (attr == 0) {
                if (!(flag & 0x20)) {
                    flg = 1;
                    goto check;
                }
            } else if (attr == 0x10) {
                if (!(flag & 0x8)) {
                    flg = 1;
                    goto check;
                }
            } else if (attr == 0x20) {
                if (!(flag & 0x80)) {
                    flg = 1;
                    goto check;
                }
            }
        }
        if ((flag & 0x300) == 0x100 && (mParts_disp_attr & 0x100))
            flg = 1;
        else if ((flag & 0x300) == 0x200 && !(mParts_disp_attr & 0x100))
            flg = 1;
        else if ((flag & 0x400) && (mParts_disp_attr & 0x200))
            flg = 1;
        else if ((flag & 0x800) && (mParts_disp_attr & 0x400))
            flg = 1;
        else if ((flag & 0x10000) && (mParts_disp_attr & 0x10000))
            flg = 1;
        else if ((flag & 0x20000) && (mParts_disp_attr & 0x20000))
            flg = 1;
        else if ((flag & 0x40000) && (mParts_disp_attr & 0x40000))
            flg = 1;
        else if ((flag & 0x80000) && (mParts_disp_attr & 0x80000))
            flg = 1;
        else if ((flag & 0x100000) && (mParts_disp_attr & 0x100000))
            flg = 1;
        else if (flag & 0x200000) {
            if (!(mParts_disp_attr & 0x200000))
                flg = 1;
        } else if (mParts_disp_attr & 0x200000)
            flg = 1;
check:
        if (!flg && (pPt->mDisp_kind_flag & (1 << mDisp_kind))) {
            if (flag & 0x1)
                pPw->Attribute |= 0x1000000;
            if (pPt->mFlag & 0x2)
                pPw->Attribute |= 0x2000000;
        } else {
            pPw->Attribute &= 0xfcffffff;
        }
    }
}

#endif
