// Recovered from c_briefing_memo.cpp: trans at 0x350a20, 264 bytes.
// classBRIEFING_MEMO::trans: memo data address taken into a local before the branch

#ifndef RECOVERED_TRANS_CPP
#define RECOVERED_TRANS_CPP

// classBRIEFING_MEMO::trans (0x350a20): draws the briefing memo: the
// background sprite, then the arena or mission page and the button prompt.

class classANM_SPR {
public:
    unsigned char _pad[4012];

    void spr_gp_disp(unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);
};

class classMESSAGE {
public:
    void mess_print(unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
};

class classCONFIGDATA {
public:
    unsigned char _pad_0[0xf];
    unsigned char mF;                   // +0x0f
};

struct BRIEFING_MEMO_DATA;
struct BRIEFING_MEMO_MESS;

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

    void trans();
    void arena_memo_trans(BRIEFING_MEMO_DATA *);
    void mission_memo_trans();
};

extern classANM_SPR DAT_00550148;
extern BRIEFING_MEMO_DATA DAT_005528b0;
extern classMESSAGE DAT_004f0830;
extern unsigned int DAT_00552234;
extern classCONFIGDATA Configdata;

void classBRIEFING_MEMO::trans()
{
    if (!mpSpr) {
        return;
    }
    if (mTrans_flag & 1) {
        DAT_00550148.spr_gp_disp(6, 8, 0, 0, 0xfffff9, 2, 0x80808080, 0x100, 0x100, 0);
    }
    if (!(DAT_00552234 & 0x2000000) && (mTrans_flag & 2)) {
        BRIEFING_MEMO_DATA *p = &DAT_005528b0;
        if (mpBrief_tbl) {
            arena_memo_trans(p);
        } else {
            mission_memo_trans();
        }
        DAT_004f0830.mess_print(0x2a7, Configdata.mF ? 3 : 0, 360, 384, 0xc88, 0xfffff9, 80);
    }
}

#endif
