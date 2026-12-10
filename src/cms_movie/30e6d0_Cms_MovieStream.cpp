// Recovered from cms_movie.cpp: Cms_MovieStream at 0x30e6d0, 1404 bytes.

// Recovered from cms_movie.c: Cms_MovieStream at 0x30e6d0, 1404 bytes.
// Per-frame state machine of a streamed movie. It opens the movie file,
// resets the MPEG decoder and the movie's DMA/demux state, starts the first
// read and the sound system, then once the first read lands it demuxes the
// first half buffer, kicks the IPU DMA and grabs the first picture (noting
// its size in macroblocks). After that it double-buffers the file: each
// half is reloaded once the demuxer has released it, until the stream is
// stopped. Every frame it also demuxes and sends BGM data when enabled.

#ifndef RECOVERED_CMS_MOVIESTREAM_CPP
#define RECOVERED_CMS_MOVIESTREAM_CPP

struct CMS_BGM_STREAM;

struct CMS_LOAD_HANDLE {
    unsigned char _pad_0[2];
    signed char status;                     // +0x2
};

struct sceMpeg {
    int width;                              // +0x0
    int height;                             // +0x4
    unsigned char _pad_8[0x54];
};

struct CMS_MOVIE_STREAM {
    unsigned char _pad_0[1];
    unsigned char m1;                       // +0x1
    unsigned char _pad_2[2];
    CMS_LOAD_HANDLE *handle;                // +0x4
    unsigned char _pad_8[2];
    unsigned short CmsStrStatus;            // +0xa
    unsigned char CmsStrRno0;               // +0xc
    unsigned char CmsStrRno1;               // +0xd
    unsigned char _pad_e[2];
    unsigned char CmsStrImageBank;          // +0x10
    unsigned char CmsStrCurBuf;             // +0x11
    unsigned char CmsStrLoadPermission[2];  // +0x12
    unsigned int CmsStrSectIdx;             // +0x14
    unsigned char *CmsStrBuffAdr;           // +0x18
    unsigned char _pad_1c[4];
    unsigned int CmsStrBuffSize;            // +0x20
    int CmsStrFileID;                       // +0x24
    char CmsStrFileName[0x60];              // +0x28
    sceMpeg CmsMovieMpeg;                   // +0x88
    int CmsMovieFrameCnt;                   // +0xe4
    int CmsMovieDecodeSize;                 // +0xe8
    unsigned char _pad_ec[12];
    int CmsMovieDMAReqSize[2];              // +0xf8
    unsigned int CmsMovieDMANext;           // +0x100
    unsigned char CmsMovieDMAFlag;          // +0x104
    unsigned char CmsMovieDMASendBufNo;     // +0x105
    unsigned char CmsMovieDMAPermission[2]; // +0x106
    unsigned char CmsMovieDMABuffFull;      // +0x108
    unsigned char CmsMovieDemuxBuffNo;      // +0x109
    unsigned char CmsMovieDemuxPermission[2]; // +0x10a
    unsigned int CmsMovieDemuxCnt[2];       // +0x10c
    unsigned int CmsMovieDemuxReqSize[2];   // +0x114
    unsigned char _pad_11c[8];
    unsigned int *CmsMoviePictureBuff;      // +0x124
    unsigned int CmsMoviePictureBuffSize;   // +0x128
    unsigned char CmsMoviePictureWidth;     // +0x12c
    unsigned char CmsMoviePictureHeight;    // +0x12d
    unsigned char _pad_12e[1];
    char CmsMoviePictureDecCnt;             // +0x12f
    unsigned char CmsMoviePictureBuffNo;    // +0x130
    unsigned char _pad_131[7];
    unsigned int CmsMovieBGMSendOfst;       // +0x138
    unsigned char _pad_13c[1];
    unsigned char CmsMovieBgmDecBuffNo;     // +0x13d
    unsigned char CmsMovieBGMBuffNo;        // +0x13e
    unsigned char _pad_13f[25];
    unsigned int CmsMovieBGMDemuxOfst;      // +0x158
    unsigned int CmsMovieBGMDemuxCnt;       // +0x15c
    unsigned int CmsMovieBGMDMACnt;         // +0x160
    unsigned int CmsMovieBGMPlayCnt;        // +0x164
    unsigned char _pad_168[4];
    int CmsMovieBgmSPUBuff;                 // +0x16c
    int CmsMovieBgmSPUBuffSize;             // +0x170
};

extern int DAT_004b1de8 __attribute__((section(".sdata")));
extern unsigned char DAT_004b1de4 __attribute__((section(".sdata")));
extern unsigned char DAT_00524667;

