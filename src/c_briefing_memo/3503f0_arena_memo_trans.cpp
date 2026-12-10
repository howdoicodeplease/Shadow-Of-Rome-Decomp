// Recovered from c_briefing_memo.cpp: arena_memo_trans at 0x3503f0, 912 bytes.
// briefing arena page: 3 line boxes + 7 mess_print

// classBRIEFING_MEMO::arena_memo_trans  0x3503f0  (912 bytes)
// Draws the arena page of the briefing memo: three framed boxes, the page
// title and, for each box, its heading and the memo line from the table.

#ifndef RECOVERED_ARENA_MEMO_TRANS_CPP
#define RECOVERED_ARENA_MEMO_TRANS_CPP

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

struct BRIEFING_MEMO_DATA;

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

    void arena_memo_trans(BRIEFING_MEMO_DATA *);
};

extern classSYSTEM DAT_004ea140;
extern classPRIM_OT DAT_004f0800;
extern classMESSAGE DAT_004f0830;
extern classCONFIGDATA Configdata;

void classBRIEFING_MEMO::arena_memo_trans(BRIEFING_MEMO_DATA *)
{
    LINE_F5 *pBox;
    short i;
    short y;

    pBox = (LINE_F5 *)DAT_004ea140.packet_malloc(168);
    if (pBox) {
        for (i = 0; i < 3; i++) {
            y = i * 88 + 104;
            pBox->tag0 = 0x80000000;
            pBox->tag1 = 0x80280042;
            pBox->v[0].xy = (((y + 1) * 8 + 0x7900) << 16) | 0x7390;
            pBox->v[0].z = 0xfffff9;
            pBox->v[1].xy = (((y + 1) * 8 + 0x7900) << 16) | 0x7470;
            pBox->v[1].z = 0xfffff9;
            pBox->v[2].xy = (((y + 15) * 8 + 0x7900) << 16) | 0x7470;
            pBox->v[2].z = 0xfffff9;
            pBox->v[3].xy = (((y + 15) * 8 + 0x7900) << 16) | 0x7390;
            pBox->v[3].z = 0xfffff9;
            pBox->v[4].xy = (((y + 1) * 8 + 0x7900) << 16) | 0x7390;
            pBox->v[4].z = 0xfffff9;
            pBox->tag1 |= 0x22000;
            pBox->m0f = 0;
            pBox->rgba = 0x40001020;
            DAT_004f0800.entry(pBox, 3);
            pBox++;
        }
    }
    DAT_004f0830.mess_print(mpBrief_tbl->mTitle, Configdata.mF ? 3 : 0, 256, 62,
                            (Configdata.m4 != 1 ? 0x99 : 0x88) | 0x2000c00, 0xfffff9, 80);
    DAT_004f0830.mess_print(514, Configdata.mF ? 3 : 0, 80, 104,
                            (Configdata.m4 != 1 ? 0x88 : 0x77) | 0xc00, 0xfffff9, 80);
    DAT_004f0830.mess_print(mpBrief_tbl->mMess0, Configdata.mF ? 3 : 0, 80, 124,
                            (Configdata.m4 != 1 ? 0x88 : 0x77) | 0xc00, 0xfffff9, 80);
    DAT_004f0830.mess_print(515, Configdata.mF ? 3 : 0, 80, 192,
                            (Configdata.m4 != 1 ? 0x88 : 0x77) | 0xc00, 0xfffff9, 80);
    DAT_004f0830.mess_print(mpBrief_tbl->mMess1, Configdata.mF ? 3 : 0, 80, 212,
                            (Configdata.m4 != 1 ? 0x88 : 0x77) | 0xc00, 0xfffff9, 80);
    DAT_004f0830.mess_print(516, Configdata.mF ? 3 : 0, 80, 280,
                            (Configdata.m4 != 1 ? 0x88 : 0x77) | 0xc00, 0xfffff9, 80);
    DAT_004f0830.mess_print(mpBrief_tbl->mMess2, Configdata.mF ? 3 : 0, 80, 300,
                            (Configdata.m4 != 1 ? 0x88 : 0x77) | 0xc00, 0xfffff9, 80);
}

#endif
