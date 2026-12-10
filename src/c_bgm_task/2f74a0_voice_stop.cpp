// Recovered from c_bgm_task.cpp: voice_stop at 0x2f74a0, 232 bytes.
// exact; play_end member inline

#ifndef RECOVERED_VOICE_STOP_CPP
#define RECOVERED_VOICE_STOP_CPP

// classBGM_TASK::voice_stop (0x2f74a0): ends the two voice streams
// (slots 1 and 2) that are still playing.

class CMS_BGM_STREAM;

class classBGM_TASK {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char mCnt0;
    unsigned char mCnt1;
    unsigned char mCnt2;
    unsigned char mCnt3;
    CMS_BGM_STREAM *mBgm_handle[4];
    short mBgm_file_id[4];
    unsigned short mVolume[4];
    unsigned short mVolume_old[4];
    unsigned char mStatus[4];
    unsigned char mRno[4];
    unsigned char mAttr[4];
    unsigned short mCnt[4];
    short mVoice_ID[4];
    float mTimer[4];

    void voice_stop();

    void play_end(unsigned int no, float time)
    {
        if (mAttr[no] & 2) {
            mStatus[no] = 3;
            mAttr[no] &= ~4;
            mAttr[no] |= 0x10;
            mRno[no] = 0;
            mTimer[no] = 0.0f;
            if (mAttr[no] & 4)
                mTimer[no] = time;
        } else {
            mStatus[no] = 0;
        }
    }
};

void classBGM_TASK::voice_stop()
{
    if (mVoice_ID[1] >= 0) {
        play_end(1, 0.0f);
        mVoice_ID[1] = -1;
    }
    if (mVoice_ID[2] >= 0) {
        play_end(2, 0.0f);
        mVoice_ID[2] = -1;
    }
}

#endif
