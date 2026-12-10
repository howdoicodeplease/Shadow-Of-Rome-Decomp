// Recovered from c_saveload.cpp: disp_info at 0x33c500, 1372 bytes.
// disp_info

// disp_info at 0x33c500, 1372 bytes.

#ifndef RECOVERED_DISP_INFO_CPP
#define RECOVERED_DISP_INFO_CPP

class classMESSAGE;

struct SVLD_INDEX {
    unsigned char m0;               // +0x00
    unsigned char m1;               // +0x01
    unsigned char pad2[6];
    unsigned int m8;                // +0x08
    unsigned char padc[4];
    signed char m10;                // +0x10
    unsigned char pad11;
    signed char m12;                // +0x12
    unsigned char m13;              // +0x13
    unsigned char pad14[0x20 - 0x14];
    unsigned short m20;             // +0x20
    unsigned char m22;              // +0x22
};

class classSAVELOAD {
public:
    unsigned char pad0[0x5d];
    signed char m5d;                // +0x5d
    void disp_info(SVLD_INDEX * pIdx, unsigned char disp_no);
};

extern classMESSAGE DAT_004f0830;
extern unsigned char DAT_00551404;
extern unsigned char DAT_0055140f;

extern "C" void disp_sub(classSAVELOAD *, unsigned int, int, int);
extern "C" short mess_print(classMESSAGE *, unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
extern "C" short Num_print(int, short, short, unsigned int, unsigned int, unsigned char);

void classSAVELOAD::disp_info(SVLD_INDEX * pIdx, unsigned char disp_no)
{
    unsigned int hour;
    unsigned int minite;
    short msg_no;
    int i;
    short chapter_save_msg_no_tbl[48] = {
        336, 337, 338, 339, 340, 341, 342, 343, 344, 345, 346, 347, 352, 349, 350, 351,
        348, 353, 354, 355, 356, 357, 358, 359, 360, 361, 362, 363, 364, 365, 366, 367,
        368, 369, 370, 371, 372, 373, 374, 375, 379, 380, 381, 382, 383, 412, 413, 414,
    };
    short save_point_index_tbl[16][3] = {
        {32, 0, 384}, {224, 0, 385}, {67, 0, 387}, {67, 1, 408}, {17, 0, 388}, {97, 0, 389},
        {184, 0, 392}, {181, 0, 403}, {192, 0, 398}, {194, 0, 399}, {197, 0, 400}, {35, 0, 401},
        {65, 0, 404}, {239, 0, 405}, {179, 0, 407}, {-1, -1, -1},
    };

    disp_sub(this, disp_no + 8 + m5d, 0, disp_no * 41);
    if (pIdx->m0) {
        if (pIdx->m10 == -1) disp_sub(this, 7, 0, disp_no * 42);
        else if (pIdx->m10 & 0x10) disp_sub(this, 5, 0, disp_no * 42);
        else if (pIdx->m10 == 6) disp_sub(this, 22, 0, disp_no * 42);
        else disp_sub(this, 6, 0, disp_no * 42);
        if (pIdx->m13 == 1) {
            msg_no = chapter_save_msg_no_tbl[(unsigned short)pIdx->m12];
            mess_print(&DAT_004f0830, msg_no, DAT_0055140f ? 9 : 8, 104, disp_no * 40 + 116,
                       (DAT_00551404 != 1 ? 153 : 136) | 0xc00, 0xfffffc, 96);
        } else {
            for (i = 0; save_point_index_tbl[i][0] >= 0; i++) {
                if (pIdx->m20 == save_point_index_tbl[i][0] && pIdx->m22 == save_point_index_tbl[i][1]) {
                    msg_no = save_point_index_tbl[i][2];
                    mess_print(&DAT_004f0830, msg_no, DAT_0055140f ? 9 : 8, 104, disp_no * 40 + 116,
                               (DAT_00551404 != 1 ? 153 : 136) | 0xc00, 0xfffffc, 96);
                    break;
                }
            }
        }
        switch (pIdx->m1) {
        case 0: disp_sub(this, 18, 0, disp_no * 41); break;
        case 1: disp_sub(this, 19, 0, disp_no * 41); break;
        case 2: disp_sub(this, 20, 0, disp_no * 41); break;
        case 3: disp_sub(this, 21, 0, disp_no * 41); break;
        }
        hour = pIdx->m8 / 60 / 60 / 60;
        minite = pIdx->m8 / 60 / 60 % 60;
        if (pIdx->m8 >= 216000000) {
            hour = 999;
            minite = 59;
        }
        Num_print(hour, 436, disp_no * 41 + 123, 0x232c88, 0xfffffc, 96);
        mess_print(&DAT_004f0830, 653, DAT_0055140f ? 3 : 0, 441, disp_no * 41 + 121, 11400, 0xfffffc, 96);
        Num_print(minite, 452, disp_no * 41 + 123, 0x122c88, 0xfffffc, 96);
    } else {
        mess_print(&DAT_004f0830, 376, DAT_0055140f ? 9 : 8, 104, disp_no * 40 + 116,
                   (DAT_00551404 != 1 ? 153 : 136) | 0xc00, 0xfffffc, 96);
    }
}

#endif
