#ifndef RECOVERED_C_MESSAGE_GET_PRINT_SIZE_CPP
#define RECOVERED_C_MESSAGE_GET_PRINT_SIZE_CPP

// Recovered from c_message.cpp: classMESSAGE::get_print_size at 0x218320,
// 176 bytes.  Indexes mData[list_no].mppMess_list[mess_no] (classMESSDATA is
// 52 bytes at +0x4c64) and calls classMESSAGE::print_move_sub (0x216a80)
// with positions 0, flag | 0x01000000, list_no and alpha 0x60.  It then
// fills size[0..3] with the x/y min values and their max-min extents from
// +0x4f92..+0x4f98 and returns 1.

class tagMOJIDATAINFO;

struct classMESSDATA {
    tagMOJIDATAINFO *mpMes_data;
    tagMOJIDATAINFO **mppMess_list;
    unsigned int mMess_num;
    unsigned int mData_size;
    char pad0[0x34 - 0x10];
};

class classMESSAGE {
public:
    char pad0[0x4c64];
    classMESSDATA mData[1];
    char pad1[0x4f92 - (0x4c64 + 0x34)];
    short mPrint_sub_pos_x_min;
    short mPrint_sub_pos_x_max;
    short mPrint_sub_pos_y_min;
    short mPrint_sub_pos_y_max;

    int get_print_size(int *size, unsigned short mess_no,
                       unsigned char list_no, unsigned int flag);
    void print_move_sub(tagMOJIDATAINFO *pData, short def_pos_x,
                        short def_pos_y, unsigned int pos_z,
                        unsigned int flag, unsigned char list_no,
                        unsigned char alpha);
};

int classMESSAGE::get_print_size(int *size, unsigned short mess_no,
                                 unsigned char list_no, unsigned int flag)
{
    tagMOJIDATAINFO *pData = mData[list_no].mppMess_list[mess_no];

    print_move_sub(pData, 0, 0, 0, flag | 0x01000000, list_no, 0x60);
    size[0] = mPrint_sub_pos_x_min;
    size[1] = mPrint_sub_pos_y_min;
    size[2] = mPrint_sub_pos_x_max - mPrint_sub_pos_x_min;
    size[3] = mPrint_sub_pos_y_max - mPrint_sub_pos_y_min;
    return 1;
}

#endif
