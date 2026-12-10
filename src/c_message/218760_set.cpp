// Recovered from c_message.cpp: set at 0x218760, 800 bytes.
// set

#ifndef RECOVERED_SET_CPP
#define RECOVERED_SET_CPP

// classMESSAGE::set at 0x218760 (c_message.cpp).

struct tagMOJIDATAINFO {
    signed char mCode;              // +0x0
    signed char mSub;               // +0x1
    unsigned short mParam;          // +0x2
    unsigned char mAttr;            // +0x4
    unsigned char mFlag;            // +0x5
};

struct MESS_INFO {
    short mMess_id;                 // +0x0
    unsigned char mList_no;         // +0x2
    unsigned char mFlag;            // +0x3
    tagMOJIDATAINFO * mpData;       // +0x4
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
    unsigned char _pad_0[0x3fd8];
    MESS_INFO mQueue[16];           // +0x3fd8
    unsigned char _pad_4058[0x4c64 - 0x4058];
    classMESSDATA mData[10];        // +0x4c64
    MESS_INFO * mpQueue_out;        // +0x4e6c
    MESS_INFO * mpQueue_in;         // +0x4e70
    unsigned char _pad_4e74[0x4efc - 0x4e74];
    unsigned char mList_no;         // +0x4efc
    unsigned char m4efd;            // +0x4efd
    unsigned char m4efe;            // +0x4efe
    unsigned char _pad_4eff[3];
    unsigned char mFlag;            // +0x4f02
    unsigned char _pad_4f03[0x4f0e - 0x4f03];
    short m4f0e;                    // +0x4f0e
    unsigned char _pad_4f10[2];
    short mQueue_num;               // +0x4f12
    int queue(short mess_id, unsigned char list_no, unsigned int flag);
    int set(short mess_id, unsigned char list_no, unsigned int flag);
    int tutorial_only_check(short mess_id, unsigned char list_no);
    int window_use_check(tagMOJIDATAINFO * pData);
    tagMOJIDATAINFO * get_mess_data(int mess_id, unsigned char list_no);
};

extern unsigned int DAT_004ea170;
extern unsigned char DAT_0055140f;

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

int classMESSAGE::set(short mess_id, unsigned char list_no, unsigned int flag)
{
    int ret;
    MESS_INFO * pmpQueue_top_next;
    tagMOJIDATAINFO * pData;

    ret = -1;
    if (DAT_004ea170 & 0x100000) {
        return ret;
    }
    if (list_no >= 10) {
        list_no = DAT_0055140f ? 4 : 1;
    }
    if (mess_id >= mData[list_no].mMess_num) {
        return -1;
    }
    if ((flag & 4) && mQueue_num > 0) {
        return -1;
    }
    if (tutorial_only_check(mess_id, list_no) == 1) {
        return -1;
    }
    if (mQueue_num == 0) {
        return queue(mess_id, list_no, flag);
    }
    if (flag & 1) {
        ret = 0;
    } else {
        pmpQueue_top_next = mpQueue_out + 1;
        if (pmpQueue_top_next >= &mQueue[16]) {
            pmpQueue_top_next -= 16;
        }
        if ((pmpQueue_top_next->mFlag & 0x80) && pmpQueue_top_next->mMess_id == mess_id) {
            m4efd = 6;
            m4efe = 0;
        } else if (!(mpQueue_out->mFlag & 0x80) || mpQueue_out->mMess_id != mess_id) {
            ret = 0;
        }
    }
    if (ret == 0) {
        pData = get_mess_data(mess_id, list_no);
        if (pData) {
            mpQueue_out->mFlag = 0x80;
            mpQueue_out->mMess_id = mess_id;
            mpQueue_out->mFlag |= (unsigned char)flag;
            mpQueue_out->mpData = pData;
            mList_no = list_no;
            mpQueue_out->mList_no = list_no;
            m4efd = 0;
            m4efe = 0;
            ret = mQueue_num;
            m4f0e = -1;
            mFlag |= 8;
            if (window_use_check(pData) == 1) {
                mFlag |= 0x80;
            }
        } else {
            ret = -1;
        }
    }
    return ret;
}

#endif
