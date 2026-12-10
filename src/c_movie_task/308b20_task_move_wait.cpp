// Recovered from c_movie_task.cpp: task_move_wait at 0x308b20, 372 bytes.
// task_move_wait: if/else on mRno1, flag set with /32 %32 on a u8

#ifndef RECOVERED_TASK_MOVE_WAIT_CPP
#define RECOVERED_TASK_MOVE_WAIT_CPP

// classMOVIE_TASK::task_move_wait (0x308b20): waits for the movie and its
// music to finish (at most 240 frames once the wait starts), then marks the
// movie as seen, closes the stream, resets the sound system and restores
// the music volume.

class CMS_MOVIE_STREAM;

class classBGM_TASK {
public:
    void set_bgm_volume(unsigned char);
};

class classCONFIGDATA {
public:
    unsigned char _pad_0[9];
    unsigned char mBgm_volume;          // +0x09
};

class classMOVIE_TASK {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char _pad_4;
    unsigned char mTimer;               // +0x05

    void task_move_wait();
};

int Cms_MovieEnd(CMS_MOVIE_STREAM *);
int Cms_MoviePlayCheck(CMS_MOVIE_STREAM *);
int Cms_MovieBgmPlayCheck(CMS_MOVIE_STREAM *);
int Cms_MovieClose(CMS_MOVIE_STREAM *);
int Cms_SysReset(int, int, int, int);

extern CMS_MOVIE_STREAM *DAT_004be2d4;
extern unsigned char DAT_004be2da;
extern unsigned int DAT_00551a44[];
extern classCONFIGDATA Configdata;
extern classBGM_TASK Bgm_task;

void classMOVIE_TASK::task_move_wait()
{
    CMS_MOVIE_STREAM *mstr;

    mstr = DAT_004be2d4;
    if (!mRno1) {
        if (!mRno2) {
            mRno2++;
            mTimer = 240;
        }
        if (--mTimer == 0) {
            Cms_MovieEnd(mstr);
            mRno2 = 0;
        } else {
            if (Cms_MoviePlayCheck(mstr)) {
                return;
            }
            if (Cms_MovieBgmPlayCheck(mstr)) {
                return;
            }
        }
        mRno1++;
        mRno2 = 0;
    } else {
        mRno0++;
        DAT_00551a44[DAT_004be2da / 32] |= 1 << (DAT_004be2da % 32);
        Cms_MovieClose(mstr);
        Cms_SysReset(0, 1, 0, 0);
        Bgm_task.set_bgm_volume(Configdata.mBgm_volume * 90 / 10);
    }
}

#endif
