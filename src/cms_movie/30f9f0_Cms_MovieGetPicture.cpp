// Recovered from cms_movie.cpp: Cms_MovieGetPicture at 0x30f9f0, 308 bytes.
// small thread: Cms_MovieGetPicture

#ifndef RECOVERED_CMS_MOVIEGETPICTURE_CPP
#define RECOVERED_CMS_MOVIEGETPICTURE_CPP

// Cms_MovieGetPicture  0x30f9f0  (308 bytes)  from cms_movie.c
// Decode one picture into pBuf under the movie semaphore.  Returns -1
// when the stream already ended, 1 when this picture was the last one
// (and flags the stream ended), otherwise 0.

struct sceMpeg {
    unsigned char _pad_0[0x5c];
};

struct CMS_MOVIE_STREAM {
    unsigned char _pad_0[0xa];
    unsigned short CmsStrStatus;            // +0xa
    unsigned char _pad_c[0x88 - 0xc];
    sceMpeg CmsMovieMpeg;                   // +0x88
    unsigned char _pad_e4[0x104 - 0xe4];
    unsigned char CmsMovieDMAFlag;          // +0x104
    unsigned char _pad_105[0x12e - 0x105];
    unsigned char CmsMoviePictureCnt;       // +0x12e
    char CmsMoviePictureDecCnt;             // +0x12f
    unsigned char CmsMoviePictureBuffNo;    // +0x130
};

extern int DAT_0052465c;
extern char DAT_004a1020[];

extern "C" int sceMpegIsEnd(sceMpeg *);
extern "C" int sceMpegGetPicture(sceMpeg *, unsigned int *, int);
extern "C" int WaitSema(int);
extern "C" int SignalSema(int);
extern "C" void FUN_00126f60(char *, ...);
extern "C" void Cms_EnterCriticalSection(void);
extern "C" void Cms_LeaveCriticalSection(void);

int Cms_MovieGetPicture(CMS_MOVIE_STREAM *mstr, unsigned int *pBuf, int mb_cnt)
{
    int ret = -1;

    if (sceMpegIsEnd(&mstr->CmsMovieMpeg))
        return ret;
    WaitSema(DAT_0052465c);
    if (!(mstr->CmsStrStatus & 0x10) && mstr->CmsStrStatus && mstr->CmsMovieDMAFlag) {
        ret = 0;
        if (sceMpegGetPicture(&mstr->CmsMovieMpeg, pBuf, mb_cnt) < 0) {
            FUN_00126f60(DAT_004a1020);
        } else {
            Cms_EnterCriticalSection();
            if (mstr->CmsMoviePictureCnt) {
                mstr->CmsMoviePictureBuffNo++;
                mstr->CmsMoviePictureBuffNo %= (unsigned int)mstr->CmsMoviePictureCnt;
            }
            mstr->CmsMoviePictureDecCnt++;
            Cms_LeaveCriticalSection();
            if ((ret = sceMpegIsEnd(&mstr->CmsMovieMpeg)) != 0) {
                mstr->CmsStrStatus |= 0x10;
                ret = 1;
            }
        }
    }
    SignalSema(DAT_0052465c);
    return ret;
}

#endif
