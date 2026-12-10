// Recovered from c_savedata.cpp: init at 0x2f2930, 184 bytes.
// classCONFIGDATA::init: 'case 1: default:' stops constant reuse in default

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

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
    unsigned int mMovie_2nd_flag[3];
    unsigned int mCredit_2nd_flag;
    unsigned int mSalvo_flg[8];
    unsigned int mSalvo_new[8];
    unsigned int reserve[91];
    void init();
};

extern "C" void *memset(void *, int, unsigned int);

void classCONFIGDATA::init()
{
    memset(this, 0, 0x800);
    mVersion = 1;
    mRegion = 3;
    switch (mRegion) {
    case 1:
    default:
        mLanguage = 1;
        mFreq_mode = 1;
        mAge_limit = 80;
        mMess_type = 0;
        mCut_limit = 1;
        break;
    case 2:
        mLanguage = 2;
        mFreq_mode = 1;
        mAge_limit = 80;
        mMess_type = 1;
        mCut_limit = 0;
        break;
    case 3:
        mLanguage = 2;
        mFreq_mode = 2;
        mAge_limit = 80;
        mMess_type = 0;
        mCut_limit = 0;
        break;
    }
}

#endif
