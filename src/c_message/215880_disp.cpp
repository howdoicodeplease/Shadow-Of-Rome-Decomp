// Recovered from c_message.cpp: disp at 0x215880, 852 bytes.
// disp

#ifndef RECOVERED_DISP_CPP
#define RECOVERED_DISP_CPP

// classMESSAGE::disp at 0x215880 (c_message.cpp).

class classTEX_HANDLE;
class classPAD {
public:
    unsigned int custom_pad_get(int no, unsigned int key);
};

struct FONT_PRIM_INFO {
    unsigned int mAttr;             // +0x00
    unsigned char _pad_4;
    unsigned char mSize;            // +0x05
    unsigned char mList_no;         // +0x06
    unsigned char mCode;            // +0x07
    unsigned short mU;              // +0x08
    unsigned short mV;              // +0x0a
    unsigned short mPos_x;          // +0x0c
    unsigned short mPos_y;          // +0x0e
    unsigned int mZ;                // +0x10
    unsigned short mOfs_x;          // +0x14
    unsigned short mOfs_y;          // +0x16
};

struct tagMESS_TEX_INFO {
    classTEX_HANDLE * mpTex[4];     // +0x00
    short mPitch;                   // +0x10
    unsigned short mHeight;         // +0x12
};

struct classMESSDATA {
    void * mpMes_data;              // +0x00
    void * mppMess_list;            // +0x04
    unsigned int mMess_num;         // +0x08
    unsigned int mData_size;        // +0x0c
    tagMESS_TEX_INFO mTex;          // +0x10
    char _pad_24[0x34 - 0x24];
};

class classMESSAGE {
public:
    unsigned char _pad_0[0x4c60];
    FONT_PRIM_INFO * mpFont;        // +0x4c60
    classMESSDATA mData[10];        // +0x4c64
    unsigned char _pad_4e6c[0x4eff - 0x4e6c];
    unsigned char mAlpha_def;       // +0x4eff
    unsigned char mAlpha;           // +0x4f00
    unsigned char _pad_4f01[0x4f14 - 0x4f01];
    short mFont_num;                // +0x4f14
    unsigned char _pad_4f16[0x4f4e - 0x4f16];
    short mWin_ofs_x;               // +0x4f4e
    short mWin_ofs_y;               // +0x4f50
    unsigned char _pad_4f52[2];
    unsigned short mDisp_flag;      // +0x4f54
    unsigned char _pad_4f56[0x4f80 - 0x4f56];
    short mFade_cnt;                // +0x4f80
    short mFade_max;                // +0x4f82
    int disp(void);
    unsigned int * disp_char_sub(unsigned int * pPrim, classTEX_HANDLE * pTex_handle, unsigned int flag, unsigned char alpha, unsigned short u0, unsigned short v0, unsigned short w0, unsigned short h0, unsigned short x0, unsigned short y0, unsigned int z0);
    void button_disp(unsigned short x, unsigned short y, unsigned int z, unsigned int pad_flag, unsigned int disp_flag, unsigned char alpha);
};

extern classPAD DAT_004bc400;

int classMESSAGE::disp(void)
{
    int i;
    FONT_PRIM_INFO * pFpi;
    tagMESS_TEX_INFO * pTi;
    unsigned int pad_flag;
    unsigned int key_flag;

    pFpi = mpFont;
    pTi = &mData[pFpi->mList_no].mTex;
    if (mDisp_flag & 0x100) {
        mAlpha = mAlpha_def * mFade_cnt / mFade_max;
    } else {
        mAlpha = mAlpha_def;
    }
    for (i = 0; i < mFont_num; i++, pFpi++) {
        if (!(pFpi->mSize & 0x80)) {
            disp_char_sub(0, pTi->mpTex[pFpi->mAttr >> 20], pFpi->mAttr & 0xffcfffff, mAlpha,
                          pFpi->mU, pFpi->mV, pTi->mPitch * (pFpi->mSize & 0xf), pTi->mHeight,
                          pFpi->mOfs_x + (mWin_ofs_x + pFpi->mPos_x),
                          pFpi->mOfs_y + (mWin_ofs_y + pFpi->mPos_y), pFpi->mZ);
        } else {
            switch (pFpi->mCode) {
            case 50:
                switch (pFpi->mV) {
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
                    button_disp(pFpi->mOfs_x + (mWin_ofs_x + pFpi->mPos_x) - 2,
                                pFpi->mOfs_y + (mWin_ofs_y + pFpi->mPos_y) - 4 - (8 - ((pFpi->mAttr >> 4) & 0xf)),
                                0xfffffc, pad_flag, 0, mAlpha);
                }
                break;
            case 51:
                switch (pFpi->mV) {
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
                    unsigned short y = pFpi->mOfs_y + (mWin_ofs_y + pFpi->mPos_y) - 4 - (8 - ((pFpi->mAttr >> 4) & 0xf));
                    unsigned short x = pFpi->mOfs_x + (mWin_ofs_x + pFpi->mPos_x) - 2;
                    button_disp(x, y, 0xfffffc, DAT_004bc400.custom_pad_get(0, key_flag), 0, 96);
                }
                break;
            }
        }
    }
    return mFont_num;
}

#endif
