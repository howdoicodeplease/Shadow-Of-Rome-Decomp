// Recovered from c_salvo_list.cpp: pad_check at 0x3ec250, 1348 bytes.
// pad words in locals; salvo_chk/salvo_new_set inlines

// classSALVO_LIST::pad_check (0x3ec250, c_salvo_list.cpp)
// Salvo list input: page slide animation (mSub_rno1 0/1), cursor and page
// moves (mSub_rno1 2), then clamps the selection and marks the selected
// salvo as seen.

#ifndef RECOVERED_PAD_CHECK_CPP
#define RECOVERED_PAD_CHECK_CPP

struct SALNUM {
    unsigned short num : 15;
    unsigned short flg : 1;
};

class SAVEDATA_VIEW {
public:
    unsigned char _pad_0[1040];
    SALNUM mSalvo_num[256];
};

class classCONFIGDATA {
public:
    unsigned char _pad_0[1620];
    unsigned int mSalvo_flg[8];
    unsigned int mSalvo_new[8];
};

class classFADE_TASK {
public:
    int fade_out(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
};

class classSALVO_LIST {
public:
    unsigned char mSub_rno0;
    unsigned char mSub_rno1;
    unsigned char mSub_rno2;
    unsigned char mCount;
    int mSelect_no;
    int mCursor_x;
    int mCursor_y;
    int mPage_no;
    int mNext_win_pos;
    unsigned char mNext_move_cnt;
    unsigned char mNew_icon_flg;
    unsigned char mMode;
    unsigned char mComplete_flg;
    int complete_check(unsigned char mode);
    void pad_check(void);
};

extern classCONFIGDATA Configdata;
extern classFADE_TASK DAT_00503b40;
extern unsigned short DAT_00493b00[];
extern int DAT_00551c00 __attribute__((section(".data")));
extern unsigned int DAT_004bd2fc;
extern unsigned int DAT_004bd318;
extern unsigned int DAT_004bd31c;
#define Savedata ((SAVEDATA_VIEW *)&DAT_00551c00)
#define FLAG_CHK(a, n) ((a)[(n) >> 5] & (1 << ((n) & 0x1f)))
#define FLAG_SET(a, n) ((a)[(n) >> 5] |= (1 << ((n) & 0x1f)))

void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

static inline unsigned int salvo_chk(int no)
{
    unsigned short id;

    id = DAT_00493b00[no];
    return FLAG_CHK(Configdata.mSalvo_flg, (unsigned char)id);
}

static inline void salvo_new_set(int no)
{
    unsigned short id;

    id = DAT_00493b00[no];
    FLAG_SET(Configdata.mSalvo_new, (unsigned char)id);
}

void classSALVO_LIST::pad_check(void)
{
    int page_flg;
    int disp_bak;
    int seln_bak;
    float rate;
    unsigned int trg = DAT_004bd318;
    unsigned int rep = DAT_004bd31c;
    unsigned int on = DAT_004bd2fc;

    page_flg = 0;
    disp_bak = mCursor_x + mCursor_y * 8;
    seln_bak = mSelect_no;
    switch (mSub_rno1) {
    case 0:
        mNext_move_cnt++;
        rate = (float)(16 - mNext_move_cnt) / 16.0f;
        rate = rate * rate;
        rate = rate * rate;
        mNext_win_pos = (int)(512.0f * rate);
        if (mNext_move_cnt >= 16) {
            mNext_win_pos = 0;
            page_flg = 2;
            mPage_no++;
            mSub_rno1 = 2;
        }
        break;
    case 1:
        mNext_move_cnt++;
        rate = (float)(16 - mNext_move_cnt) / 16.0f;
        rate = rate * rate;
        rate = rate * rate;
        mNext_win_pos = (int)(-512.0f * rate);
        if (mNext_move_cnt >= 16) {
            mNext_win_pos = 0;
            page_flg = 2;
            mPage_no--;
            mSub_rno1 = 2;
        }
        break;
    case 2:
        if (trg & 2) {
            mSub_rno0++;
            if (mMode == 0) {
                DAT_00503b40.fade_out(10, 0, 0, 255, 0xfffffd);
            } else {
                DAT_00503b40.fade_out(15, 0, 0, 255, 0xfffffd);
            }
        } else if (rep & 0x20) {
            if (mCursor_y > 0) mCursor_y--;
        } else if (rep & 0x10) {
            if (mCursor_y < 3) mCursor_y++;
        } else if (rep & 8) {
            if (mCursor_x > 0) mCursor_x--;
        } else if (rep & 4) {
            if (mCursor_x < 7) mCursor_x++;
        } else if (on & 0x400) {
            if (mPage_no > 0) {
                page_flg = 1;
                mSub_rno1 = 1;
                mNext_win_pos = -512;
                mNext_move_cnt = 0;
            }
        } else if (on & 0x800) {
            if (mPage_no < 5) {
                mSub_rno1 = 0;
                mNext_win_pos = 512;
                page_flg = 1;
                mNext_move_cnt = 0;
            }
        }
        if (page_flg) {
            se_call(0x9000400, (unsigned int)this, 0, 0, 0, 0);
        }
        break;
    }
    mSelect_no = mCursor_x + mCursor_y * 8 + mPage_no * 32;
    if (mSelect_no >= 192) {
        if (page_flg < 2) {
            mSelect_no = seln_bak;
        } else {
            mSelect_no = 191;
        }
        mCursor_x = mSelect_no % 8;
        mCursor_y = (mSelect_no / 8) % 4;
    }
    if (disp_bak != mCursor_x + mCursor_y * 8 && page_flg < 2) {
        se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
    }
    if (seln_bak != mSelect_no || !mSub_rno2) {
        mSub_rno2 = 1;
        mNew_icon_flg = 0;
        if (mMode == 0) {
            if (Savedata->mSalvo_num[(unsigned char)DAT_00493b00[mSelect_no]].num &&
                !Savedata->mSalvo_num[(unsigned char)DAT_00493b00[mSelect_no]].flg) {
                Savedata->mSalvo_num[(unsigned char)DAT_00493b00[mSelect_no]].flg = 1;
                FLAG_SET(Configdata.mSalvo_new, (unsigned char)DAT_00493b00[mSelect_no]);
                mNew_icon_flg = 1;
                mComplete_flg = complete_check(mMode);
            }
        } else {
            if (salvo_chk(mSelect_no) &&
                !FLAG_CHK(Configdata.mSalvo_new, (unsigned char)DAT_00493b00[mSelect_no])) {
                salvo_new_set(mSelect_no);
                mNew_icon_flg = 1;
                mComplete_flg = complete_check(mMode);
            }
        }
    }
}

#endif
