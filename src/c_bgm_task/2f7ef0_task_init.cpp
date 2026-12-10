// Recovered from c_bgm_task.cpp: task_init at 0x2f7ef0, 356 bytes.
// classBGM_TASK::task_init: Flag = Mode = Vol = 0 chain gives andi zero

#ifndef RECOVERED_TASK_INIT_CPP
#define RECOVERED_TASK_INIT_CPP

class CMS_BGM_STREAM {
public:
    char pad0[0x98];
    unsigned char CmsBgmComQueCurr;
    unsigned char CmsBgmComQueEnd;
    unsigned char CmsBgmComQueCnt;
    unsigned char CmsBgmComFlag;
    unsigned short CmsBgmComMode;
    unsigned short CmsBgmComVol;
};

class classTASK_MODULE {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char mCnt0;
    unsigned char mCnt1;
    unsigned char mCnt2;
    unsigned char mCnt3;
};

class classBGM_TASK : public classTASK_MODULE {
public:
    CMS_BGM_STREAM *(mBgm_handle[4]);
    short mBgm_file_id[4];
    unsigned short mVolume[4];
    unsigned short mVolume_old[4];
    unsigned char mStatus[4];
    unsigned char mRno[4];
    unsigned char mAttr[4];
    unsigned short mCnt[4];
    short mVoice_ID[4];
    float mTimer[4];
    char mFileName[4][64];
    void task_init();
};

extern int DAT_004b1ddc __attribute__((section(".sdata")));

CMS_BGM_STREAM *Cms_OpenStream(unsigned char, unsigned char *, unsigned int);

static inline void Cms_BgmComReset(CMS_BGM_STREAM *handle)
{
    handle->CmsBgmComQueCnt = 0;
    handle->CmsBgmComQueEnd = 0;
    handle->CmsBgmComQueCurr = 0;
    handle->CmsBgmComFlag = handle->CmsBgmComMode = handle->CmsBgmComVol = 0;
}

void classBGM_TASK::task_init()
{
    CMS_BGM_STREAM *handle;
    int i;

    mRno0 = 1;
    mRno1 = 0;
    mRno2 = 0;
    mRno3 = 0;
    if (DAT_004b1ddc == 0) {
        DAT_004b1ddc = 1;
        mBgm_handle[0] = Cms_OpenStream(1, (unsigned char *)0xba0000, 0x60000);
        mBgm_handle[1] = Cms_OpenStream(1, (unsigned char *)0xc10000, 0x60000);
        mBgm_handle[2] = Cms_OpenStream(1, (unsigned char *)0xc80000, 0x60000);
        mBgm_handle[3] = Cms_OpenStream(3, (unsigned char *)0xcf0000, 0);
    } else {
        for (i = 0; i < 4; i++) {
            handle = mBgm_handle[i];
            Cms_BgmComReset(handle);
        }
    }
    for (i = 0; i < 4; i++) {
        mBgm_file_id[i] = -1;
        mStatus[i] = 0;
        mAttr[i] = 0;
        mRno[i] = 0;
        mVoice_ID[i] = -1;
    }
}

#endif
