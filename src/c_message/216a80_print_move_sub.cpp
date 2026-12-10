// Recovered from c_message.cpp: print_move_sub at 0x216a80, 1708 bytes.
// classMESSAGE::print_move_sub; rodata 0x49f0a0; mangled member defsyms; ternary flag |=; letter_span[moji_byte == 1 ? 1 : 0]

// Recovered from c_message.cpp: print_move_sub at 0x216a80, 1708 bytes.
// classMESSAGE::print_move_sub: walk a message, handle control codes, draw
// each glyph (unless flag 0x1000000 asks for size only) and track extents.

#ifndef RECOVERED_PRINT_MOVE_SUB_CPP
#define RECOVERED_PRINT_MOVE_SUB_CPP

class classTEX_HANDLE;

class classPAD {
public:
    unsigned int custom_pad_get(int no, unsigned int key);
};

class tagMOJIDATAINFO {
public:
    char mCharCode[2];
    unsigned short mVramCode;
    unsigned char mSpacing;
    unsigned char mFlag;
};

class tagMESS_TEX_INFO {
public:
    classTEX_HANDLE *(mpMess_tex_handle[4]);
    short mFont_width;
    short mFont_height;
    unsigned int mChar_num_per_width;
    unsigned int mChar_num_per_height;
    unsigned int mChar_num_per_page;
    unsigned int mOverlay_num;
};

class classMESSDATA {
public:
    tagMOJIDATAINFO *mpMes_data;
    tagMOJIDATAINFO **mppMess_list;
    unsigned int mMess_num;
    unsigned int mData_size;
    tagMESS_TEX_INFO mTex_info;
};

class classMESSAGE {
public:
    unsigned char _pad_0[0x4c64];
    classMESSDATA mData[14];        // +0x4c64
    unsigned char _pad_4f3c[0x4f8e - 0x4f3c];
    short mPrint_sub_pos_x;         // +0x4f8e
    short mPrint_sub_pos_y;         // +0x4f90
    short mPrint_sub_pos_x_min;     // +0x4f92
    short mPrint_sub_pos_x_max;     // +0x4f94
    short mPrint_sub_pos_y_min;     // +0x4f96
    short mPrint_sub_pos_y_max;     // +0x4f98
    int print_move_sub(tagMOJIDATAINFO * pData, short def_pos_x, short def_pos_y, unsigned int pos_z, unsigned int flag, unsigned char list_no, unsigned char alpha);
    unsigned int * disp_char_sub(unsigned int * pPrim, classTEX_HANDLE * pTex_handle, unsigned int flag, unsigned char alpha, unsigned short u0, unsigned short v0, unsigned short w0, unsigned short h0, unsigned short x0, unsigned short y0, unsigned int z0);
    void button_disp(unsigned short x, unsigned short y, unsigned int z, unsigned int pad_flag, unsigned int disp_flag, unsigned char alpha);
};

extern classPAD DAT_004bc400;
extern unsigned char DAT_00551404;

