// Recovered from c_result_task.cpp: fade_out_wait at 0x3dc440, 296 bytes.
// fade_out_wait matched (group2)

#ifndef RECOVERED_FADE_OUT_WAIT_CPP
#define RECOVERED_FADE_OUT_WAIT_CPP

// classRESULT_TASK::fade_out_wait at 0x3dc440 (c_result_task.cpp).

class classFADE_TASK;
class classBGM_TASK;

class classRESULT_TASK {
public:
    unsigned char mRno0;           // +0x0
    unsigned char mRno1;           // +0x1
    unsigned char mRno2;           // +0x2
    unsigned char mRno3;           // +0x3
    unsigned char _pad_4[0xc8 - 4];
    unsigned int mFlag;            // +0xc8
    unsigned char _pad_cc[0x12e - 0xcc];
    unsigned char m12e;            // +0x12e
    void fade_out_wait(void);
};

extern classFADE_TASK DAT_00503b40;
extern classBGM_TASK DAT_00555680;

extern "C" int fade_out(classFADE_TASK *, unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
extern "C" void bgm_play_end_all(classBGM_TASK *, int, float);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" unsigned int fade_check(classFADE_TASK *);
extern "C" int bgm_fade_ck_all(classBGM_TASK *);
extern "C" int fade_in(classFADE_TASK *, unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);

void classRESULT_TASK::fade_out_wait(void)
{
    switch (mRno3) {
    case 0:
        mRno3++;
        fade_out(&DAT_00503b40, 60, 0, 0, 255, 0xfffffd);
        if (!(mFlag & 0x100)) {
            bgm_play_end_all(&DAT_00555680, 1, 1.0f);
        }
        se_call(0x8000400, (unsigned int)this, 0, 0, 0, 0);
        break;
    case 1:
        if (!fade_check(&DAT_00503b40) && !bgm_fade_ck_all(&DAT_00555680)) {
            fade_in(&DAT_00503b40, 1, 0, 0, 255, 0xfffffd);
            m12e = 0;
            mRno3++;
        }
        break;
    case 2:
        mRno2++;
        mRno3 = 0;
        break;
    }
}

#endif
