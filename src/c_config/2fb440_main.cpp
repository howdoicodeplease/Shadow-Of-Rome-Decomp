// Recovered from c_config.cpp: main at 0x2fb440, 3600 bytes.
// Fable clean C

#ifndef RECOVERED_MAIN_CPP
#define RECOVERED_MAIN_CPP

// classCONFIG::main at 0x2fb440 (c_config.cpp)

class classANM_SPR;
class classFADE_TASK;
class classSNDDRV;
class classBGM_TASK;
class classPAD;
class classVIB;

struct LOCK_BITS {
    unsigned char b0 : 1;
    unsigned char b1 : 1;
    unsigned char b2 : 1;
    unsigned char rest : 5;
};

struct CAM_BITS {
    unsigned char b0 : 1;
    unsigned char b1 : 1;
    unsigned char rest : 6;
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
};

class _CONFIG_MENU_TBL {
public:
    signed char menu_id;
    signed char menu_type;
    short mess_id;
    short mess_id2;
    unsigned char _pad1_2[2];
    _CONFIG_MENU_TBL *pTbl;
};

class classCONFIG {
public:
    int main(void);
    int select_category(void);
    int select_id(void);
    int age_limit(void);
    int blood_type(void);
    int operation(unsigned char);
    int scrpos(void);
    int bright(void);
    int mess_lang(void);
    void restore(void);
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
    signed char mDisp_user_ofs_x_back;
    signed char mDisp_user_ofs_y_back;
    signed char mTmp_user_ofs_x;
    signed char mTmp_user_ofs_y;
    unsigned char mMess_type_back;
    unsigned char mCaption_back;
    unsigned char mAudio_back;
    unsigned char mBgm_volume_back;
    unsigned char mSe_volume_back;
    unsigned char mVoice_volume_back;
    unsigned char mVibration_back;
    unsigned char mCam_type_back;
    unsigned char mAge_limit_back;
    unsigned char mDifficulty_back;
    unsigned char mLock_type_back;
    unsigned char mTutorial_back;
};

class classPAD {
public:
    int input_data(int now_num, unsigned int up_key, unsigned int down_key,
                   int num_max, int num_min, int add_num,
                   unsigned char flag, unsigned int pad_id);
};

extern classCONFIGDATA Configdata;
extern classPAD Pad;
extern unsigned int DAT_004bd318;
extern unsigned int DAT_004bd310;
extern unsigned int DAT_004bd31c;
extern unsigned char DAT_004be304;
extern unsigned char DAT_004668c0[];
extern char Fade[];
extern char Snddrv[];
extern char Bgm[];
extern char Vib[] __attribute__((section(".sdata")));

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv,
             unsigned int flg, signed char Par0, unsigned char Par1);
