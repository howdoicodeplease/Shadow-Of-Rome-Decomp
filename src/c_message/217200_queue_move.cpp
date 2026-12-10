// Recovered from c_message.cpp: queue_move at 0x217200, 4384 bytes.
// classMESSAGE::queue_move, group2

#ifndef RECOVERED_QUEUE_MOVE_CPP
#define RECOVERED_QUEUE_MOVE_CPP

// classMESSAGE::queue_move at 0x217200 (c_message.cpp)

class classANM_SPR;
class classTEX_HANDLE;
class QWORD;

class tagMOJIDATAINFO {
public:
    char mCharCode[2];
    unsigned short mVramCode;
    unsigned char mSpacing;
    unsigned char mFlag;
};

class FONT_PRIM_INFO {
public:
    unsigned int flag;
    unsigned char alpha;
    unsigned char byte_num;
    unsigned char list_no;
    unsigned char code;
    unsigned short u0;
    unsigned short v0;
    unsigned short x0;
    unsigned short y0;
    unsigned int z0;
    unsigned short ofs_x;
    unsigned short ofs_y;
};

class MESS_INFO {
public:
    short mess_id;
    unsigned char list_no;
    unsigned char flag;
    tagMOJIDATAINFO *pMess;
};

class PRINT_INFO {
public:
    unsigned char list_no;
    unsigned char print_alpha;
    unsigned char pad[2];
    short print_pos_x;
    short print_pos_y;
    unsigned int print_pos_z;
    unsigned int print_flag;
    tagMOJIDATAINFO *pMess;
    tagMOJIDATAINFO *pMess_link;
};

class tagMESS_TEX_INFO {
public:
    classTEX_HANDLE *(mpMess_tex_handle[4]);
    short mFont_width;
    short mFont_height;
    unsigned int mChar_num_per_width;
    unsigned int mChar_num_per_height;
    unsigned int mChar_num_per_page;
    unsigned int mOverlay_num;
};

class classMESSDATA {
public:
    tagMOJIDATAINFO *mpMes_data;
    tagMOJIDATAINFO *mppMess_list;
    unsigned int mMess_num;
    unsigned int mData_size;
    tagMESS_TEX_INFO mTex_info;
};

class MESS_SEL_INFO {
public:
    unsigned char kind;
    unsigned char length;
    unsigned short bgcolor;
    short pos_x;
    short pos_y;
    short end_x;
    short end_y;
    short mess_no;
    unsigned short pad;
};

class classMESSAGE {
public:
    classANM_SPR *mpAnm_spr;
    QWORD *mpPacket;
    classTEX_HANDLE *(mpMess_tex_handle[4]);
    FONT_PRIM_INFO mFont_prim_info[680];
    MESS_INFO mQueue_ring_buff[16];
    PRINT_INFO mPrint_buff[128];
    MESS_INFO mMess_info_old;
    FONT_PRIM_INFO *mpFont_prim_info;
    classMESSDATA mData[10];
    MESS_INFO *mpQueue_top;
    MESS_INFO *mpQueue_end;
    FONT_PRIM_INFO *mpCenter_stt_prim;
    tagMOJIDATAINFO *mpNow_mess_data;
    MESS_SEL_INFO mSel_info[8];
    unsigned char mCurrent_list_no;
    unsigned char mMess_rno_0;
    unsigned char mMess_rno_1;
    unsigned char mDef_disp_alpha;
    unsigned char mDisp_alpha;
    unsigned char mDef_status;
    unsigned char mStatus;
    unsigned char mSelect_kind;
    unsigned char mSelect_num;
    unsigned char mNow_select_no;
    unsigned char mSelect_bg_cnt;
    unsigned char mFade_in_out_flag;
    unsigned char mWin_disp_flag;
    unsigned char _pad1_1[1];
    unsigned short mSelect_bg_color;
    unsigned short mDef_select_bg_color;
    short mSelResult;
    short mSelResult_keep;
    short mQueue_num;
    short mFont_prim_info_num;
    short mDef_line_center;
    short mDef_line_span;
    short mDef_letter_span[2];
    short mLine_center;
    short mLine_span;
    short mLine_num;
    short mLetter_span[2];
    short mDef_font_pos_x;
    short mDef_font_pos_y;
    short mFont_pos_x;
    short mFont_pos_y;
    short mDef_disp_speed;
    short mDisp_speed;
    short mDef_font_zoom_x;
    short mDef_font_zoom_y;
    short mFont_zoom_x;
    short mFont_zoom_y;
    short mMess_pos_x_min;
    short mMess_pos_x_max;
    short mMess_pos_y_min;
    short mMess_pos_y_max;
    short mSel_cancel_mess_no;
    short mCenter_ofs_x;
    short mCenter_ofs_y;
    short mMess_center_x;
    short mMess_center_y;
    short mMess_ofs_x;
    short mMess_ofs_y;
    unsigned short mDef_command_flag;
    unsigned short mCommand_flag;
    unsigned char _pad2_2[2];
    int mDef_font_style;
    int mFont_style;
    int mMess_timer;
    int mPushkey_timer;
    unsigned int mWait_key;
    unsigned int mWait_key_com;
    short mPrint_pos_x;
    short mPrint_pos_y;
    unsigned short mPrint_data_num;
    short mRuby_back_pos_x;
    short mRuby_back_pos_y;
    short mRuby_back_font_zoom_x;
    short mRuby_back_font_zoom_y;
    short mRuby_count;
    short mFade_timer;
    short mDef_fade_timer;
    short mWindow_rno;
    short mWindow_x_min;
    short mWindow_y_min;
    short mWindow_x_max;
    short mWindow_y_max;
    short mPrint_connect_x;
    short mPrint_connect_y;
    short mPrint_sub_pos_x_min;
    short mPrint_sub_pos_x_max;
    short mPrint_sub_pos_y_min;
    short mPrint_sub_pos_y_max;
    unsigned char _pad3_2[2];

