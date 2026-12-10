// Recovered from c_briefing_memo.cpp: init at 0x350c00, 316 bytes.
// exact; member inline getters fix bne operand order

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

// classBRIEFING_MEMO::init (0x350c00): finds the message block for the
// current stage and the briefing entry for the current stage and area.

class classANM_SPR {
public:
    unsigned char _pad[4012];
};

struct BRIEFING_MESS_RANGE {
    unsigned short mStage;
    unsigned short mMess;
};

struct BRIEFING_MEMO_MESS {
    unsigned char mStage;
    unsigned char mArea;
    unsigned char _pad_2[8];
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

    int init();
};

extern BRIEFING_MESS_RANGE DAT_004a1790[];
extern BRIEFING_MEMO_MESS DAT_004a17d0[];
class classSAVEDATA {
public:
    unsigned char _pad_0[0x904];
    unsigned char m904;
    unsigned char m905;

    unsigned char stage() { return m905; }
    unsigned char area() { return m904; }
};

extern classSAVEDATA Savedata;

void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

int classBRIEFING_MEMO::init()
{
    unsigned int i;

    mWork_no = 0;
    mTrans_flag = 0;
    *(unsigned int *)&mSub_rno0 = 0;
    for (i = 0; DAT_004a1790[i].mStage != 0; i++) {
        if (Savedata.m905 >= DAT_004a1790[i].mStage)
            break;
    }
    mMess_no = DAT_004a1790[i].mMess + (Savedata.m905 - DAT_004a1790[i].mStage) * 5;
    mpBrief_tbl = 0;
    for (i = 0; DAT_004a17d0[i].mStage != 255; i++) {
        if (DAT_004a17d0[i].mStage == Savedata.stage() && DAT_004a17d0[i].mArea == Savedata.area()) {
            mpBrief_tbl = &DAT_004a17d0[i];
            break;
        }
    }
    se_call(0x9000400, (unsigned int)this, 0, 0, 0, 0);
    return 1;
}

#endif
