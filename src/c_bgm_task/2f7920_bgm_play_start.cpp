// Recovered from c_bgm_task.cpp: bgm_play_start at 0x2f7920, 468 bytes.
// big10 clean C

// Recovered from c_bgm_task.cpp: bgm_play_start at 0x2f7920, 468 bytes.

#ifndef RECOVERED_BGM_PLAY_START_CPP
#define RECOVERED_BGM_PLAY_START_CPP

struct BGM_STREAM {
    unsigned char pad[64];
};

class classBGM_TASK {
public:
    unsigned char _pad_0[0x18];
    short mId[4];                   // +0x18
    unsigned short mVol[4];         // +0x20
    unsigned char _pad_28[8];
    unsigned char mMode[4];         // +0x30
    unsigned char mStep[4];         // +0x34
    unsigned char mAttr[4];         // +0x38
    unsigned char _pad_3c[0x10];
    float mFade[4];                 // +0x4c
    BGM_STREAM mStream[4];          // +0x5c
    void bgm_play_start(unsigned char str_no, unsigned char att, unsigned short id, float fade_time, unsigned short vol, char *fname);
};

extern char DAT_004a0bc0[];

extern "C" void FUN_00127870(BGM_STREAM *, char *);
extern "C" void FUN_00127468(BGM_STREAM *, char *);

void classBGM_TASK::bgm_play_start(unsigned char str_no, unsigned char att, unsigned short id, float fade_time, unsigned short vol, char *fname)
{
    mVol[str_no] = vol;
    if (!(mAttr[str_no] & 2)) {
        mId[str_no] = id;
        mVol[str_no] = vol;
        mMode[str_no] = 1;
        mStep[str_no] = 0;
        mFade[str_no] = (unsigned int)(60.0f * fade_time);
        mAttr[str_no] = att;
        if (att & 0x20) {
            FUN_00127870(&mStream[str_no], DAT_004a0bc0);
            FUN_00127468(&mStream[str_no], fname);
        }
    } else if (mAttr[str_no] & 4) {
        if (id == mId[str_no]) {
            mVol[str_no] = vol;
            mAttr[str_no] &= ~4;
            mFade[str_no] = (unsigned int)(60.0f * fade_time);
            mAttr[str_no] |= att;
        }
    }
}

#endif
