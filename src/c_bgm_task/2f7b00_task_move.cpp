// Recovered from c_bgm_task.cpp: task_move at 0x2f7b00, 996 bytes.
// clean C, rodata 0x4a0be0

// classBGM_TASK::task_move at 0x2f7b00 (c_bgm_task.cpp)
// Per-frame state machine of the four BGM streams: start, play with the
// requested volume, fade out and stop, fade out and pause, resume with a
// fade in, and wait for a stopped stream to go idle.

#ifndef RECOVERED_TASK_MOVE_CPP
#define RECOVERED_TASK_MOVE_CPP

struct CMS_BGM_STREAM {
    unsigned char _pad_0[10];
    unsigned char m10;          // +0xa
};

void Cms_BgmStartFileID(CMS_BGM_STREAM *, int, unsigned char, unsigned short);
void Cms_SetMode(CMS_BGM_STREAM *, unsigned short);
void Cms_SetStrVolume(CMS_BGM_STREAM *, unsigned short);
void Cms_SetFadeOut(CMS_BGM_STREAM *, float);
void Cms_SetFadeIn(CMS_BGM_STREAM *, float, unsigned short);
void Cms_Stop(CMS_BGM_STREAM *);
void Cms_Pause(CMS_BGM_STREAM *, int);

extern unsigned char DAT_00551408;

class classBGM_TASK {
public:
    unsigned char _pad_0[8];
    CMS_BGM_STREAM *mpStr[4];   // +0x8
    short mStr_no[4];           // +0x18
    unsigned short mVolume[4];  // +0x20
    unsigned short mNow_vol[4]; // +0x28
    unsigned char mState[4];    // +0x30
    unsigned char mStep[4];     // +0x34
    unsigned char mFlag[4];     // +0x38
    unsigned short mTimer[4];   // +0x3c
    unsigned char _pad_44[8];
    float mFade[4];             // +0x4c
    void task_move(void);
};

void classBGM_TASK::task_move(void)
{
    CMS_BGM_STREAM *str;
    int str_no;
    unsigned int volume;
    unsigned short audio = 0;

    for (str_no = 0; str_no < 4; str_no++) {
        str = mpStr[str_no];
        switch (mState[str_no]) {
        case 0:
            mFlag[str_no] = 0;
            mStr_no[str_no] = -1;
            break;
        case 1:
            if (!DAT_00551408) {
                audio = 0x8000;
            }
            if (!mStep[str_no]) {
                mStep[str_no]++;
                mFlag[str_no] |= 2;
                Cms_BgmStartFileID(str, mStr_no[str_no], 0, audio);
                if (mFlag[str_no] & 8) {
                    Cms_SetMode(str, 0x2000);
                }
                mNow_vol[str_no] = 0;
            } else if (str->m10) {
                mStep[str_no] = 0;
                mState[str_no] = 2;
            }
            break;
        case 2:
            if (str->m10) {
                volume = mVolume[str_no];
                if (volume != mNow_vol[str_no]) {
                    Cms_SetStrVolume(str, volume);
                    mNow_vol[str_no] = volume;
                }
                if (mFlag[str_no] & 4) {
                    mState[str_no] = 4;
                    mStep[str_no] = 0;
                }
                break;
            }
            goto stop;
        case 3:
            if (!mStep[str_no]) {
                mStep[str_no] = 1;
                mTimer[str_no] = 60.0f * mFade[str_no];
                mFlag[str_no] |= 0x10;
                Cms_SetFadeOut(mpStr[str_no], mFade[str_no]);
                break;
            }
            if (mTimer[str_no]--) {
                break;
            }
        stop:
            mTimer[str_no] = 0;
            mState[str_no] = 6;
            mStr_no[str_no] = -1;
            Cms_Stop(mpStr[str_no]);
            break;
        case 6:
            if (!str->m10) {
                mState[str_no] = 0;
                mFlag[str_no] &= ~2;
            }
            break;
        case 4:
            if (!mStep[str_no]) {
                mStep[str_no] = 1;
                mFlag[str_no] |= 4;
                mTimer[str_no] = 60.0f * mFade[str_no];
                if (mFade[str_no] <= 0.0f) {
                    mFade[str_no] = 1.0f;
                }
                Cms_SetFadeOut(mpStr[str_no], mFade[str_no]);
            } else if (mStep[str_no] == 1) {
                if (!mTimer[str_no]--) {
                    mStep[str_no] = 2;
                    Cms_Pause(mpStr[str_no], 1);
                }
            }
            if (!(mFlag[str_no] & 4)) {
                mState[str_no] = 2;
                Cms_Pause(mpStr[str_no], 0);
            }
            break;
        case 5:
            mState[str_no] = 2;
            mFlag[str_no] |= 2;
            mFlag[str_no] &= ~4;
            if (mFade[str_no] <= 0.0f) {
                mFade[str_no] = 1.0f;
            }
            Cms_SetStrVolume(mpStr[str_no], mVolume[str_no]);
            Cms_Pause(mpStr[str_no], 0);
            Cms_SetFadeIn(mpStr[str_no], mFade[str_no], mVolume[str_no]);
            break;
        }
    }
}

#endif
