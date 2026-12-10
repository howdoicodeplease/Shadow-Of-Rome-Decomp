// Recovered from c_message.cpp: tutorial_only_check at 0x2133f0, 512 bytes.
// tutorial_only_check

#ifndef RECOVERED_TUTORIAL_ONLY_CHECK_CPP
#define RECOVERED_TUTORIAL_ONLY_CHECK_CPP

// classMESSAGE::tutorial_only_check at 0x2133f0 (c_message.cpp).

struct tagMOJIDATAINFO {
    signed char mCode;              // +0x0
    signed char mSub;               // +0x1
    unsigned short mParam;          // +0x2
    unsigned char mAttr;            // +0x4
    unsigned char mFlag;            // +0x5
};

struct classMESSDATA {
    tagMOJIDATAINFO * mpMes_data;   // +0x00
    tagMOJIDATAINFO ** mppMess_list; // +0x04
    unsigned int mMess_num;         // +0x08
    unsigned int mData_size;        // +0x0c
    char _pad_10[0x34 - 0x10];
};

class classMESSAGE {
public:
    unsigned char _pad_0[0x4c64];
    classMESSDATA mData[10];        // +0x4c64
    unsigned char _pad_4e6c[0x4efc - 0x4e6c];
    unsigned char mList_no;         // +0x4efc
    int tutorial_only_check(short mess_id, unsigned char list_no);
    tagMOJIDATAINFO * get_mess_data(int mess_id, unsigned char list_no);
};

extern unsigned int DAT_004ea170;
extern unsigned char DAT_0055140f;
extern unsigned char DAT_00551412;

#define IS_CTRL(p, c) (((p)->mFlag & 4) && (p)->mCode == (c))

inline tagMOJIDATAINFO * classMESSAGE::get_mess_data(int mess_id, unsigned char list_no)
{
    tagMOJIDATAINFO * pData;

    if (!mData[list_no].mpMes_data) {
        return 0;
    }
    if (list_no >= 10) {
        list_no = mList_no;
    }
    if (mess_id >= mData[list_no].mMess_num) {
        return 0;
    }
    pData = mData[list_no].mppMess_list[mess_id];
    if (IS_CTRL(pData, 1)) {
        return 0;
    }
    return pData;
}

int classMESSAGE::tutorial_only_check(short mess_id, unsigned char list_no)
{
    tagMOJIDATAINFO * pData;
    int ret;
    int start;

    ret = 1;
    start = 0;
    if (DAT_004ea170 & 0x100000) {
        ret = 0;
    } else {
        if (list_no >= 10) {
            list_no = DAT_0055140f ? 4 : 1;
        }
        if (mess_id >= mData[list_no].mMess_num) {
            ret = 0;
        } else if (DAT_00551412 == 1) {
            ret = 0;
        } else {
            pData = get_mess_data(mess_id, list_no);
            if (pData) {
                for (;; pData++) {
                    if (IS_CTRL(pData, 54)) {
                        start = 1;
                        continue;
                    }
                    if (IS_CTRL(pData, 55)) {
                        start = 0;
                        continue;
                    }
                    if (!(pData->mFlag & 4) && !start) {
                        ret = 0;
                        break;
                    }
                    if (IS_CTRL(pData, 1)) {
                        break;
                    }
                    if ((pData->mFlag & 4) && !start) {
                        ret = 0;
                        break;
                    }
                }
            }
        }
    }
    return ret;
}

#endif
