// Recovered from cms_ee.cpp: Cms_GetLoadHandle at 0x2812e0, 384 bytes.
// group3 clean C

#ifndef RECOVERED_CMS_GETLOADHANDLE_CPP
#define RECOVERED_CMS_GETLOADHANDLE_CPP

// Cms_GetLoadHandle at 0x2812e0 (cms_ee.cpp).

struct CMS_LOAD_HANDLE {
    unsigned char _pad_0[2];
    unsigned char mStat;            // +0x2
    unsigned char mReq_num;         // +0x3
    unsigned char _pad_4[0x24 - 4];
    int mSect;                      // +0x24
    unsigned char _pad_28[0x2c - 0x28];
    char mFname[0x88 - 0x2c];       // +0x2c
    unsigned char mType;            // +0x88
    unsigned char _pad_89[0xb0 - 0x89];
    unsigned char mMode[3];         // +0xb0
};

struct CMS_BGM_STREAM {
    unsigned char mMode[3];         // +0x0
    unsigned char _pad_3;
    CMS_LOAD_HANDLE *mpHandle;      // +0x4
    unsigned char _pad_8[8];
    unsigned char mType;            // +0x10
};

struct CMS_LOAD_QUE_CONTROL {
    unsigned char mRead;            // +0x0
    unsigned char mNum;             // +0x1
    unsigned char mStat;            // +0x2
    unsigned char mWrite;           // +0x3
    CMS_LOAD_HANDLE *mpHandle[12];  // +0x4
};

struct CMS_FILE_ENTRY {
    int mSect;
    int mSize;
};

struct CMS_IMAGE_INFO {
    int mSect;
    unsigned char _pad_4[32];
};

extern int DAT_004b1d00 __attribute__((section(".sdata")));
extern CMS_LOAD_HANDLE *DAT_00525dd0[];
extern CMS_LOAD_QUE_CONTROL DAT_00525490[];
extern unsigned char DAT_00524660;
extern CMS_FILE_ENTRY *DAT_00524180[];
extern CMS_IMAGE_INFO DAT_00523f00[];
extern "C" char *strcpy(char *, const char *);

static inline CMS_LOAD_HANDLE *Cms_HandleAlloc(void)
{
    CMS_LOAD_HANDLE *h = 0;

    if (DAT_004b1d00 > 0) {
        h = DAT_00525dd0[--DAT_004b1d00];
    }
    return h;
}

CMS_LOAD_HANDLE *Cms_GetLoadHandle(int prio, CMS_BGM_STREAM *pStr, int file_id, char *pFile, int base)
{
    CMS_LOAD_QUE_CONTROL *pQue;
    CMS_LOAD_HANDLE *pHandle;

    pQue = &DAT_00525490[prio];
    pHandle = Cms_HandleAlloc();
    if (pHandle) {
        pQue->mpHandle[pQue->mWrite] = pHandle;
        pStr->mpHandle = pHandle;
        pHandle->mReq_num = 0;
        pHandle->mStat = 0;
        pHandle->mType = pStr->mType;
        pHandle->mMode[0] = pStr->mMode[0];
        pHandle->mMode[1] = pStr->mMode[1];
        pHandle->mMode[2] = pStr->mMode[2];
        if (file_id >= 0) {
            if (DAT_00524660 == 2) {
                pHandle->mSect = DAT_00524180[base][file_id].mSect;
            } else {
                pHandle->mSect = DAT_00523f00[base].mSect + DAT_00524180[base][file_id].mSect;
            }
        } else {
            pHandle->mSect = -1;
            strcpy(pHandle->mFname, pFile);
        }
        if (++pQue->mWrite == 12) {
            pQue->mWrite = 0;
        }
        pQue->mNum++;
    }
    return pHandle;
}

#endif