    int queue_move(void);
};

extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004ea170;
extern unsigned int DAT_004ea184;
extern unsigned int DAT_004ea188;
extern unsigned int DAT_004ea18c;
extern unsigned int DAT_004ea190;
extern unsigned int DAT_004ea194;
extern unsigned int DAT_004bd310;
extern unsigned int DAT_004bd318;
extern unsigned int DAT_004bd31c;
extern unsigned char DAT_00551407;

extern "C" void mess_stream_stop(void);
extern "C" void FUN_00125ba0(void *, void *, unsigned int);
extern "C" void default_data_init(classMESSAGE *);
extern "C" tagMOJIDATAINFO * command_check(classMESSAGE *, tagMOJIDATAINFO *, unsigned char);
extern "C" tagMOJIDATAINFO * font_prim_move_sub(classMESSAGE *, tagMOJIDATAINFO *, unsigned char);
extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);
extern "C" int mess_se_call(unsigned short);
extern "C" int set(classMESSAGE *, short, unsigned char, unsigned int);
extern "C" unsigned char mes_select_sub(classMESSAGE *, unsigned char, unsigned int);
extern "C" void selcursor_disp(classMESSAGE *, unsigned char);
extern "C" int disp(classMESSAGE *);
extern "C" int window_use_check(classMESSAGE *, tagMOJIDATAINFO *);

#define FLAG_SET(f) { DAT_004ea190 |= (f); DAT_004ea184 |= (f); }
#define FLAG_CLR(f) { DAT_004ea190 &= ~(f); DAT_004ea184 = DAT_004ea188 | DAT_004ea18c | DAT_004ea190 | DAT_004ea194; }

static inline tagMOJIDATAINFO * mess_move(classMESSAGE * self, tagMOJIDATAINFO * pData, unsigned char list_no)
{
    int flag;

    if (pData) {
        if (pData->mFlag & 4) {
            self->mMess_timer = -1;
            flag = 0;
            pData = command_check(self, pData, list_no);
            if (self->mMess_timer == -1) {
                flag = 1;
            }
        } else {
            flag = 1;
        }
        if (flag) {
            pData = font_prim_move_sub(self, pData, list_no);
        }
    }
    return pData;
}

#define MESS_STEP() mpNow_mess_data = mess_move(this, mpNow_mess_data, mpQueue_top->list_no)

#define MESS_INIT()                                                     \
    mFont_pos_x = mDef_font_pos_x;                                      \
    mFont_pos_y = mDef_font_pos_y;                                      \
    mFont_prim_info_num = 0;                                            \
    mpCenter_stt_prim = 0;                                              \
    mDisp_alpha = mDef_disp_alpha;                                      \
    mMess_ofs_x = 0;                                                    \
    mMess_ofs_y = 0;                                                    \
    mMess_center_x = (mMess_pos_x_min + mMess_pos_x_max) >> 1;          \
    mMess_center_y = (mMess_pos_y_min + mMess_pos_y_max) >> 1;          \
    mCenter_ofs_x = 0;                                                  \
    mCenter_ofs_y = 0;                                                  \
    mLine_num = 0;                                                      \
    mFade_in_out_flag = 0;                                              \
    mSelResult = -1;                                                    \
    mMess_rno_0 = 3;                                                    \
    mMess_rno_1 = 0;                                                    \
    mStatus &= ~2