extern "C" CMS_LOAD_HANDLE * Cms_GetLoadHandle(int, CMS_BGM_STREAM *, int, char *, int);
extern "C" int sceMpegReset(sceMpeg *);
extern "C" void Cms_EnterCriticalSection(void);
extern "C" void Cms_LeaveCriticalSection(void);
extern "C" int Cms_StrSetLoadReqData(CMS_LOAD_HANDLE *, unsigned char *, unsigned int, unsigned short);
extern "C" void Cms_SysReset(int, int, int, int);
extern "C" int Cms_CloseLoadHandle(CMS_BGM_STREAM *);
int Cms_MovieDemux(CMS_MOVIE_STREAM *, int);
void Cms_MovieDMA4Req(CMS_MOVIE_STREAM *);
int Cms_MovieGetPicture(CMS_MOVIE_STREAM *, unsigned int *, int);
void Cms_MovieBGMSend(CMS_MOVIE_STREAM *);

#define D_ENABLEW (*(volatile unsigned int *)0x1000f590)
#define D4_CHCR   (*(volatile unsigned int *)0x1000b400)

// 1 while no handle or still loading, -1 on a load error, 0 once loaded.
static inline int Cms_LoadCheck(CMS_LOAD_HANDLE *h)
{
    if (h == 0) {
        return 1;
    }
    if (h->status < 0) {
        return -1;
    }
    return h->status != 3;
}

