// Recovered from c_movie_task.cpp: task_move at 0x308ca0, 2424 bytes.
// group3 clean C

// classMOVIE_TASK::task_move at 0x308ca0 (c_movie_task.cpp).
// Movie playback loop: decode a frame, draw it, show subtitles and the
// "skip" prompt, and stop on stream end, decode error or a skip press.

#ifndef RECOVERED_TASK_MOVE_CPP
#define RECOVERED_TASK_MOVE_CPP

typedef unsigned int u_long128 __attribute__((mode(TI)));

struct sceVif1Packet {
    u_long128 *pCurrent;
    u_long128 *pBase;
};

struct CMS_MOVIE_STREAM {
    unsigned char _pad_0[0xa];
    union {
        unsigned char mStat;            // +0xa
        unsigned short mFlag;           // +0xa
    };
    unsigned char _pad_c[0x90 - 0xc];
    int mFrame;                         // +0x90
    unsigned char _pad_94[0x124 - 0x94];
    unsigned int *mpPicture;            // +0x124
    unsigned char _pad_128[4];
    unsigned char CmsMoviePictureWidth;  // +0x12c
    unsigned char CmsMoviePictureHeight; // +0x12d
};

struct MOVIE_SUBTITLE {
    unsigned char mNum;                 // +0x0
    unsigned char mMsg[129];            // +0x1
    unsigned short mStart[128];         // +0x82
    unsigned short mTime[128];          // +0x182
};

class classMESSAGE {
public:
    unsigned char _pad_0[0x4f12];
    short mPrint_flag;                  // +0x4f12
    unsigned char _pad_4f14[0x4f6c - 0x4f14];
    int mClear;                         // +0x4f6c
    int set(short no, unsigned char list, unsigned int flag);
    int get_print_size(int *size, unsigned short no, unsigned char list, unsigned int flag);
    short mess_print(unsigned short no, unsigned char list, short x, short y, unsigned int flag, unsigned int col, unsigned char alpha);
};

class classTASK {
public:
    void sleep(unsigned char cnt);
};

class classSYSTEM {
public:
    void *packet_malloc(unsigned int size);
};

class classDISPLAY_LIST {
public:
    void entry(void *top, void *end, unsigned int pri);
};

class classMOVIE_TASK {
public:
    unsigned char mRno0;                // +0x0
    unsigned char mRno1;                // +0x1
    unsigned char mRno2;                // +0x2
    unsigned char mRno3;                // +0x3
    unsigned char _pad_4[6];
    unsigned char mSub_msg;             // +0xa
    unsigned char mSub_no;              // +0xb
    short mSub_time;                    // +0xc
    unsigned short mFrame_cnt;          // +0xe
    unsigned char mField;               // +0x10

    void task_move();
};

extern CMS_MOVIE_STREAM *DAT_004be2d4;
extern unsigned char DAT_004be2da;
extern unsigned int DAT_004bd2fc;
struct SYSDATA {
    unsigned char _pad_0[2];
    unsigned char mFps;                 // +0x2
    unsigned char _pad_3[0xf - 3];
    unsigned char mLang;                // +0xf
    unsigned char _pad_10[0x644 - 0x10];
    unsigned int mMovie_flag[8];        // +0x644
};

extern SYSDATA DAT_00551400;
extern unsigned char DAT_004ea14b;
extern MOVIE_SUBTITLE DAT_0053e080;
extern classMESSAGE DAT_004f0830;
extern classTASK DAT_004bd720;
extern classSYSTEM DAT_004ea140;
extern classDISPLAY_LIST DAT_004ec4f0;
extern sceVif1Packet DAT_00555900;

extern "C" unsigned char *Cms_MovieGetFrame(CMS_MOVIE_STREAM *);
extern "C" void Cms_MovieSetImage__FP16CMS_MOVIE_STREAMPvP13sceVif1PacketP1Pv(CMS_MOVIE_STREAM *, void *, sceVif1Packet *, u_long128 *, int);
int Cms_MovieGetPicture(CMS_MOVIE_STREAM *, unsigned int *, int);
extern "C" int Cms_MovieEnd(CMS_MOVIE_STREAM *);

#define GS_CSR (*(volatile unsigned int *)0x12001000)

inline void classMOVIE_TASK_subtitle(classMOVIE_TASK *pTask, CMS_MOVIE_STREAM *mstr)
{
    unsigned short start;
    unsigned char no;

    no = pTask->mSub_no;
    if (no < DAT_0053e080.mNum) {
        start = DAT_0053e080.mStart[no];
        if (!(mstr->mFrame * 2 < start) && start) {
            pTask->mSub_msg = DAT_0053e080.mMsg[no];
            pTask->mSub_time = DAT_0053e080.mTime[no];
            pTask->mSub_no++;
            DAT_004f0830.set(pTask->mSub_msg, 255, 0);
        }
    }
    if (--pTask->mSub_time == 0) {
        if (DAT_004f0830.mPrint_flag) {
            DAT_004f0830.mClear = 1;
        }
    }
    DAT_004bd720.sleep(1);
}