#define PUSHKEY_DISP()                                                  \
    mPushkey_timer++;                                                   \
    mPushkey_timer &= 0x1f;                                             \
    if (mPushkey_timer & 0x10) {                                        \
        spr_gp_disp(mpAnm_spr, 8, 68, 256, 428, 0xfffffc, 4, 0x80101020, 256, 256, 0); \
    }

#define FADE_OUT_START()                                                \
    mMess_rno_1 = 2;                                                    \
    mFade_in_out_flag = 1;                                              \
    mFade_timer = mDef_fade_timer

static inline void window_disp(classMESSAGE * self, short w, short h, unsigned short x, unsigned short y)
{
    if (w > 0 && h > 0) {
        spr_gp_disp(self->mpAnm_spr, 0, 72, x - 4, y - 52, 0xfffffa, 4, 0x80a0a0a0, 244, 272, 0);
        spr_gp_disp(self->mpAnm_spr, 0, 8, x - 8, y - 56, 0xfffffa, 4, 0x20101010, 244, 272, 0);
    }
}

static inline void def_set(classMESSAGE * self, tagMOJIDATAINFO * pData)
{
    self->mDisp_speed = self->mDef_disp_speed;
    self->mLine_center = self->mDef_line_center;
    self->mFont_style = self->mDef_font_style;
    self->mLetter_span[0] = self->mDef_letter_span[0];
    self->mLetter_span[1] = self->mDef_letter_span[1];
    self->mLine_span = self->mDef_line_span;
    self->mFont_zoom_x = self->mDef_font_zoom_x;
    self->mFont_zoom_y = self->mDef_font_zoom_y;
    self->mCommand_flag = self->mDef_command_flag;
    self->mpNow_mess_data = pData;
}

static inline void sel_result_set(classMESSAGE * self, short res)
{
    self->mSelResult = res;
    if (res >= 0) {
        self->mSelResult_keep = res;
    }
}

static inline unsigned int trg_check(unsigned int key)
{
    return key & DAT_004bd318;
}