int classMESSAGE::print_move_sub(tagMOJIDATAINFO * pData, short def_pos_x, short def_pos_y, unsigned int pos_z, unsigned int flag, unsigned char list_no, unsigned char alpha)
{
    short pos_x;
    short pos_y;
    short zoom_x;
    short zoom_y;
    short letter_span[2];
    short line_span;
    int ret;
    int print_cnt;
    unsigned int tex_ofs;
    tagMESS_TEX_INFO * pTi;
    unsigned int pad_flag;
    unsigned int key_flag;
    unsigned short U0;
    unsigned short V0;
    unsigned char moji_byte;
    unsigned short tex_page;
    unsigned int fontId;
    int mxw;
    int myh;

    pTi = &mData[list_no].mTex_info;
    mPrint_sub_pos_x_min = 512;
    pos_x = def_pos_x;
    pos_y = def_pos_y;
    mPrint_sub_pos_x_max = 0;
    mPrint_sub_pos_y_min = 224;
    mPrint_sub_pos_y_max = 0;
    letter_span[0] = 0;
    letter_span[1] = 1;
    print_cnt = 0;
    line_span = 3;
    zoom_x = flag & 0xf;
    zoom_y = (flag >> 4) & 0xf;
    tex_ofs = (flag >> 20) & 0xf;
    ret = -1;
    while (pData) {
        while (pData->mFlag & 4) {
            switch (pData->mCharCode[0]) {
            case 0:
            case 1:
                ret = 0;
                goto ctrl_end;
            case 3:
            case 4:
                pos_x = def_pos_x;
                pos_y += (short)(line_span + ((pTi->mFont_height * zoom_y) >> 3));
                break;
            case 23:
                pData++;
                letter_span[0] = pData->mVramCode;
                letter_span[1] = pData->mVramCode;
                break;
            case 24:
                pData++;
                line_span = pData->mVramCode;
                break;
            case 6: case 7: case 8: case 9: case 10: case 12: case 15: case 17:
            case 25: case 26: case 27: case 30: case 40: case 41: case 43: case 44:
            case 45: case 47: case 48: case 49: case 52: case 53: case 57: case 58:
            case 61: case 63:
                pData++;
                break;
            case 50:
                pData++;
                switch (pData->mVramCode) {
                case 0:
                    pad_flag = 0x1000;
                    break;
                case 1:
                    pad_flag = 0x8000;
                    break;
                case 2:
                    pad_flag = 0x4000;
                    break;
                case 3:
                    pad_flag = 0x2000;
                    break;
                case 4:
                    pad_flag = 8;
                    break;
                default:
                    pad_flag = 0;
                    break;
                }
                if (pad_flag) {
                    if (!(flag & 0x1000000)) {
                        button_disp(pos_x - 2, pos_y - 4 - (8 - zoom_y), pos_z, pad_flag, 0, alpha);
                    }
                    pos_x += (short)(letter_span[0] + 24);
                }
                break;
            case 51:
                pData++;
                switch (pData->mVramCode) {
                case 0:
                    key_flag = 1;
                    break;
                case 1:
                    key_flag = 2;
                    break;
                default:
                    key_flag = 0;
                    break;
                }
                if (key_flag) {
                    if (!(flag & 0x1000000)) {
                        pad_flag = DAT_004bc400.custom_pad_get(0, key_flag);
                        button_disp(pos_x - 2, pos_y - 4 - (8 - zoom_y), pos_z, pad_flag, 0, alpha);
                    }
                    pos_x += (short)(letter_span[0] + 24);
                }
                break;
            case 11: case 28: case 29: case 31: case 32: case 33: case 34: case 36:
            case 38: case 39: case 42: case 46: case 56: case 59: case 60: case 62:
            case 65:
                pData += 2;
                break;
            case 18:
                pData++;
                zoom_x = pData->mVramCode & 0x1f;
                pData++;
                zoom_y = pData->mVramCode & 0x1f;
                flag &= ~0xff;
                flag |= (DAT_00551404 != 1) ? ((((zoom_y + 1) & 0xf) << 4) | ((zoom_x + 1) & 0xf)) : (((zoom_y & 0xf) << 4) | (zoom_x & 0xf));
                break;
            case 14:
                pData++;
                pos_x = pData->mVramCode;
                pData++;
                pos_y = pData->mVramCode;
                break;
            case 2: case 5: case 13: case 16: case 19: case 20: case 21: case 22:
            case 35: case 37: case 54: case 55: case 64: case 66:
                break;
            }
            pData++;
        }
ctrl_end:
        if (ret) {
            if (pData) {
                moji_byte = (pData->mFlag & 2) ? 1 : 2;
                tex_page = tex_ofs + pData->mVramCode / pTi->mChar_num_per_page;
                fontId = pData->mVramCode % pTi->mChar_num_per_page;
                U0 = pTi->mFont_width * (fontId % pTi->mChar_num_per_width);
                V0 = pTi->mFont_height * (fontId / pTi->mChar_num_per_width);
                key_flag = (unsigned short)(fontId / (pTi->mChar_num_per_page / pTi->mOverlay_num));
                V0 -= (unsigned short)(key_flag * (pTi->mChar_num_per_height * pTi->mFont_height));
                if (!(flag & 0x1000000)) {
                    disp_char_sub(0, pTi->mpMess_tex_handle[tex_page], (key_flag << 16) | flag, alpha,
                                  U0, V0, pTi->mFont_width * moji_byte, pTi->mFont_height,
                                  pos_x, pos_y, pos_z);
                }
                mxw = pos_x + ((pData->mSpacing * (zoom_x * (pTi->mFont_width * moji_byte))) >> 10);
                myh = pos_y + ((pTi->mFont_height * zoom_y) >> 3);
                if (pos_x < mPrint_sub_pos_x_min) {
                    mPrint_sub_pos_x_min = pos_x;
                }
                if (pos_y < mPrint_sub_pos_y_min) {
                    mPrint_sub_pos_y_min = pos_y;
                }
                if (mPrint_sub_pos_x_max < mxw) {
                    mPrint_sub_pos_x_max = mxw;
                }
                if (mPrint_sub_pos_y_max < myh) {
                    mPrint_sub_pos_y_max = myh;
                }
                pos_x += (short)(letter_span[moji_byte == 1 ? 1 : 0] + ((pData->mSpacing * (zoom_x * (pTi->mFont_width * moji_byte))) >> 10));
                print_cnt++;
                mPrint_sub_pos_x = pos_x;
                mPrint_sub_pos_y = pos_y;
                pData++;
            }
        } else {
            pData = 0;
        }
    }
    return print_cnt;
}

#endif
