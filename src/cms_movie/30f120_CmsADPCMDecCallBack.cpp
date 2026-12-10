// Recovered from cms_movie.cpp: CmsADPCMDecCallBack at 0x30f120, 344 bytes.
// CmsADPCMDecCallBack

#ifndef RECOVERED_CMSADPCMDECCALLBACK_CPP
#define RECOVERED_CMSADPCMDECCALLBACK_CPP

// CmsADPCMDecCallBack  0x30f120  (344 bytes)  from cms_movie.c
// MPEG audio callback: on the first call reads the stream size from the
// ADPCM header and resets the BGM buffers; then splits the data into the
// channel buffers, restarting the buffers when the ring wraps.

struct sceMpeg;

struct sceMpegCbData {
    int type;
    void *mpeg;
    unsigned char *pData;           // +0x8
    unsigned int len;               // +0xc
};

struct CMS_MOVIE_STREAM {
    unsigned char _pad_0[0x13f];
    unsigned char CmsMovieBgmLR;            // +0x13f
    unsigned short CmsMovieBgmPageRest;     // +0x140
    unsigned char CmsMovieBgmBlockRest;     // +0x142
    unsigned char _pad_143[0x148 - 0x143];
    unsigned char *CmsMovieBgmBuffL;        // +0x148
    unsigned char *CmsMovieBgmBuffR;        // +0x14c
    unsigned char *CmsMovieBgmBuff;         // +0x150
    int CmsMovieBgmBuffSize;                // +0x154
    int CmsMovieBgmPos;                     // +0x158
    int CmsMovieBgmTotal;                   // +0x15c
    unsigned char _pad_160[0x168 - 0x160];
    unsigned int CmsMovieBgmSize;           // +0x168
    unsigned char _pad_16c[0x174 - 0x16c];
    unsigned int CmsMovieBgmSizeRest;       // +0x174
};

extern int DAT_004b1de8 __attribute__((section(".sdata")));

void CmsADPCMDecSub(CMS_MOVIE_STREAM *mstr, unsigned char *sdata, unsigned int size);

int CmsADPCMDecCallBack(sceMpeg *mp, sceMpegCbData *pData, void *data)
{
    CMS_MOVIE_STREAM *mstr;
    int cnt;
    int cnt2;
    unsigned char *sdata;

    mstr = (CMS_MOVIE_STREAM *)data;
    if (!DAT_004b1de8) {
        DAT_004b1de8 = 1;
        mstr->CmsMovieBgmSize = pData->pData[40] | ((pData->pData[41] << 8)
                              | ((pData->pData[43] << 24) | (pData->pData[42] << 16)));
        mstr->CmsMovieBgmSizeRest = mstr->CmsMovieBgmSize;
        mstr->CmsMovieBgmBuffR = mstr->CmsMovieBgmBuff;
        mstr->CmsMovieBgmBuffL = mstr->CmsMovieBgmBuff + 1024;
        mstr->CmsMovieBgmBlockRest = 0;
        mstr->CmsMovieBgmPageRest = 2048;
        mstr->CmsMovieBgmLR = 0;
        pData->pData += 40;
        pData->len -= 40;
    }
    sdata = pData->pData + 4;
    cnt = pData->len - 4;
    cnt2 = mstr->CmsMovieBgmPos + cnt - mstr->CmsMovieBgmBuffSize;
    if (cnt2 >= 0) {
        cnt -= cnt2;
        CmsADPCMDecSub(mstr, sdata, cnt);
        sdata += cnt;
        mstr->CmsMovieBgmBuffR = mstr->CmsMovieBgmBuff;
        mstr->CmsMovieBgmBuffL = mstr->CmsMovieBgmBuff + 1024;
        mstr->CmsMovieBgmPageRest = 2048;
        mstr->CmsMovieBgmTotal += cnt;
        cnt = cnt2;
        mstr->CmsMovieBgmPos = 0;
    }
    CmsADPCMDecSub(mstr, sdata, cnt);
    mstr->CmsMovieBgmTotal += cnt;
    mstr->CmsMovieBgmPos += cnt;
    return 1;
}

#endif
