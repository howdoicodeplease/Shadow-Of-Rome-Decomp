// Recovered from c_omake_task.cpp: trans_game at 0x3f8960, 2048 bytes.
// fable2 clean C

// Recovered from c_omake_task.cpp: trans_game at 0x3f8960, 2048 bytes.
// classOMAKE_TASK::trans_game: draws a mini game page of the extras menu:
// the yes/no plate placed for the text language, and the best score of the
// game (a number, a time, or for the chariot game a time and a count).

#ifndef RECOVERED_TRANS_GAME_CPP
#define RECOVERED_TRANS_GAME_CPP

class classANM_SPR {
public:
    int mDummy;
};
class classMESSAGE;

class _RANK_DAT {
public:
    int mCheer_point;
    unsigned char mCheer_rank;
    unsigned char mClear;
    unsigned char pad[2];
};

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
    unsigned char mCut_limit;
    unsigned char mLock_type;
    unsigned char mTutorial;
    unsigned char mShortcut;
    int pad32_0;
    unsigned int mCheat_flag[2];
    _RANK_DAT mRank_data[4][48];
    int mSalvo_chain_max;
    unsigned int mCheat_use_flag[2];
    unsigned int mSurvival_score;
    int mEscape_score;
    int mDuck_score;
    int mMaze_score;
    int mChariot_kakasi_score;
    int mChariot_time_score;
};

class classOMAKE_TASK {
public:
    unsigned char _pad_0[8];
    classANM_SPR mSpr;              // +0x8
    unsigned char _pad_c[0xfb8 - 0xc];
    classANM_SPR *mpSpr;            // +0xfb8
    signed char mSelect;            // +0xfbc
    unsigned char _pad_fbd[0xfc7 - 0xfbd];
    unsigned char mYes_no;          // +0xfc7
    void trans_game(void);
};

extern classCONFIGDATA Configdata;
extern short DAT_00494c50[5][6];
extern short DAT_00494c90[5][6];
extern short DAT_00494cd0[5][6];
extern short DAT_00494d10[5][6];
extern char Message[];

extern "C" short mess_print(classMESSAGE *, unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);
extern "C" short Num_print(int, short, short, unsigned int, unsigned int, unsigned char);

#define MESS_FLAG (Configdata.mMess_type ? 3 : 0)
#define COL(a, b) (Configdata.mLanguage != 1 ? b : a)

static inline int lang_get(void)
{
    return Configdata.mLanguage == 2 ? 1 : Configdata.mLanguage;
}

static inline unsigned char mess_lang(void)
{
    return Configdata.mMess_type == 0 ? lang_get() : 2;
}

static inline short kakasi_y(short y, signed char lang)
{
    if (lang == 1 || lang == 2 || lang == 3) {
        return y - 76;
    }
    return y - 60;
}

void classOMAKE_TASK::trans_game(void)
{
    unsigned int score;
    signed char game;
    signed char lang;
    short sx;
    short sy;
    short x;
    short y;
    short no;
    short w;
    short px;
    short py;
    unsigned int min;
    unsigned int sec;
    unsigned int col;

    game = mSelect - 1;
    switch (mess_lang()) {
    case 4:
        lang = 1;
        break;
    case 5:
        lang = 2;
        break;
    case 6:
        lang = 3;
        break;
    case 7:
        lang = 4;
        break;
    case 8:
        lang = 5;
        break;
    default:
        lang = 0;
        break;
    }
    if (mYes_no == 0) {
        sx = DAT_00494c50[game][lang];
        sy = DAT_00494c90[game][lang];
        no = 7;
    } else {
        sx = DAT_00494cd0[game][lang];
        sy = DAT_00494d10[game][lang];
        no = 8;
    }
    spr_gp_disp(mpSpr, no, 140, sx, sy, 0xfffff6, 3, 0x80808080, 256, 256, 0);
    switch (game) {
    case 0:
        score = Configdata.mSurvival_score;
        x = 256;
        y = 372;
        no = 705;
        break;
    case 1:
        score = Configdata.mEscape_score;
        x = 256;
        y = 372;
        break;
    case 2:
        score = Configdata.mDuck_score;
        x = 256;
        y = 372;
        no = 708;
        break;
    case 3:
        score = Configdata.mMaze_score;
        x = 256;
        y = 372;
        break;
    case 4:
        score = Configdata.mChariot_time_score;
        x = 336;
        y = 372;
        no = 710;
        break;
    }
    if (score) {
        switch (game) {
        case 0:
        case 2:
            col = COL(136, 153) | 0x2002000;
            mess_print((classMESSAGE *)Message, no, MESS_FLAG, x, y, col, 0xfffff6, 80);
            if (score >= 10000) {
                w = 51;
            } else if (score >= 1000) {
                w = 40;
            } else if (score >= 100) {
                w = 29;
            } else if (score >= 10) {
                w = 18;
            } else {
                w = 7;
            }
            if (game == 0) {
                Num_print(score, x - w, y + 12, 0x20ea, 0xfffff6, 80);
                col = COL(136, 153) | 0x2000;
                mess_print((classMESSAGE *)Message, no + 1, MESS_FLAG, x + 10, y + 20, col, 0xfffff6, 80);
            } else {
                Num_print(score, x - w + 12, y + 12, 0x20ea, 0xfffff6, 80);
            }
            break;
        case 4:
            col = COL(136, 153) | 0x2002000;
            w = kakasi_y(y, lang);
            mess_print((classMESSAGE *)Message, no, MESS_FLAG, x, w, col, 0xfffff6, 80);
            px = x - 29;
            py = y - 48;
            mess_print((classMESSAGE *)Message, 654, MESS_FLAG, px + 26, py - 1, 0x20ea, 0xfffff6, 80);
            Num_print(Configdata.mChariot_kakasi_score, px, py, 0x1220ea, 0xfffff6, 80);
            Num_print(80, px + 35, py, 0x1220ea, 0xfffff6, 80);
        case 1:
        case 3:
            col = COL(136, 153) | 0x2002000;
            mess_print((classMESSAGE *)Message, 707, MESS_FLAG, x, y, col, 0xfffff6, 80);
            if (score >= 216000) {
                min = 59;
                sec = 59;
            } else {
                min = score / 3600 % 60;
                sec = score / 60 % 60;
            }
            px = x - 29;
            py = y + 12;
            mess_print((classMESSAGE *)Message, 653, MESS_FLAG, px + 26, py - 4, 0x20ea, 0xfffff6, 80);
            Num_print(min, px, py, 0x1220ea, 0xfffff6, 80);
            Num_print(sec, px + 35, py, 0x1220ea, 0xfffff6, 80);
            break;
        }
    }
    spr_gp_disp(&mSpr, 0, 140, 256, 256, 0xfffff5, 3, 0x80808080, 256, 256, 0);
}

#endif