int classMESSAGE::queue_move(void)
{
    unsigned int sel_trg;
    int tmp_cnt;
    unsigned char win_disp_old;
    short win_x_min;
    short win_y_min;
    short win_x_max;
    short win_y_max;

    if (!(DAT_004ea170 & 0x100000)) {
        if (mFade_in_out_flag == 2) {
            if (mFade_timer < mDef_fade_timer) {
                mFade_timer++;
            }
        } else if (mFade_in_out_flag == 1) {
            if (mFade_timer > 0) {
                mFade_timer--;
            }
        }
        switch (mMess_rno_0) {
        case 6:
            if (!(mpQueue_top->flag & 0x10)) {
                mess_stream_stop();
            }
            FUN_00125ba0(&mMess_info_old, mpQueue_top, 8);
            if (mQueue_num > 0) {
                mQueue_num--;
                mpQueue_top->flag = 0;
                mpQueue_top++;
                if (mpQueue_top >= &mQueue_ring_buff[16]) {
                    mpQueue_top -= 16;
                }
            }
            if (mQueue_num > 0) {
                mMess_rno_0 = 0;
                mMess_rno_1 = 0;
            } else {
                DAT_004ea16c &= ~0x80000;
                FLAG_CLR(0xffe98000);
                mCommand_flag &= ~0x100;
                mStatus &= ~1;
                mStatus &= ~0x40;
                mMess_rno_0 = 0;
                mMess_rno_1 = 0;
                mWindow_x_min = 512;
                mWindow_x_max = 0;
                mWindow_y_min = 448;
                mWindow_y_max = 0;
                goto queue_end;
            }
        case 0:
            if (mQueue_num != 0) {
                default_data_init(this);
                DAT_004ea16c |= 0x80000;
                mStatus |= 1;
                mStatus |= 8;
                mMess_rno_0 = 1;
                mMess_rno_1 = 0;
            } else {
                mStatus |= 2;
                break;
            }
        case 1:
            MESS_INIT();
            def_set(this, mpQueue_top->pMess);
            goto mess_main;
        case 2:
            MESS_INIT();
        case 3:
        mess_main:
            if (mStatus & 8) {
                mStatus &= ~8;
            } else if (!(mCommand_flag & 4) && (DAT_004bd318 & 0x200001)) {
                mCommand_flag |= 2;
            }
            if (mCommand_flag & 2) {
                while (mpNow_mess_data && mMess_rno_0 == 3) {
                    MESS_STEP();
                }
                if (mMess_rno_0 == 3) {
                    mMess_rno_0 = 6;
                    mMess_rno_1 = 0;
                }
            } else if (mDisp_speed == 0) {
                mMess_timer = 0;
                while (mDisp_speed == 0 && mMess_rno_0 == 3) {
                    MESS_STEP();
                    if (!mpNow_mess_data) {
                        mMess_rno_0 = 6;
                        mMess_rno_1 = 0;
                        break;
                    }
                }
            } else if (mCommand_flag & 0x80) {
                while (mCommand_flag & 0x80) {
                    MESS_STEP();
                }
            } else {
                if (--mMess_timer < 0) {
                    if (mpNow_mess_data) {
                        mMess_timer = mDisp_speed;
                        if (!(mpNow_mess_data->mFlag & 6)) {
                            mMess_timer <<= 1;
                        }
                        MESS_STEP();
                    } else {
                        mMess_timer = 0;
                    }
                    if (!mpNow_mess_data) {
                        mMess_rno_0 = 6;
                        mMess_rno_1 = 0;
                    }
                }
            }
            if (mCommand_flag & 0x20) {
                FLAG_SET(0xffe98000);
            } else {
                FLAG_CLR(0xffe98000);
            }
            if (mCommand_flag & 0x40) {
                FLAG_SET(0x88000000);
            } else {
                FLAG_CLR(0x88000000);
            }
            break;
        case 7:
            switch (mMess_rno_1) {
            case 0:
                mMess_rno_1 = 1;
                mFade_in_out_flag = 1;
                mFade_timer = mDef_fade_timer;
            case 1:
                if (mFade_timer <= 0) {
                    mMess_rno_0 = 2;
                    mMess_rno_1 = 0;
                }
                break;
            }
            break;
        case 5:
            switch (mMess_rno_1) {
            case 0:
                mMess_rno_1 = 1;
                break;
            case 1:
                if (!(mStatus & 0x10) && mWait_key) {
                    PUSHKEY_DISP();
                }
                if (mWait_key == 0) {
                    if (mWait_key_com & 0x200001) {
                        FADE_OUT_START();
                    }
                } else if (!(mCommand_flag & 4) && trg_check(mWait_key | mWait_key_com)) {
                    mess_se_call(0);
                    FADE_OUT_START();
                }
                break;
            case 2:
                if (mFade_timer <= 0) {
                    if (!mpNow_mess_data) {
                        mMess_rno_0 = 6;
                        mMess_rno_1 = 0;
                    } else {
                        mMess_rno_0 = 3;
                        mMess_rno_1 = 0;
                    }
                }
                break;
            }
            break;
        case 4:
            switch (mMess_rno_1) {
            case 0:
                if (!(mCommand_flag & 0x404) && (DAT_004bd318 & 0x200001)) {
                    mess_se_call(0);
                    mMess_timer = -1;
                } else {
                    mMess_timer--;
                }
                if (mMess_timer < 0) {
                    mCommand_flag &= ~0x400;
                    if (!mpNow_mess_data) {
                        mFade_in_out_flag = 1;
                        mFade_timer = mDef_fade_timer;
                    } else {
                        mMess_rno_0 = 3;
                        mMess_rno_1 = 0;
                    }
                }
                break;
            case 1:
                if (mFade_timer <= 0) {
                    mMess_rno_0 = 6;
                    mMess_rno_1 = 0;
                }
                break;
            }
            break;
        case 8:
            switch (mMess_rno_1) {
            case 0:
                mMess_rno_1 = 1;
                break;
            case 1:
                if (!(mStatus & 0x10)) {
                    PUSHKEY_DISP();
                }
                if (DAT_004bd318 & 0x200001) {
                    mess_se_call(0);
                    FADE_OUT_START();
                }
                break;
            case 2:
                if (mFade_timer > 0) {
                    mFade_timer--;
                } else {
                    mMess_rno_0 = 2;
                    mMess_rno_1 = 0;
                }
                break;
            }
            break;
        case 9:
            if (DAT_004bd310 == 0) {
                mMess_rno_0 = 10;
            }
        case 10:
            if (mMess_rno_0 == 9) {
                sel_trg = DAT_004bd318;
            } else {
                sel_trg = DAT_004bd31c;
            }
            if (DAT_004bd318 & 0x200001) {
                mess_se_call(0);
            decide:
                sel_result_set(this, mSel_info[mNow_select_no].mess_no);
                if (mSelect_kind == 0) {
                    if (set(this, mSelResult, mCurrent_list_no, 0) == -1) {
                        mMess_rno_0 = 6;
                        mMess_rno_1 = 0;
                    }
                } else {
                    mMess_rno_0 = 6;
                    mMess_rno_1 = 0;
                }
            } else if ((DAT_004bd318 & 2) && (mCommand_flag & 0x10)) {
                mess_se_call(1);
                if (mSel_info[mNow_select_no].mess_no == mSel_cancel_mess_no) {
                    goto decide;
                }
                for (tmp_cnt = 0; tmp_cnt < mSelect_num; tmp_cnt++) {
                    if (mSel_info[tmp_cnt].mess_no == mSel_cancel_mess_no) {
                        mNow_select_no = tmp_cnt;
                    }
                }
            } else {
                mNow_select_no = mes_select_sub(this, mNow_select_no, sel_trg);
            }
            selcursor_disp(this, mNow_select_no);
            break;
        case 11:
            set(this, mSelResult, mCurrent_list_no, 0);
            break;
        }
    }

    win_disp_old = mWin_disp_flag;
    mStatus &= ~0x40;
    mWin_disp_flag = 0;
    if (!(mStatus & 2) && (!(mCommand_flag & 0x200) || DAT_00551407)) {
        disp(this);
        if (mQueue_num > 0 && (mStatus & 4)) {
            if (mCommand_flag & 0x800) {
                win_x_min = mMess_pos_x_min - 32 + mMess_ofs_x;
                win_y_min = mMess_pos_y_min - 16 + mMess_ofs_y;
                win_x_max = mMess_pos_x_max + 32 + mMess_ofs_x;
                win_y_max = mMess_pos_y_max + 16 + mMess_ofs_y;
            } else {
                win_x_min = 16;
                win_y_min = mMess_pos_y_min - 16 + mMess_ofs_y + mCenter_ofs_y;
                win_x_max = 496;
                win_y_max = mDef_font_pos_y + (mDef_font_zoom_y * 20 >> 3) * 3 + mDef_line_span * 2;
            }
            if (win_x_max - win_x_min >= 0 && win_y_max - win_y_min >= 0) {
                if (mWindow_x_min < mWindow_x_max) {
                    mWindow_x_min = win_x_min;
                    mWindow_x_max = win_x_max;
                } else {
                    if (win_x_min < mWindow_x_min) {
                        mWindow_x_min = win_x_min;
                    }
                    if (mWindow_x_max < win_x_max) {
                        mWindow_x_max = win_x_max;
                    }
                }
                if (mWindow_y_min < mWindow_y_max) {
                    mWindow_y_min = win_y_min;
                    mWindow_y_max = win_y_max;
                } else {
                    if (win_y_min < mWindow_y_min) {
                        mWindow_y_min = win_y_min;
                    }
                    if (mWindow_y_max < win_y_max) {
                        mWindow_y_max = win_y_max;
                    }
                }
            }
            if (mWindow_x_max - mWindow_x_min > 0 && mWindow_y_max - mWindow_y_min > 0) {
                window_disp(this, mWindow_x_max - mWindow_x_min, mWindow_y_max - mWindow_y_min, mWindow_x_min, mWindow_y_min);
                mStatus |= 0x40;
                mWin_disp_flag = 1;
            }
        }
    }
    if (win_disp_old && !mWin_disp_flag) {
        mess_se_call(4);
    } else if (!win_disp_old && mWin_disp_flag) {
        mess_se_call(3);
    }

queue_end:
    if (mQueue_num != 0) {
        if (window_use_check(this, mpQueue_top->pMess) == 1) {
            mStatus |= 0x80;
        } else {
            mStatus &= ~0x80;
        }
    } else {
        mStatus &= ~0x80;
    }
    return mQueue_num;
}

#endif
