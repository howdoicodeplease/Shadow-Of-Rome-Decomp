// Recovered from cms_movie.cpp: CmsPCMDecCallBack at 0x30f420, 276 bytes.
// group3 clean C

#ifndef RECOVERED_CMSPCMDECCALLBACK_CPP
#define RECOVERED_CMSPCMDECCALLBACK_CPP

struct sceMpeg;

struct sceMpegCbData {
    int type;
    void *pData;
    unsigned char *pBuf;           // +0x8
    int size;                      // +0xc
};

struct CMS_MOVIE_STREAM {
    unsigned char _pad_0[0x150];
    unsigned char *pPcm_buff;      // +0x150
    int mPcm_size;                 // +0x154
    int mPcm_wp;                   // +0x158
    int mPcm_count;                // +0x15c
    unsigned char _pad_160[8];
    unsigned int mPcm_header;      // +0x168
};

extern int DAT_004b1de8 __attribute__((section(".sdata")));

extern "C" void FUN_00125ba0(void *, void *, int);

int CmsPCMDecCallBack(sceMpeg *mp, sceMpegCbData *pData, void *data)
{
    unsigned char *buff;
    int cnt2;
    CMS_MOVIE_STREAM *mstr;
    int cnt;
    unsigned char *sdata;

    mstr = (CMS_MOVIE_STREAM *)data;
    if (!DAT_004b1de8) {
        DAT_004b1de8 = 1;
        buff = pData->pBuf;
        mstr->mPcm_header = buff[43] << 24 | buff[42] << 16 | buff[41] << 8 | buff[40];
        pData->pBuf += 40;
        pData->size -= 40;
    }
    sdata = pData->pBuf + 4;
    cnt = pData->size - 4;
    buff = mstr->pPcm_buff + mstr->mPcm_wp;
    cnt2 = mstr->mPcm_wp + cnt - mstr->mPcm_size;
    if (cnt2 >= 0) {
        cnt -= cnt2;
        FUN_00125ba0(buff, sdata, cnt);
        sdata += cnt;
        buff = mstr->pPcm_buff;
        mstr->mPcm_count += cnt;
        cnt = cnt2;
        mstr->mPcm_wp = 0;
    }
    FUN_00125ba0(buff, sdata, cnt);
    mstr->mPcm_count += cnt;
    mstr->mPcm_wp += cnt;
    return 1;
}

#endif
