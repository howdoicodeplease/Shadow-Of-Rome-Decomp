// Recovered from c_briefing_memo.cpp: mission_memo_trans at 0x350780, 672 bytes.
// big10 clean C

#ifndef RECOVERED_MISSION_MEMO_TRANS_CPP
#define RECOVERED_MISSION_MEMO_TRANS_CPP

// classBRIEFING_MEMO::mission_memo_trans  0x350780  (672 bytes)
// from c_briefing_memo.cpp.  Draws the mission page of the briefing memo:
// the title, then a framed box and memo line per mission objective, with a
// check mark on the objectives already done.

struct LINE_F5_XYZ {
    unsigned int xy;
    unsigned int z;
};

struct LINE_F5 {
    unsigned int tag0;
    unsigned int tag1;
    unsigned int rgba;
    unsigned char _pad_c[3];
    unsigned char m0f;
    LINE_F5_XYZ v[5];
};

class classSYSTEM {
public:
    void *packet_malloc(unsigned int size);
};

class classPRIM_OT {
public:
    void entry(void *p, unsigned int pri);
};

class classMESSAGE {
public:
    void mess_print(unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
};

class classCONFIGDATA {
public:
    unsigned char _pad_0[4];
    unsigned char m4;                   // +0x04
    unsigned char _pad_5[10];
    unsigned char mF;                   // +0x0f
};

class classANM_SPR {
public:
    unsigned char _pad[4012];
};

struct BRIEFING_MEMO_MESS {
    unsigned short m0;
    unsigned short mTitle;
    unsigned short mMess0;
    unsigned short mMess1;
    unsigned short mMess2;
};

class classBRIEFING_MEMO {
public:
    unsigned char mSub_rno0;
    unsigned char mSub_rno1;
    unsigned char mSub_rno2;
    unsigned char mSub_rno3;
    signed char mTrans_flag;
    unsigned char _pad1_3[3];
    int mTimer;
    int mWork_no;
    int mMess_no;
    unsigned int *mpSpr;
    classANM_SPR mAnm_spr;
    BRIEFING_MEMO_MESS *mpBrief_tbl;

    void mission_memo_trans(void);
};

class classSAVEDATA {
public:
    unsigned char _pad_0[0x630];
    unsigned int mFlag[1];              // +0x630
};

extern classSYSTEM DAT_004ea140;
extern classPRIM_OT DAT_004f0800;
extern classMESSAGE DAT_004f0830;
extern classCONFIGDATA Configdata;
extern classSAVEDATA DAT_00551c00;
extern classANM_SPR DAT_00550148;
extern unsigned char DAT_00552504;
extern unsigned char DAT_00552505;

extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);

void classBRIEFING_MEMO::mission_memo_trans(void)
{
    LINE_F5 *pBox;
    short i;
    int no;

    if (DAT_00552505 == 255)
        return;
    no = mMess_no;
    DAT_004f0830.mess_print(no, Configdata.mF ? 3 : 0, 256, 62,
                            (Configdata.m4 != 1 ? 0x99 : 0x88) | 0x2000c00, 0xfffff9, 80);
    for (i = 0; i <= DAT_00552504; i++) {
        pBox = (LINE_F5 *)DAT_004ea140.packet_malloc(56);
        if (pBox) {
            pBox->tag0 = 0x80000000;
            pBox->tag1 = 0x80280042;
            pBox->v[0].xy = ((((short)(i * 88 + 104) + 1) * 8 + 0x7900) << 16) | 0x7390;
            pBox->v[0].z = 0xfffff9;
            pBox->v[1].xy = ((((short)(i * 88 + 104) + 1) * 8 + 0x7900) << 16) | 0x7470;
            pBox->v[1].z = 0xfffff9;
            pBox->v[2].xy = ((((short)(i * 88 + 104) + 15) * 8 + 0x7900) << 16) | 0x7470;
            pBox->v[2].z = 0xfffff9;
            pBox->v[3].xy = ((((short)(i * 88 + 104) + 15) * 8 + 0x7900) << 16) | 0x7390;
            pBox->v[3].z = 0xfffff9;
            pBox->v[4].xy = ((((short)(i * 88 + 104) + 1) * 8 + 0x7900) << 16) | 0x7390;
            pBox->v[4].z = 0xfffff9;
            pBox->tag1 |= 0x22000;
            pBox->m0f = 0;
            pBox->rgba = 0x40001020;
            DAT_004f0800.entry(pBox, 3);
        }
        DAT_004f0830.mess_print(no + 1 + i, Configdata.mF ? 3 : 0, 80, (short)(i * 88 + 104),
                                (Configdata.m4 != 1 ? 0x88 : 0x77) | 0xc00, 0xfffff9, 80);
        if (DAT_00551c00.mFlag[(unsigned int)(i + 52) >> 5] & (1 << ((i + 52) & 0x1f)))
            spr_gp_disp(&DAT_00550148, 17, 8, -188, (short)(i * 88 - 148), 0xfffff9, 3, 0x80808080, 256, 256, 0);
    }
}

#endif
