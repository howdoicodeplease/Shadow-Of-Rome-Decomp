// Recovered from c_movie_task.cpp: task_init at 0x309620, 548 bytes.
// group3 clean C

#ifndef RECOVERED_TASK_INIT_CPP
#define RECOVERED_TASK_INIT_CPP

class classFREE_MAN;
struct CMS_MOVIE_STREAM;

class classMOVIE_TASK {
public:
    unsigned char mFlag;           // +0x0
    unsigned char mRno;            // +0x1
    unsigned char m2;              // +0x2
    unsigned char m3;              // +0x3
    unsigned char _pad_4[7];
    unsigned char mb;              // +0xb
    short mc;                      // +0xc
    short me;                      // +0xe
    unsigned char m10;             // +0x10
    unsigned char m11;             // +0x11
    void task_init(void);
};

extern CMS_MOVIE_STREAM *DAT_004be2d4;
extern unsigned char DAT_004be2da;
extern unsigned short DAT_004be2dc;
extern unsigned int DAT_00551a44;
extern unsigned int DAT_004ea168;
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004ecd44;
extern unsigned char DAT_00551408;
extern unsigned char DAT_00551409;
extern unsigned short DAT_005558e8;
extern int DAT_00551140;

extern "C" int overwrite_check(classFREE_MAN *, unsigned char *);
extern "C" void Cms_MovieInit(CMS_MOVIE_STREAM *, unsigned int, unsigned char *, unsigned int, unsigned char *, unsigned int, unsigned char *, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
extern "C" void Cms_MovieSetVolume(CMS_MOVIE_STREAM *, unsigned short);
extern "C" void Cms_MoviePreloadFileID(CMS_MOVIE_STREAM *, int, unsigned char);
extern "C" int Cms_MoviePreloadEndCheck(CMS_MOVIE_STREAM *);
extern "C" void Cms_MoviePlay(CMS_MOVIE_STREAM *);
extern "C" void task_move(classMOVIE_TASK *);

void classMOVIE_TASK::task_init(void)
{
    unsigned char *pMpeg;
    unsigned char *pPic;
    unsigned char *pBgm;
    CMS_MOVIE_STREAM *handle;

    handle = DAT_004be2d4;
    if (!mRno) {
        if (!DAT_004be2da) {
            DAT_00551a44 |= 1;
        }
        DAT_004ea168 |= 0x1000;
        mRno++;
        me = 0;
        m10 = 0;
        m11 = 2;
        pMpeg = (unsigned char *)((DAT_004ecd44 + 1023) & ~1023);
        pPic = (unsigned char *)((unsigned int)(pMpeg + 0xb6bff) & ~1023);
        pBgm = (unsigned char *)((unsigned int)(pPic + 0xa7fff) & ~0x7fff);
        overwrite_check((classFREE_MAN *)&DAT_00551140, pBgm + 0x40000);
        Cms_MovieInit(handle, DAT_00551408 != 0, pMpeg, 0xc60000, pPic, 0xa0000, pBgm, 0x40000, 512, 320, 0x1f8000, 4096);
        Cms_MovieSetVolume(handle, DAT_004be2dc * DAT_00551409 / 10);
        if (DAT_004be2da < 30) {
            Cms_MoviePreloadFileID(handle, DAT_005558e8, 1);
        } else {
            Cms_MoviePreloadFileID(handle, DAT_005558e8, 2);
        }
    } else if (Cms_MoviePreloadEndCheck(handle)) {
        mFlag = 1;
        mRno = 0;
        m2 = 0;
        m3 = 0;
        DAT_004ea16c |= 0x20000;
        mb = 0;
        mc = 0;
        Cms_MoviePlay(handle);
        task_move(this);
    }
}

#endif