extern "C" int fade_in(classFADE_TASK *, unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
extern "C" int fade_out(classFADE_TASK *, unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
extern "C" unsigned int fade_check(classFADE_TASK *);
extern "C" void config_update(classCONFIGDATA *);
extern "C" void config_reset(classCONFIGDATA *);
extern "C" signed char set_common_vib(void *, unsigned char, unsigned char, signed char);
extern "C" void set_outputmode(classSNDDRV *, unsigned int);
extern "C" void set_mastervol(classSNDDRV *, int, int, int);
extern "C" void set_bgm_audio_mode(classBGM_TASK *, unsigned short);
extern "C" void set_bgm_volume(classBGM_TASK *, unsigned char);

#define FADE ((classFADE_TASK *)Fade)

inline int classCONFIG::select_id(void)
{
    int ret;
    signed char sel;

    ret = 0;
    if (DAT_004bd318 & 0x30) {
        sel = Pad.input_data(mSel_id, 16, 32, mId_num - 1, 0, 1, 0, 0);
        if (mSel_id != sel) {
            se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
            mSel_id = sel;
        }
    } else if (DAT_004bd318 & 1) {
        ret = 1;
    } else if (DAT_004bd318 & 2) {
        ret = 2;
    }
    return ret;
}

int classCONFIG::main(void)
{
    int ret;
    int ret0;
    signed char sel;
    _CONFIG_MENU_TBL *pTbl;
    unsigned char f;
    unsigned char old;

    ret = 0;
    switch (mSub_rno1) {
    case 0:
        switch (mSub_rno2) {
        case 0:
            mSub_rno2++;
            mDisp_user_ofs_x_back = Configdata.mDisp_user_ofs_x;
            mDisp_user_ofs_y_back = Configdata.mDisp_user_ofs_y;
            mMess_type_back = Configdata.mMess_type;
            mCaption_back = Configdata.mCaption;
            mAudio_back = Configdata.mAudio;
            mBgm_volume_back = Configdata.mBgm_volume;
            mSe_volume_back = Configdata.mSe_volume;
            mVoice_volume_back = Configdata.mVoice_volume;
            mVibration_back = Configdata.mVibration;
            mCam_type_back = Configdata.mCam_type;
            mAge_limit_back = Configdata.mAge_limit;
            mDifficulty_back = DAT_004be304;
            mLock_type_back = Configdata.mLock_type;
            mTutorial_back = Configdata.mTutorial;
            mTrans_flag = 1;
            fade_in(FADE, 10, 0, 0, 255, 0xfffffd);
            se_call(0x7000400, (unsigned int)this, 0, 0, 0, 0);
            break;
        case 1:
            if (!fade_check(FADE)) {
                mSub_rno1++;
                mSub_rno2 = 0;
            }
            break;
        }
        break;
    case 1:
        ret0 = select_category();
        if (ret0 == 2) {
            mTrans_flag = 1;
            mSub_rno1 = 3;
            mSub_rno2 = 0;
        } else if (ret0 == 1) {
            mTrans_flag = 1;
            mSub_rno1 = 2;
            mSub_rno2 = 0;
            mSel_id = 0;
            mBeep_trg = 0;
            se_call(0x4000400, (unsigned int)this, 0, 0, 0, 0);
        } else if (ret0 == 3) {
            mTrans_flag = 1;
            mSub_rno1 = 4;
            mSub_rno2 = 0;
            se_call(0x4000400, (unsigned int)this, 0, 0, 0, 0);
        }
        break;
    case 2:
        switch (mSub_rno2) {
        case 0:
            ret0 = select_id();
            if (ret0 == 2) {
                mTrans_flag = 1;
                mSub_rno1 = 1;
                mSub_rno2 = 0;
                se_call(0x6000400, (unsigned int)this, 0, 0, 0, 0);
                break;
            }
            switch (mpCategory_tbl[mSel_id].menu_id) {
            case 0:
                if (DAT_004bd318 & 0xc) {
                    se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
                    Configdata.mCaption = Configdata.mCaption != 1;
                }
                break;
            case 13:
                if (DAT_004bd318 & 0xc) {
                    se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
                    Configdata.mTutorial = Configdata.mTutorial != 1;
                }
                break;
            case 5:
                if (DAT_004bd318 & 0xc) {
                    se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
                    Configdata.mVibration = Configdata.mVibration != 1;
                    config_update(&Configdata);
                    if (Configdata.mVibration == 1)
                        set_common_vib(Vib, 0, 0, 7);
                }
                break;
            case 19:
                if (DAT_004bd318 & 0xc) {
                    se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
                    Configdata.mLock_type = (Configdata.mLock_type & ~1) | ((Configdata.mLock_type & 1) == 0);
                }
                break;
            case 20:
                if (DAT_004bd318 & 0xc) {
                    f = (Configdata.mLock_type & 2) >> 1;
                    se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
                    Configdata.mLock_type = (Configdata.mLock_type & ~2) | ((f == 0) << 1);
                }
                break;
            case 4:
                mess_lang();
                break;
            case 1:
                if (DAT_004bd318 & 0xc) {
                    se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
                    Configdata.mAudio = Pad.input_data(Configdata.mAudio, 4, 8, 2, 0, 1, 0, 0);
                    set_outputmode((classSNDDRV *)Snddrv, Configdata.mAudio);
                    set_bgm_audio_mode((classBGM_TASK *)Bgm, Configdata.mAudio);
                }
                break;
            case 17:
                if (DAT_004bd318 & 0xc) {
                    se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
                    Configdata.mCam_type = (Configdata.mCam_type & 0xfd) | (((unsigned char)((Configdata.mCam_type & 2) >> 1) == 0) << 1);
                }
                break;
            case 18:
                if (DAT_004bd318 & 0xc) {
                    se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
                    Configdata.mCam_type = (Configdata.mCam_type & 0xfe) | ((Configdata.mCam_type & 1) == 0);
                }
                break;
            case 2:
                if (!(DAT_004bd310 & 0xc))
                    mBeep_trg = 0;
                if (DAT_004bd31c & 0xc) {
                    old = Configdata.mBgm_volume;
                    Configdata.mBgm_volume = Pad.input_data(old, 4, 8, 10, 0, 1, 2, 0);
                    if (old != Configdata.mBgm_volume) {
                        mBeep_trg = 0;
                        se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
                        set_bgm_volume((classBGM_TASK *)Bgm, Configdata.mBgm_volume * 90 / 10);
                    } else {
                        if (!mBeep_trg)
                            se_call(0x5000400, (unsigned int)this, 0, 0, 0, 0);
                        mBeep_trg = 1;
                    }
                }
                break;
            case 3:
                if (!(DAT_004bd310 & 0xc))
                    mBeep_trg = 0;
                if (DAT_004bd31c & 0xc) {
                    old = Configdata.mSe_volume;
                    Configdata.mSe_volume = Pad.input_data(old, 4, 8, 10, 0, 1, 2, 0);
                    if (old != Configdata.mSe_volume) {
                        mBeep_trg = 0;
                        se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
                        set_mastervol((classSNDDRV *)Snddrv, DAT_004668c0[Configdata.mSe_volume], -1, -1);
                    } else {
                        if (!mBeep_trg)
                            se_call(0x5000400, (unsigned int)this, 0, 0, 0, 0);
                        mBeep_trg = 1;
                    }
                }
                break;
            case 10:
                age_limit();
                break;
            case 14:
                blood_type();
                break;
            case 21:
                if (DAT_004bd318 & 0xc) {
                    f = (Configdata.mLock_type & 4) >> 2;
                    se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
                    Configdata.mLock_type = (Configdata.mLock_type & ~4) | ((f == 0) << 2);
                }
                break;
            default:
                if (ret0 == 1) {
                    mSub_rno2 = 1;
                    se_call(0x4000400, (unsigned int)this, 0, 0, 0, 0);
                }
                break;
            }
            break;
        case 1:
            pTbl = mpCategory_tbl;
            pTbl += mSel_id;
            switch (pTbl->menu_id) {
            case 15:
                mTrans_flag = 3;
                se_call(0x4000400, (unsigned int)this, 0, 0, 0, 0);
                config_reset(&Configdata);
                mSub_rno1 = 1;
                mSub_rno2 = 0;
                mSub_rno3 = 0;
                break;
            case 8:
                ret0 = operation(pTbl->menu_type);
                if (ret0 == 2 || ret0 == 1) {
                    mSub_rno2 = 0;
                    mSub_rno3 = 0;
                }
                break;
            case 6:
                ret0 = bright();
                if (ret0 == 2 || ret0 == 1) {
                    mSub_rno2 = 0;
                    mSub_rno3 = 0;
                }
                break;
            case 7:
                ret0 = scrpos();
                if (ret0 == 2 || ret0 == 1) {
                    mSub_rno2 = 0;
                    mSub_rno3 = 0;
                }
                break;
            default:
                ret0 = select_id();
                if (ret0 == 2 || ret0 == 1) {
                    mSub_rno1 = 1;
                    mSub_rno2 = 0;
                    mSub_rno3 = 0;
                }
                break;
            }
            break;
        }
        break;
    case 3:
        switch (mSub_rno2) {
        case 0:
            mSub_rno2++;
            fade_out(FADE, 10, 0, 0, 255, 0xfffffd);
        case 1:
            if (fade_check(FADE))
                break;
            if (Configdata.mRegion != 1)
                restore();
            se_call(0x7000400, (unsigned int)this, 0, 0, 0, 0);
            fade_in(FADE, 10, 0, 0, 255, 0xfffffd);
            mSub_rno1 = 5;
            mSub_rno2 = 0;
            break;
        }
        break;
    case 4:
        switch (mSub_rno2) {
        case 0:
            mSub_rno2++;
            fade_out(FADE, 10, 0, 0, 255, 0xfffffd);
        case 1:
            if (fade_check(FADE))
                break;
            se_call(0x7000400, (unsigned int)this, 0, 0, 0, 0);
            fade_in(FADE, 10, 0, 0, 255, 0xfffffd);
            mSub_rno1 = 5;
            mSub_rno2 = 0;
            break;
        }
        break;
    case 5:
        ret = -1;
        break;
    }
    return ret;
}

#endif