inline int classMOVIE_TASK_next(classMOVIE_TASK *pTask, CMS_MOVIE_STREAM *mstr, unsigned int *pic, int size)
{
    unsigned int fps;
    int ret;
    int get;
    unsigned char field;

    ret = 0;
    get = 0;
    fps = DAT_00551400.mFps;
    field = pTask->mField ^ 1;
    pTask->mField = field;
    if (!field) {
        get = 1;
    }
    if (fps == 2) {
        if ((unsigned short)(pTask->mFrame_cnt += 2000) >= 10000) {
            pTask->mFrame_cnt -= 10000;
            get = 1;
        }
    }
    if (get) {
        ret = Cms_MovieGetPicture(mstr, pic, size);
    }
    return ret;
}

void classMOVIE_TASK::task_move()
{
    u_long128 *pPacket_data_top;
    unsigned char *pBuf;
    unsigned int pad;
    CMS_MOVIE_STREAM *mstr;

    mstr = DAT_004be2d4;
    if ((mstr->mStat & 2) && (mstr->mStat & 4)) {
    DAT_004ea14b = 1;
    classMOVIE_TASK_subtitle(this, mstr);
    if (GS_CSR & 0x2000) {
        classMOVIE_TASK_subtitle(this, mstr);
    }
    for (;;) {
        pBuf = Cms_MovieGetFrame(DAT_004be2d4);
        pPacket_data_top = (u_long128 *)DAT_004ea140.packet_malloc(0x16900);
        Cms_MovieSetImage__FP16CMS_MOVIE_STREAMPvP13sceVif1PacketP1Pv(DAT_004be2d4, pBuf + mstr->CmsMoviePictureHeight * (mField << 10) / 2, &DAT_00555900, pPacket_data_top, 3840);
        if (mstr->mFrame != 0) {
            DAT_004ec4f0.entry(DAT_00555900.pBase, DAT_00555900.pCurrent - 1, 2);
        }
        pad = DAT_004bd2fc;
        if ((DAT_00551400.mMovie_flag[DAT_004be2da / 32] & (1 << (DAT_004be2da % 32))) && DAT_004be2da) {
            int size[4];
            short x;
            x = 436;
            DAT_004f0830.get_print_size(size, 667, DAT_00551400.mLang ? 3 : 0, 119);
            x -= (short)size[2];
            DAT_004f0830.mess_print(667, DAT_00551400.mLang ? 3 : 0, x, 26, 119, 0xfffffc, 96);
            DAT_004f0830.mess_print(667, DAT_00551400.mLang ? 3 : 0, x, 26, 0xc77, 0xfffffc, 96);
        }
        classMOVIE_TASK_subtitle(this, mstr);
        if (classMOVIE_TASK_next(this, mstr, mstr->mpPicture, mstr->CmsMoviePictureHeight * mstr->CmsMoviePictureWidth) < 0) {
            mRno0 = 2;
            mRno1 = 0;
            mRno2 = 0;
            mRno3 = 0;
            break;
        }
        pad |= DAT_004bd2fc;
        pPacket_data_top = (u_long128 *)DAT_004ea140.packet_malloc(0x16900);
        Cms_MovieSetImage__FP16CMS_MOVIE_STREAMPvP13sceVif1PacketP1Pv(DAT_004be2d4, pBuf + mstr->CmsMoviePictureHeight * (mField << 10) / 2, &DAT_00555900, pPacket_data_top, 3840);
        DAT_004ec4f0.entry(DAT_00555900.pBase, DAT_00555900.pCurrent - 1, 2);
        if (mstr->mFlag & 0x10) {
            mstr->mFlag |= 0x10;
            mRno0 = 2;
            mRno1 = 0;
            mRno2 = 0;
            mRno3 = 0;
            break;
        }
        if (DAT_00551400.mMovie_flag[DAT_004be2da / 32] & (1 << (DAT_004be2da % 32))) {
            if (DAT_004be2da) {
                int size[4];
                short x;
                x = 436;
                DAT_004f0830.get_print_size(size, 667, DAT_00551400.mLang ? 3 : 0, 119);
                x -= (short)size[2];
                DAT_004f0830.mess_print(667, DAT_00551400.mLang ? 3 : 0, x, 26, 119, 0xfffffc, 96);
                DAT_004f0830.mess_print(667, DAT_00551400.mLang ? 3 : 0, x, 26, 0xc77, 0xfffffc, 96);
            }
            if (pad & 8) {
                if (!Cms_MovieEnd(mstr)) {
                    mRno0 = 2;
                    mRno1 = 0;
                    mRno2 = 0;
                    mRno3 = 0;
                } else {
                    mRno0 = 2;
                    mRno1 = 1;
                    mRno2 = 0;
                    mRno3 = 0;
                }
                break;
            }
        }
        classMOVIE_TASK_subtitle(this, mstr);
        if (classMOVIE_TASK_next(this, mstr, mstr->mpPicture, mstr->CmsMoviePictureHeight * mstr->CmsMoviePictureWidth) < 0) {
            mRno0 = 2;
            mRno1 = 0;
            mRno2 = 0;
            mRno3 = 0;
            break;
        }
        if (GS_CSR & 0x2000) {
            classMOVIE_TASK_subtitle(this, mstr);
        }
    }
    DAT_004ea14b = 0;
    }
}

#endif
