// Recovered from cms_movie.cpp: Cms_MovieInit at 0x30fbb0, 368 bytes.
// small thread clean C

#ifndef RECOVERED_CMS_MOVIEINIT_CPP
#define RECOVERED_CMS_MOVIEINIT_CPP

// Cms_MovieInit  0x30fbb0  (368 bytes)  from cms_movie.c
// Stores the movie stream's buffers and picture size, clears the BGM
// buffer, creates the MPEG decoder in pWork and installs the error,
// no-data and background callbacks plus the video, PCM and ADPCM stream
// callbacks.

struct sceMpegCbData;

struct sceMpeg {
    int width;
    int height;
    int frameCount;
    long pts;
    long dts;
    unsigned long flags;
    long pts2nd;
    long dts2nd;
    unsigned long flags2nd;
    void *sys;
};

typedef int (*sceMpegCallback)(sceMpeg *, sceMpegCbData *, void *);

struct CMS_MOVIE_STREAM {
    unsigned char _pad_0[0x20];
    unsigned int CmsStrBuffSize;            // +0x20
    unsigned char _pad_24[0x88 - 0x24];
    sceMpeg CmsMovieMpeg;                   // +0x88
    unsigned char _pad_d0[0xec - 0xd0];
    short CmsMovieWidth;                    // +0xec
    short CmsMovieHeight;                   // +0xee
    unsigned char *CmsMovieDMABuff;         // +0xf0
    unsigned int CmsMovieDMABuffSize;       // +0xf4
    unsigned char _pad_f8[0x124 - 0xf8];
    unsigned char *CmsMoviePictureBuff;     // +0x124
    unsigned int CmsMoviePictureBuffSize;   // +0x128
    unsigned char CmsMoviePictureWidth;     // +0x12c
    unsigned char CmsMoviePictureHeight;    // +0x12d
    unsigned char CmsMoviePictureBuffNum;   // +0x12e
    unsigned char _pad_12f[0x13c - 0x12f];
    unsigned char CmsMovieBgmStatus;        // +0x13c
    unsigned char _pad_13d[0x143 - 0x13d];
    unsigned char CmsMovieAudio;            // +0x143
    unsigned char _pad_144[0x150 - 0x144];
    unsigned char *CmsMovieBGMBuff;         // +0x150
    unsigned int CmsMovieBGMBuffSize;       // +0x154
    unsigned char _pad_158[0x16c - 0x158];
    unsigned int CmsMovieBgmSPUBuff;        // +0x16c
    unsigned int CmsMovieBgmSPUBuffSize;    // +0x170
};

extern "C" void *memset(void *, int, unsigned int);
extern "C" int sceMpegCreate(sceMpeg *mp, unsigned char *work_area, int work_area_size);
extern "C" sceMpegCallback sceMpegAddCallback(sceMpeg *mp, int type, sceMpegCallback callback, void *anyData);
extern "C" sceMpegCallback sceMpegAddStrCallback(sceMpeg *mp, int strType, int ch, sceMpegCallback callback, void *data);

int CmsMpegError(sceMpeg *, sceMpegCbData *, CMS_MOVIE_STREAM *);
int CmsMpegNodata(sceMpeg *, sceMpegCbData *, CMS_MOVIE_STREAM *);
int CmsMpegBackGround(sceMpeg *, sceMpegCbData *, CMS_MOVIE_STREAM *);
int CmsM2VDecCallBack(sceMpeg *, sceMpegCbData *, void *);
int CmsPCMDecCallBack(sceMpeg *, sceMpegCbData *, void *);
int CmsADPCMDecCallBack(sceMpeg *, sceMpegCbData *, void *);

void Cms_MovieInit(CMS_MOVIE_STREAM *mstr, unsigned int audio, unsigned char *pWork, unsigned char *pDMA,
                   unsigned char *pPbuff, unsigned int Psize, unsigned char *pBgm, unsigned int Bsize,
                   unsigned int Width, unsigned int Height, unsigned int spu_adrs, unsigned int spu_size)
{
    sceMpeg *pMpeg;

    pMpeg = &mstr->CmsMovieMpeg;
    mstr->CmsMovieDMABuff = pDMA;
    mstr->CmsMovieDMABuffSize = mstr->CmsStrBuffSize;
    mstr->CmsMoviePictureBuff = pPbuff;
    mstr->CmsMoviePictureBuffSize = Psize;
    mstr->CmsMoviePictureBuffNum = Psize / (Width * Height * 4);
    mstr->CmsMovieBgmStatus = 0;
    mstr->CmsMovieAudio = audio;
    mstr->CmsMovieBGMBuff = pBgm;
    mstr->CmsMovieBGMBuffSize = Bsize;
    mstr->CmsMovieBgmSPUBuff = spu_adrs;
    mstr->CmsMovieBgmSPUBuffSize = spu_size;
    mstr->CmsMovieWidth = Width;
    mstr->CmsMovieHeight = Height;
    memset(mstr->CmsMovieBGMBuff, 0, Bsize);
    sceMpegCreate(pMpeg, pWork, (Width * Height * 9) / 2 + 10240);
    sceMpegAddCallback(pMpeg, 0, (sceMpegCallback)CmsMpegError, mstr);
    sceMpegAddCallback(pMpeg, 1, (sceMpegCallback)CmsMpegNodata, mstr);
    sceMpegAddCallback(pMpeg, 4, (sceMpegCallback)CmsMpegBackGround, mstr);
    sceMpegAddStrCallback(pMpeg, 0, 0, CmsM2VDecCallBack, mstr);
    sceMpegAddStrCallback(pMpeg, 2, 0, CmsPCMDecCallBack, mstr);
    sceMpegAddStrCallback(pMpeg, 3, 0, CmsADPCMDecCallBack, mstr);
}

#endif