void Cms_MovieStream(CMS_MOVIE_STREAM * mstr)
{
    CMS_BGM_STREAM * handle;
    int cnt;
    unsigned char * adr;

    handle = (CMS_BGM_STREAM *)mstr;
    switch (mstr->CmsStrRno0) {
    case 0:
        mstr->CmsStrStatus = 0;
        break;
    case 1:
        mstr->m1 = 1;
        if (mstr->CmsStrFileID < 0) {
            if (!Cms_GetLoadHandle(2, handle, -1, mstr->CmsStrFileName, 0)) {
                break;
            }
        } else {
            if (!Cms_GetLoadHandle(2, handle, mstr->CmsStrFileID, 0, mstr->CmsStrImageBank)) {
                break;
            }
        }
        mstr->CmsMovieFrameCnt = -1;
        mstr->CmsMoviePictureDecCnt = 0;
        mstr->CmsMoviePictureBuffNo = 0;
        mstr->CmsMovieDemuxBuffNo = 0;
        mstr->CmsMovieDemuxCnt[0] = 0;
        mstr->CmsMovieDemuxCnt[1] = 0;
        mstr->CmsMovieDemuxReqSize[0] = 0;
        mstr->CmsMovieDemuxReqSize[1] = 0;
        mstr->CmsMovieDemuxPermission[0] = 1;
        mstr->CmsMovieDemuxPermission[1] = 1;
        mstr->CmsMovieDMAFlag = 0;
        mstr->CmsMovieDMASendBufNo = 0;
        mstr->CmsMovieDMAReqSize[0] = 0;
        mstr->CmsMovieDMAReqSize[1] = 0;
        mstr->CmsMovieDMAPermission[0] = 0;
        mstr->CmsMovieDMAPermission[1] = 0;
        mstr->CmsMovieDMANext = 0;
        mstr->CmsMovieDMABuffFull = 0;
        mstr->CmsMovieDecodeSize = 0;
        mstr->CmsMovieBGMDemuxOfst = 0;
        mstr->CmsMovieBGMDemuxCnt = 0;
        mstr->CmsMovieBGMSendOfst = 0;
        mstr->CmsMovieBGMDMACnt = 0;
        mstr->CmsMovieBGMBuffNo = 0;
        mstr->CmsMovieBGMPlayCnt = 0;
        mstr->CmsMovieBgmDecBuffNo = 0;
        sceMpegReset(&mstr->CmsMovieMpeg);
        DAT_004b1de8 = 0;
        Cms_EnterCriticalSection();
        D_ENABLEW = D_ENABLEW | 0x10000;
        D4_CHCR = 1;
        D_ENABLEW = D_ENABLEW & ~0x10000;
        Cms_LeaveCriticalSection();
        mstr->CmsStrRno0 = 2;
        mstr->CmsStrStatus |= 1;
        mstr->CmsStrLoadPermission[0] = 0;
        mstr->CmsStrLoadPermission[1] = 0;
        mstr->CmsStrSectIdx = 0;
        mstr->CmsStrCurBuf = 0;
        cnt = mstr->CmsStrBuffSize / 2048;
        if (!Cms_StrSetLoadReqData(mstr->handle, mstr->CmsStrBuffAdr, mstr->CmsStrSectIdx, cnt)) {
            break;
        }
        mstr->handle->status = 1;
        mstr->CmsStrSectIdx += cnt;
        Cms_SysReset(1, 1, mstr->CmsMovieBgmSPUBuff, mstr->CmsMovieBgmSPUBuffSize);
    case 2:
        if (Cms_LoadCheck(mstr->handle) < 0) {
            break;
        }
        if (Cms_LoadCheck(mstr->handle)) {
            break;
        }
        Cms_CloseLoadHandle(handle);
        mstr->CmsStrRno0 = 3;
        mstr->CmsStrRno1 = 0;
        mstr->CmsStrStatus |= 2;
        mstr->CmsMovieDemuxReqSize[0] = mstr->CmsStrBuffSize / 2;
        Cms_MovieDemux(mstr, mstr->CmsStrBuffSize / 2);
        Cms_MovieDMA4Req(mstr);
        mstr->CmsMovieDMASendBufNo = 1;
        Cms_MovieGetPicture(mstr, mstr->CmsMoviePictureBuff, mstr->CmsMoviePictureBuffSize / 4 / 256);
        mstr->CmsMoviePictureWidth = mstr->CmsMovieMpeg.width / 16;
        mstr->CmsMoviePictureHeight = mstr->CmsMovieMpeg.height / 16;
        break;
    case 3:
        if (!(mstr->CmsStrStatus & 4)) {
            break;
        }
        mstr->m1 = 0;
        mstr->CmsStrRno0 = 4;
        mstr->CmsMovieDemuxReqSize[1] = mstr->CmsStrBuffSize / 2;
        mstr->CmsMovieDemuxCnt[1] = 0;
        DAT_004b1de4 = 0;
    case 4:
        if (mstr->CmsStrStatus & 0x10) {
            mstr->CmsStrRno0 = 6;
            mstr->CmsStrRno1 = 0;
            mstr->CmsStrCurBuf ^= 1;
            break;
        }
        if (!mstr->CmsStrLoadPermission[mstr->CmsStrCurBuf]) {
            break;
        }
        mstr->CmsStrLoadPermission[mstr->CmsStrCurBuf] = 0;
        if (mstr->CmsStrFileID < 0) {
            if (!Cms_GetLoadHandle(2, handle, -1, mstr->CmsStrFileName, 0)) {
                break;
            }
        } else {
            if (!Cms_GetLoadHandle(2, handle, mstr->CmsStrFileID, 0, mstr->CmsStrImageBank)) {
                break;
            }
        }
        mstr->CmsStrRno0 = 5;
        cnt = mstr->CmsStrBuffSize / 2;
        adr = mstr->CmsStrBuffAdr;
        if (mstr->CmsStrCurBuf) {
            adr += cnt;
        }
        Cms_StrSetLoadReqData(mstr->handle, adr, mstr->CmsStrSectIdx, cnt / 2048);
        mstr->handle->status = 1;
        mstr->CmsStrSectIdx += cnt / 2048;
        break;
    case 5:
        if (Cms_LoadCheck(mstr->handle) < 0) {
            break;
        }
        if (Cms_LoadCheck(mstr->handle)) {
            break;
        }
        if (mstr->CmsStrStatus & 0x10) {
            mstr->CmsStrRno0 = 6;
            mstr->CmsStrRno1 = 0;
            mstr->CmsStrCurBuf ^= 1;
            Cms_CloseLoadHandle(handle);
            break;
        }
        mstr->CmsMovieDemuxReqSize[mstr->CmsStrCurBuf] = mstr->CmsStrBuffSize / 2;
        mstr->CmsMovieDemuxCnt[mstr->CmsStrCurBuf] = 0;
        if (mstr->CmsStrStatus & 0x18) {
            mstr->CmsStrRno0 = 6;
        } else {
            mstr->CmsStrRno0 = 4;
        }
        mstr->CmsStrRno1 = 0;
        mstr->CmsStrCurBuf ^= 1;
        Cms_CloseLoadHandle(handle);
        break;
    case 6:
        if (mstr->CmsStrStatus & 0x10) {
            mstr->CmsStrRno0 = 0;
            mstr->CmsStrStatus = 0;
        }
        break;
    }
    if (DAT_00524667) {
        Cms_MovieDemux(mstr, 0x18000);
        Cms_MovieBGMSend(mstr);
    }
}

#endif
