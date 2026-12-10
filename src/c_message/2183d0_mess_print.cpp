// Recovered from c_message.cpp: mess_print at 0x2183d0, 480 bytes.
// mess_print

#ifndef RECOVERED_MESS_PRINT_CPP
#define RECOVERED_MESS_PRINT_CPP

// classMESSAGE::mess_print at 0x2183d0 (c_message.cpp).

class tagMOJIDATAINFO;

struct PRINT_INFO {
    unsigned char mList_no;        // +0x0
    unsigned char mAlpha;          // +0x1
    unsigned char _pad_2[2];
    short mPos_x;                  // +0x4
    short mPos_y;                  // +0x6
    unsigned int mPos_z;           // +0x8
    unsigned int mFlag;            // +0xc
    tagMOJIDATAINFO * mpData;      // +0x10
    unsigned int _pad_14;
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
    unsigned char _pad_0[0x4058];
    PRINT_INFO mPrint[127];         // +0x4058
    unsigned char _pad_4c40[0x4c64 - 0x4c40];
    classMESSDATA mData[10];        // +0x4c64
    unsigned char _pad_4e6c[0x4f74 - 0x4e6c];
    unsigned short mPrint_num;      // +0x4f74
    unsigned char _pad_4f76[0x4f92 - 0x4f76];
    short mPrint_sub_pos_x_min;     // +0x4f92
    short mPrint_sub_pos_x_max;     // +0x4f94
    short mPrint_sub_pos_y_min;     // +0x4f96
    short mPrint_sub_pos_y_max;     // +0x4f98
    short mess_print(unsigned short mess_no, unsigned char list_no, short pos_x, short pos_y, unsigned int flag, unsigned int pos_z, unsigned char alpha);
    int print_move_sub(tagMOJIDATAINFO * pData, short def_pos_x, short def_pos_y, unsigned int pos_z, unsigned int flag, unsigned char list_no, unsigned char alpha);
};

extern unsigned char DAT_0055140f;

short classMESSAGE::mess_print(unsigned short mess_no, unsigned char list_no, short pos_x, short pos_y, unsigned int flag, unsigned int pos_z, unsigned char alpha)
{
    PRINT_INFO * pPi;

    if (mPrint_num >= 127) {
        return -1;
    }
    if (list_no >= 10) {
        list_no = DAT_0055140f ? 4 : 1;
    }
    if (mess_no >= mData[list_no].mMess_num) {
        return 0;
    }
    if (flag & 0x2000000) {
        print_move_sub(mData[list_no].mppMess_list[mess_no], 0, 0, 0, flag | 0x1000000, list_no, 96);
        flag &= ~0x2000000;
        pos_x -= (short)((mPrint_sub_pos_x_max - mPrint_sub_pos_x_min) >> 1);
        pos_y -= (short)((mPrint_sub_pos_y_max - mPrint_sub_pos_y_min) >> 1);
    }
    pPi = &mPrint[mPrint_num];
    pPi->mList_no = list_no;
    pPi->mAlpha = alpha;
    pPi->mPos_x = pos_x;
    pPi->mPos_y = pos_y;
    pPi->mPos_z = pos_z;
    pPi->mFlag = flag;
    pPi->mpData = mData[list_no].mppMess_list[mess_no];
    mPrint_num++;
    return mPrint_num;
}

#endif
