// Recovered from c_palselect_task.cpp: move_init at 0x32b7d0, 552 bytes.
// group3 clean C

#ifndef RECOVERED_MOVE_INIT_CPP
#define RECOVERED_MOVE_INIT_CPP

class classMESSAGE {
public:
    int set(short, unsigned char, unsigned int);
};
class classFADE_TASK {
public:
    void fade_off();
    int fade_out(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
};
class classTASK {
public:
    void sleep(unsigned char);
};
class classSYSTEM {
public:
    void change_display_mode(int);
};

class classPALSELECT_TASK {
public:
    unsigned char mRno0;              // +0x00
    unsigned char mRno1;              // +0x01
    unsigned char mRno2;              // +0x02
    unsigned char mRno3;              // +0x03
    char pad4[0x10 - 4];
    unsigned char m10;                // +0x10
    char pad11[0x1c - 0x11];
    short mTimer;                     // +0x1c
    void move_init();
};

extern classMESSAGE DAT_004f0830;
extern classFADE_TASK DAT_00503b40;
extern classTASK DAT_004bd720;
extern classSYSTEM DAT_004ea140;
extern unsigned int DAT_004ea16c;
extern short DAT_004f5742;
extern int DAT_004f579c;
struct CONFIGDATA {
    unsigned char mVersion;
    unsigned char mRegion;
    unsigned char mFreq_mode;
    unsigned char mAge_limit;
    unsigned char mLanguage;
    signed char mDisp_user_ofs_x;
    signed char mDisp_user_ofs_y;
    unsigned char mCaption;
    unsigned char mAudio;
    unsigned char mBgm_volume;
    unsigned char mSe_volume;
    unsigned char mVoice_volume;
    unsigned char mVibration;
    unsigned char mCam_type;
    unsigned char mPad_type;
    unsigned char mMess_type;
};
extern CONFIGDATA DAT_00551400;
extern unsigned char DAT_0046ea50[];
extern unsigned char DAT_004b1518[] __attribute__((section(".sdata")));

static inline unsigned char lang_get()
{
    int lang;
    if (DAT_00551400.mMess_type == 0) {
        lang = DAT_00551400.mLanguage;
        lang = (lang == 2) ? 1 : lang;
    }
    else {
        lang = 2;
    }
    return lang;
}

void classPALSELECT_TASK::move_init()
{
    if (DAT_004ea16c & 0x2000) {
        if (mTimer < 90) {
            mTimer++;
        } else if (DAT_004f5742 == 0) {
            DAT_00503b40.fade_off();
            if (DAT_00551400.mRegion == 3 && lang_get() == 2) {
                DAT_004f0830.set(94, 7, 0);
            } else {
                DAT_004f0830.set(DAT_004b1518[DAT_0046ea50[lang_get()]], 7, 0);
            }
        }
        return;
    } else {
        if (DAT_004f5742) DAT_004f579c = 1;
        DAT_004bd720.sleep(20);
        if (DAT_00551400.mRegion == 3) {
            mRno0 = 1;
            mRno1 = 1;
            mRno2 = 0;
            mRno3 = 0;
            m10 = 0;
            DAT_00551400.mLanguage = 2;
            DAT_00551400.mMess_type = DAT_00551400.mLanguage == 2;
            DAT_004ea140.change_display_mode(DAT_00551400.mFreq_mode);
        } else {
            DAT_00503b40.fade_out(1, 0, 0, 255, 0xfffffd);
            mRno0 = 1;
            mRno1 = 4;
            mRno2 = 0;
            mRno3 = 0;
        }
    }
}

#endif
