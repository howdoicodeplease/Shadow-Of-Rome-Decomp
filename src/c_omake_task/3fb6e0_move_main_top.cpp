// Recovered from c_omake_task.cpp: move_main_top at 0x3fb6e0, 568 bytes.
// Fable clean C

#ifndef RECOVERED_MOVE_MAIN_TOP_CPP
#define RECOVERED_MOVE_MAIN_TOP_CPP

// classOMAKE_TASK::move_main_top  0x3fb6e0  (568 bytes)
// from c_omake_task.cpp.  Extras menu top screen: cancel leaves the menu,
// confirm opens the selected (unlocked) item with a fade and BGM change,
// left/right flgeat moves the cursor round the eight items.

class classFADE_TASK {
public:
    int fade_out(unsigned short time, unsigned int a, unsigned int b, unsigned char c, unsigned int col);
};

class classBGM_TASK {
public:
    void bgm_pause_all(unsigned char mode, float fade_time);
    void bgm_play_end_all(unsigned char mode, float fade_time);
};

struct OMAKE_TBL {
    short mFlag_no;                 // +0x0
    short mSpr_no;                  // +0x2
    short mDemo_no;                 // +0x4
    short mName;                    // +0x6
    short mMess;                    // +0x8
    short mMess_lock;               // +0xa
};

class classOMAKE_TASK {
public:
    unsigned char mRno0;            // +0x0
    unsigned char mRno1;            // +0x1
    unsigned char mRno2;            // +0x2
    unsigned char mRno3;            // +0x3
    unsigned char _pad_4[0xfbc - 4];
    signed char mSelect;            // +0xfbc
    void trans_top();
    void move_main_top();
};

extern OMAKE_TBL DAT_00494b50[];
extern classFADE_TASK DAT_00503b40;
extern classBGM_TASK DAT_00555680;
extern unsigned int DAT_004bd318;
extern unsigned int DAT_004bd31c;
struct CFGD { unsigned char pad[0x18]; unsigned int mOmake_flg[8]; };
extern CFGD Configdata;

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);

static inline int omake_flag(unsigned int no)
{
    return Configdata.mOmake_flg[no >> 5] & (1 << (no & 0x1f));
}
static inline int omake_open(OMAKE_TBL *p)
{
    if (p->mFlag_no >= 0) {
        if (omake_flag(p->mFlag_no))
            return 1;
        return 0;
    }
    return 1;
}
void classOMAKE_TASK::move_main_top()
{
    OMAKE_TBL *pOmake;
    int flg;
    int trg;
    int rep;

    trg = DAT_004bd318;
    pOmake = &DAT_00494b50[mSelect];
    rep = DAT_004bd31c;
    if (trg & 2) {
        se_call(0x6000400, (unsigned int)this, 0, 0, 0, 0);
        mRno0 = 1;
        mRno1 = 3;
        mRno2 = 0;
        {
            mRno3 = 0;
        }
    } else if (trg & 1) {
        flg = omake_open(pOmake);
        if (flg) {
            mRno2 = mSelect + 1;
            mRno3 = 0;
            se_call(0x4000400, (unsigned int)this, 0, 0, 0, 0);
            DAT_00503b40.fade_out(15, 0, 0, 255, 0xfffffd);
            if (mSelect > 0 && mSelect < 6)
                DAT_00555680.bgm_pause_all(1, 0.5f);
            if (mSelect == 0)
                DAT_00555680.bgm_play_end_all(1, 0.5f);
        }
    } else if (rep & 0x20) {
        mSelect--;
        if (mSelect < 0)
            mSelect = 7;
        se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
    } else if (rep & 0x10) {
        mSelect++;
        if (mSelect >= 8)
            mSelect = 0;
        se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
    }
    trans_top();
}

#endif
