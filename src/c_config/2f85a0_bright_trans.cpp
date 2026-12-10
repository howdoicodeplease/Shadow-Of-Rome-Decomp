// Recovered from c_config.cpp: bright_trans at 0x2f85a0, 816 bytes.
// group3 clean C

#ifndef RECOVERED_BRIGHT_TRANS_CPP
#define RECOVERED_BRIGHT_TRANS_CPP

// Recovered from c_config.cpp: classCONFIG::bright_trans at 0x2f85a0, 816 bytes.

class classANM_SPR;
class classMESSAGE;
class classPRIM_OT;
class _CONFIG_MENU_TBL;

class classCONFIGDATA {
public:
    unsigned char mVersion;
    unsigned char mRegion;
    unsigned char mFreq_mode;
    unsigned char mAge_limit;
    unsigned char mLanguage;
    signed char mDisp_user_ofs_x;
    signed char mDisp_user_ofs_y;
    unsigned char mCaption;
    unsigned char mAudio;
    unsigned char mBgm_volume;
    unsigned char mSe_volume;
    unsigned char mVoice_volume;
    unsigned char mVibration;
    unsigned char mCam_type;
    unsigned char mPad_type;
    unsigned char mMess_type;
};

class classCONFIG {
public:
    classANM_SPR *mpAnm_spr;
    unsigned char mSub_rno0;
    unsigned char mSub_rno1;
    unsigned char mSub_rno2;
    unsigned char mSub_rno3;
    signed char mSel_category;
    signed char mSel_id;
    signed char mCategory_num;
    signed char mId_num;
    signed char mSel_result;
    unsigned char mTrans_flag;
    unsigned char mBeep_trg;
    unsigned char pad;
    short mNext_pos_x;
    short mBack_pos_x;
    unsigned char *mpData_buf_adr;
    _CONFIG_MENU_TBL *mpCategory_tbl;

    void bright_trans(void);
};

struct POLY_G4 {
    unsigned int Tag;
    unsigned int Attribute;
    unsigned char R0, G0, B0, A0;
    unsigned char Fog_r, Fog_g, Fog_b, Fix;
    unsigned int Rgba0;             // +0x10
    unsigned int Rgba1;             // +0x14
    unsigned int Xy0;               // +0x18
    unsigned int Z0;                // +0x1c
    unsigned int Xy1;               // +0x20
    unsigned int Z1;                // +0x24
    unsigned int Rgba2;             // +0x28
    unsigned int Rgba3;             // +0x2c
    unsigned int Xy2;               // +0x30
    unsigned int Z2;                // +0x34
    unsigned int Xy3;               // +0x38
    unsigned int Z3;                // +0x3c
};

extern classCONFIGDATA Configdata;
extern char Message[];
extern POLY_G4 *DAT_004ecd3c;
extern unsigned int DAT_004668d0[];
extern unsigned char DAT_004668f0[];
extern char DAT_004f0800[];

extern "C" short mess_print(classMESSAGE *, unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
extern "C" void entry(classPRIM_OT *, void *, unsigned int);

#define MESS_FLAG (Configdata.mMess_type ? 3 : 0)
#define COL(a, b) (Configdata.mLanguage != 1 ? b : a)

inline unsigned int col_rbg(unsigned int rgba, unsigned int bright)
{
    return ((rgba & 0xff) * bright >> 7) | (((rgba >> 8 & 0xff) * bright >> 7) << 8) | (((rgba >> 16 & 0xff) * bright >> 7) << 16);
}

inline void bright(POLY_G4 *pPoly, unsigned int x0, unsigned int y0, unsigned int x1, unsigned int y1, unsigned int rgba)
{
    pPoly->Tag = 0x80000000;
    pPoly->Attribute = 0x5030000c;
    pPoly->Attribute |= 0x40000;
    pPoly->Fix = 0x80;
    pPoly->Rgba0 = rgba;
    pPoly->Rgba1 = rgba;
    pPoly->Rgba2 = rgba;
    pPoly->Rgba3 = rgba;
    pPoly->Xy0 = (((x0 + 0x700) << 4) & 0xffff) | ((y0 + 0xf20) << 19);
    pPoly->Z0 = 0xfffffb;
    pPoly->Xy1 = (((x1 + 0x700) << 4) & 0xffff) | ((y0 + 0xf20) << 19);
    pPoly->Z1 = 0xfffffb;
    pPoly->Xy2 = (((x0 + 0x700) << 4) & 0xffff) | ((y1 + 0xf20) << 19);
    pPoly->Z2 = 0xfffffb;
    pPoly->Xy3 = (((x1 + 0x700) << 4) & 0xffff) | ((y1 + 0xf20) << 19);
    pPoly->Z3 = 0xfffffb;
    entry((classPRIM_OT *)DAT_004f0800, pPoly, 2);
}

void classCONFIG::bright_trans(void)
{
    POLY_G4 *pPoly;
    unsigned int rgba0;
    unsigned int rgba1;
    int i;
    int j;
    int x1;
    int x2;

    pPoly = DAT_004ecd3c;
    bright(pPoly, 0, 224, 512, 226, 0x202080);
    pPoly++;
    for (i = 0, x1 = 0; i < 7; i++, x1 += 73) {
        x2 = x1 + 73;
        rgba0 = DAT_004668d0[i];
        for (j = 0; j < 16; j++) {
            rgba1 = col_rbg(rgba0, DAT_004668f0[j]);
            bright(pPoly, x1, j * 16 + 32, x2, j * 16 + 48u, rgba1);
            pPoly++;
        }
    }
    DAT_004ecd3c = pPoly;
    mess_print((classMESSAGE *)Message, 0x1cb, MESS_FLAG, 0x100, 0x12e, COL(0x88, 0x99) | 0x2002000, 0xfffffc, 0x60);
    mess_print((classMESSAGE *)Message, 0x2a7, MESS_FLAG, mBack_pos_x, 0x166, COL(0x88, 0x99), 0xfffffc, 0x50);
}

#endif
