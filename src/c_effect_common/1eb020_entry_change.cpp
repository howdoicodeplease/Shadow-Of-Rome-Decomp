// Recovered from c_effect_common.cpp: entry_change at 0x1eb020, 312 bytes.
// big10 clean C

// Recovered from c_effect_common.cpp: classEFC_SYS_COMMON::entry_change at
// 0x1eb020. Shows (Flag set) or hides every live effect whose attribute
// matches Attr; with No >= 0 only those of that set number.

#ifndef RECOVERED_ENTRY_CHANGE_CPP
#define RECOVERED_ENTRY_CHANGE_CPP

class classEFC_WORK {
public:
    unsigned char _pad_0[4];
    unsigned int mAttr;             // +0x04
    unsigned char _pad_8[4];
    classEFC_WORK *pNext;           // +0x0c
    unsigned char _pad_10[0x2b - 0x10];
    unsigned char mSet_no;          // +0x2b
    unsigned char _pad_2c[0x4f - 0x2c];
    unsigned char mDisp;            // +0x4f
};

class classEFC_SYS_COMMON {
public:
    unsigned char _pad_0[0x10];
    unsigned short mNum;            // +0x10
    unsigned char _pad_12[0x60 - 0x12];
    classEFC_WORK *mpTop;           // +0x60

    void entry_change(unsigned int Attr, int No, unsigned char Flag);
};

void classEFC_SYS_COMMON::entry_change(unsigned int Attr, int No, unsigned char Flag)
{
    classEFC_WORK *pEw;
    unsigned char set_no;

    pEw = mpTop;
    if (mNum == 0) {
        return;
    }
    if (No < 0) {
        if (Flag) {
            for (; pEw; pEw = pEw->pNext) {
                if (pEw->mAttr & Attr) {
                    pEw->mDisp &= ~2;
                }
            }
        } else {
            for (; pEw; pEw = pEw->pNext) {
                if (pEw->mAttr & Attr) {
                    pEw->mDisp |= 2;
                }
            }
        }
    } else {
        set_no = No;
        if (Flag) {
            for (; pEw; pEw = pEw->pNext) {
                if ((pEw->mAttr & Attr) && pEw->mSet_no == set_no) {
                    pEw->mDisp &= ~2;
                }
            }
        } else {
            for (; pEw; pEw = pEw->pNext) {
                if ((pEw->mAttr & Attr) && pEw->mSet_no == set_no) {
                    pEw->mDisp |= 2;
                }
            }
        }
    }
}

#endif
