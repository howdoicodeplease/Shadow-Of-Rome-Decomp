// Recovered from c_effect_common.cpp: quit at 0x1eb160, 224 bytes.
// small thread clean C

#ifndef RECOVERED_QUIT_CPP
#define RECOVERED_QUIT_CPP

// classEFC_SYS_COMMON::quit  0x1eb160  (224 bytes)  from c_effect_common.cpp
// Closes every active work carrying an Attr bit (only set No when No >= 0)
// and remembers Attr as quit attributes.

class classEFC_WORK {
public:
    unsigned char _pad_0[4];
    unsigned int mAttr; // +0x4
    unsigned char _pad_8[4];
    classEFC_WORK *mpNext; // +0xc
    unsigned char _pad_10[0x2b - 0x10];
    unsigned char mSet_no; // +0x2b
};

class classEFC_SYS_COMMON {
public:
    unsigned char _pad_0[4];
    unsigned int mQuit_attr; // +0x4
    unsigned char _pad_8[8];
    unsigned short mEfc_work_num; // +0x10
    unsigned char _pad_12[0x60 - 0x12];
    classEFC_WORK *mpTop; // +0x60
    classEFC_WORK *close(classEFC_WORK *pEw);
    void quit(unsigned int Attr, int No);
};

void classEFC_SYS_COMMON::quit(unsigned int Attr, int No)
{
    classEFC_WORK *pEw = mpTop;

    if (!mEfc_work_num)
        return;
    mQuit_attr |= Attr;
    if (No < 0) {
        while (pEw) {
            if (pEw->mAttr & Attr)
                pEw = close(pEw);
            else
                pEw = pEw->mpNext;
        }
    } else {
        unsigned char set_no = No;

        while (pEw) {
            if ((pEw->mAttr & Attr) && pEw->mSet_no == set_no)
                pEw = close(pEw);
            else
                pEw = pEw->mpNext;
        }
    }
}

#endif
