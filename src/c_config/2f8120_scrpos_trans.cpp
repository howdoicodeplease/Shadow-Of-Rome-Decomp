// Recovered from c_config.cpp: scrpos_trans at 0x2f8120, 1152 bytes.
// tile_set inline with int coords and (x+0x700)<<4, ok_pos/back_pos -= forms

#ifndef RECOVERED_SCRPOS_TRANS_CPP
#define RECOVERED_SCRPOS_TRANS_CPP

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

    void scrpos_trans(unsigned char mess_flag);
};

class TILE {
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
    unsigned short X0;
    unsigned short Y0;
    unsigned int Z0;
    unsigned short X1;
    unsigned short Y1;
    unsigned int Z1;
};

typedef int sceVu0IVECTOR[4] __attribute__((aligned(16)));

extern classCONFIGDATA Configdata;
extern char Message[];
extern TILE *DAT_004ecd3c;
extern char DAT_004f0800[];

extern "C" short mess_print(classMESSAGE *, unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
extern "C" void entry(classPRIM_OT *, void *, unsigned int);
extern "C" short Num_print(int, short, short, unsigned int, unsigned int, unsigned char);
extern "C" int get_print_size(classMESSAGE *, int *, unsigned short, unsigned char, unsigned int);

#define MESS_FLAG (Configdata.mMess_type ? 3 : 0)
#define COL(a, b) (Configdata.mLanguage != 1 ? b : a)

inline void tile_set(TILE *pTile, unsigned int rgba, int x0, int y0, int x1, int y1)
{
    pTile->Tag = 0x80000000;
    pTile->Attribute = 0x14180006;
    pTile->Attribute |= 0x40000;
    pTile->Fix = 0x80;
    *(unsigned int *)&pTile->R0 = rgba;
    *(unsigned int *)&pTile->X0 = (((x0 + 0x700) << 4) & 0xffff) | ((y0 + 0xf20) << 19);
    pTile->Z0 = 0xfffffb;
    *(unsigned int *)&pTile->X1 = (((x1 + 0x700) << 4) & 0xffff) | ((y1 + 0xf20) << 19);
    pTile->Z1 = 0xfffffb;
    entry((classPRIM_OT *)DAT_004f0800, pTile, 2);
}

void classCONFIG::scrpos_trans(unsigned char mess_flag)
{
    TILE *pTile;
    int i;
    sceVu0IVECTOR size;
    short back_pos;
    short ok_pos;

    pTile = DAT_004ecd3c;
    tile_set(&pTile[0], 0x303030, 0, 223, 512, 225);
    tile_set(&pTile[1], 0x303030, 254, 0, 256, 448);
    pTile += 2;
    for (i = 12; i > 1; i--) {
        unsigned int rgba = (i & 1) ? 0 : (96 - i * 8) << 16;
        tile_set(pTile, rgba, i * 6, i * 6, 512 - i * 6, 448 - i * 6);
        pTile++;
    }
    DAT_004ecd3c = pTile;
    if (mess_flag) {
        ok_pos = 0x1b0;
        get_print_size((classMESSAGE *)Message, size, 0x2a7, MESS_FLAG, COL(0x88, 0x99) | 0xc00);
        ok_pos -= size[2];
        back_pos = ok_pos;
        get_print_size((classMESSAGE *)Message, size, 0x2aa, MESS_FLAG, COL(0x88, 0x99) | 0xc00);
        back_pos -= size[2] + 0x24;
        Num_print(Configdata.mDisp_user_ofs_x >> 1, 250, 256, COL(0x77, 0x88) | 0x200000, 0xfffffc, 0x50);
        Num_print(Configdata.mDisp_user_ofs_y >> 1, 262, 256, COL(0x77, 0x88), 0xfffffc, 0x50);
        mess_print((classMESSAGE *)Message, 0x1cc, MESS_FLAG, 0x100, 0x6a, COL(0x88, 0x99) | 0x2002000, 0xfffffc, 0x60);
        mess_print((classMESSAGE *)Message, 0x2aa, MESS_FLAG, back_pos, 0x166, COL(0x88, 0x99), 0xfffffc, 0x50);
        mess_print((classMESSAGE *)Message, 0x2a7, MESS_FLAG, ok_pos, 0x166, COL(0x88, 0x99), 0xfffffc, 0x50);
    }
}

#endif
