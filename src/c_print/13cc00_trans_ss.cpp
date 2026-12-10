// Recovered from c_print.cpp: trans_ss at 0x13cc00, 592 bytes.
// trans_mm shape; U/8*8 rounding, (int)Pos_y, (unsigned int)pBuff0 + 1 align

#ifndef RECOVERED_TRANS_SS_CPP
#define RECOVERED_TRANS_SS_CPP

// classPRINT::trans_ss (0x13c9b0): turns one queued print string into
// 8x8 font sprites. The record's low byte picks the display page (0 = any)
// and bits 8-11 the colour; ESC + digit changes the colour mid-string.
// Each character becomes a sprite from the font sheet (16 glyphs a row),
// advancing 8 pixels; stops when the sprite buffer is full. Returns the
// next record (2-byte aligned past the terminator).

class classTEX_HANDLE;

class classPRIM_OT {
public:
    void entry(void *pPacket, unsigned int pri);
};

class SPRT_UV {
public:
    unsigned int Tag;
    unsigned int Attribute;
    unsigned char R0;
    unsigned char G0;
    unsigned char B0;
    unsigned char A0;
    unsigned char Fog_r;
    unsigned char Fog_g;
    unsigned char Fog_b;
    unsigned char Fix;
    classTEX_HANDLE *pTex_handle;
    unsigned short Pix_no;
    unsigned short Clut_no;
    unsigned short U0;
    unsigned short V0;
    unsigned short U1;
    unsigned short V1;
    unsigned short X0;
    unsigned short Y0;
    unsigned int Z0;
    unsigned short W;
    unsigned short H;
    unsigned int reserved;
};

class PRINT_WK {
public:
    unsigned char Moji_buff[4096];
    unsigned char *pBuff_ptr;
    SPRT_UV *pSprt_S_keep;
    classTEX_HANDLE *(pTex_handle[6]);
    short Locate_x;
    short Locate_y;
    short Locate_base_x;
    short Locate_base_y;
    unsigned char Tex_tbl_no;
    unsigned char Set_page_no;
    unsigned char Disp_page_no;
    unsigned char _pad1_21[21];
};

class classPRINT {
public:
    PRINT_WK mMoji;
    unsigned char mPrint_cnt;
    unsigned char _pad2_15[15];

    unsigned char * trans_ss(unsigned char * pBuff0, short Pos_x, short Pos_y, PRINT_WK * pMoji);
};

extern classPRIM_OT DAT_004f0800;
extern unsigned char DAT_00428240[][4];

unsigned char * classPRINT::trans_ss(unsigned char * pBuff0, short Pos_x, short Pos_y, PRINT_WK * pMoji)
{
    unsigned int D0;
    unsigned int Clt;
    unsigned short U;
    unsigned short V;
    SPRT_UV * pP;
    SPRT_UV * pP_limit;
    unsigned char flg;
    int x;

    D0 = *(unsigned short *)pBuff0;
    pBuff0 += 2;
    pP = mMoji.pSprt_S_keep;
    pP_limit = pP;
    Clt = (D0 & 0xf00) >> 8;
    if (!(D0 & 0xff)) {
        flg = 1;
    } else if (mMoji.Disp_page_no == (D0 & 0xff)) {
        flg = 1;
    } else {
        flg = 0;
    }
    x = Pos_x;
    do {
        if (*pBuff0 == 0x1b) {
            Clt = pBuff0[1] - '0';
            pBuff0 += 2;
        }
        D0 = *pBuff0 - 0x20;
        pP->Tag = 0x80000000;
        pP->Attribute = 0x20280316;
        U = (D0 & 0x0f) << 3;
        V = (D0 & 0xf0) >> 1;
        U = U / 8 * 8;
        V = V / 8 * 8;
        pP->pTex_handle = pMoji->pTex_handle[0];
        pP->Pix_no = 0;
        pP->Clut_no = 0;
        *(unsigned int *)&pP->R0 = (DAT_00428240[Clt][3] << 24) | ((DAT_00428240[Clt][2] << 16) | (DAT_00428240[Clt][0] | (DAT_00428240[Clt][1] << 8)));
        *(unsigned int *)&pP->X0 = (unsigned short)(((unsigned short)x + 0x700) << 4) | (((unsigned short)(int)Pos_y + 0xf20) << 19);
        *(unsigned int *)&pP->Z0 = 0xffffff;
        *(unsigned int *)&pP->W = 0xc00080;
        *(unsigned int *)&pP->U0 = ((U << 4) + 8) | (((V << 4) + 8) << 16);
        *(unsigned int *)&pP->U1 = ((U + 8) << 4) | (((V + 8) << 4) << 16);
        if (flg) {
            DAT_004f0800.entry(pP, 6);
        }
        pP++;
        if (pP == pP_limit + 0x1000) {
            mMoji.pSprt_S_keep = pP;
            return pBuff0;
        }
        pBuff0++;
        x += 8;
    } while (*pBuff0);
    pBuff0++;
    mMoji.pSprt_S_keep = pP;
    return (unsigned char *)(((unsigned int)pBuff0 + 1) & ~1);
}

#endif
