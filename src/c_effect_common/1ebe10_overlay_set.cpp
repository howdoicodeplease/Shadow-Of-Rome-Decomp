// Recovered from c_effect_common.cpp: overlay_set at 0x1ebe10, 304 bytes.
// small thread: overlay_set

#ifndef RECOVERED_OVERLAY_SET_CPP
#define RECOVERED_OVERLAY_SET_CPP

// classEFC_SYS_COMMON::overlay_set  0x1ebe10  (304 bytes)
// Spawn every effect of the overlay (or extra) set-data buffer, then
// pre-roll the effect system by mPre_loop_frame frames with Attr set.

class classEFFECT {
public:
    unsigned char _pad_0[0x2b];
    unsigned char mSet_no; // +0x2b
};

struct EFC_SET_DATA {
    unsigned char _pad_0[0x70];
};

struct EFC_SET_DATA_HEAD {
    unsigned int num; // +0x0
    unsigned char _pad_4[0xc];
};

class classEFC_SYS_COMMON {
public:
    unsigned char _pad_0[2];
    unsigned char mOverlay_set_flag; // +0x2
    unsigned char mExtra_set_flag; // +0x3
    unsigned char _pad_4[8];
    unsigned int mPass_attr; // +0xc
    unsigned char _pad_10[2];
    unsigned short mPre_loop_frame; // +0x12
    unsigned char _pad_14[0x34 - 0x14];
    unsigned char *mpOverlay_set_data_buff; // +0x34
    unsigned char *mpExtra_set_data_buff; // +0x38
    void overlay_set(unsigned int Attr, unsigned char Buff_type);
    void move(unsigned int);
};

classEFFECT *Set_single_package_effect(EFC_SET_DATA *, unsigned int);

void classEFC_SYS_COMMON::overlay_set(unsigned int Attr, unsigned char Buff_type)
{
    EFC_SET_DATA_HEAD *pHead;
    EFC_SET_DATA *pData;
    classEFFECT *pEfc;
    unsigned int ctr;
    unsigned char set_flag;
    unsigned char *pData_buff;

    if (Buff_type == 0) {
        set_flag = mOverlay_set_flag;
        pData_buff = mpOverlay_set_data_buff;
    } else {
        set_flag = mExtra_set_flag;
        pData_buff = mpExtra_set_data_buff;
    }
    pHead = (EFC_SET_DATA_HEAD *)pData_buff;
    if (pHead) {
        pData = (EFC_SET_DATA *)(pHead + 1);
        for (ctr = 0; ctr < pHead->num; ctr++, pData++) {
            pEfc = Set_single_package_effect(pData, Attr);
            if (pEfc) {
                pEfc->mSet_no = ctr;
                set_flag = 1;
            }
        }
    }
    if (set_flag) {
        if (Buff_type == 0)
            mOverlay_set_flag = 1;
        else
            mExtra_set_flag = 1;
        mPass_attr |= Attr;
        for (unsigned int i = mPre_loop_frame; i != 0; i--)
            move(1);
        mPass_attr &= ~Attr;
    }
}

#endif
