// Recovered from c_message.cpp: print_move at 0x217130, 200 bytes.
// DeepSeek rewrite: if pre-check + do/while over a char* row pointer, ii++ before p += 24

#ifndef RECOVERED_PRINT_MOVE_CPP
#define RECOVERED_PRINT_MOVE_CPP

// classMESSAGE::print_move at 0x217130 (c_message.cpp).

class tagMOJIDATAINFO;

struct PRINT_DATA {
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

class classMESSAGE {
public:
    unsigned char _pad_0[0x4058];
    PRINT_DATA mPrint[(0x4f74 - 0x4058) / 24];  // +0x4058
    unsigned char _pad_x[0x4f74 - 0x4058 - (0x4f74 - 0x4058) / 24 * 24];
    unsigned short mPrint_num;     // +0x4f74
    unsigned char _pad_4f76[0x4f8e - 0x4f76];
    short mNext_pos_x;             // +0x4f8e
    short mNext_pos_y;             // +0x4f90
    int print_move(void);
    int print_move_sub(tagMOJIDATAINFO * pData, short def_pos_x, short def_pos_y, unsigned int pos_z, unsigned int flag, unsigned char list_no, unsigned char alpha);
};

int classMESSAGE::print_move(void)
{
    tagMOJIDATAINFO * pData;
    short ii;
    short def_pos_x;
    short def_pos_y;
    unsigned int flag;
    unsigned int flag_old;
    int print_cnt;
    unsigned int pos_z;
    unsigned char alpha;

    ii = 0;
    flag = 0;
    {
        char * p;
        print_cnt = 0;
        if (ii < mPrint_num) {
            p = (char *)this;
            do {
                flag_old = flag;
                pData = ((PRINT_DATA *)(p + 0x4058))->mpData;
                flag = ((PRINT_DATA *)(p + 0x4058))->mFlag;
                pos_z = ((PRINT_DATA *)(p + 0x4058))->mPos_z;
                alpha = ((PRINT_DATA *)(p + 0x4058))->mAlpha;
                if (flag_old & 0x1000) {
                    def_pos_x = mNext_pos_x;
                    def_pos_y = mNext_pos_y;
                } else {
                    def_pos_x = ((PRINT_DATA *)(p + 0x4058))->mPos_x;
                    def_pos_y = ((PRINT_DATA *)(p + 0x4058))->mPos_y;
                }
                print_cnt += print_move_sub(pData, def_pos_x, def_pos_y, pos_z, flag, ((PRINT_DATA *)(p + 0x4058))->mList_no, alpha);
                ii++;
                p += 24;
            } while (ii < mPrint_num);
        }
    }
    mPrint_num = 0;
    return print_cnt;
}

#endif
