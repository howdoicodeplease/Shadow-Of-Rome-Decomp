// Recovered from c_event.cpp: event_exit at 0x2a7ef0, 700 bytes.
// small clean C

#ifndef RECOVERED_EVENT_EXIT_CPP
#define RECOVERED_EVENT_EXIT_CPP

class classEFC_SYS_COMMON {
public:
    void quit(unsigned int type, int no);
};

class classMESSAGE {
public:
    int reset(void);
};

class classBGM_TASK {
public:
    void bgm_play_end(unsigned char no, unsigned char mode, float time);
};

class classSAVEDATA {
public:
    void set_scene_no(unsigned short scene, unsigned short sub);
};

class classEVENT {
public:
    unsigned char _pad_0[0x284];
    unsigned int mFlag;             // +0x284
    unsigned char _pad_288[0x290 - 0x288];
    unsigned char mRno;             // +0x290
    unsigned char _pad_291[0x296 - 0x291];
    short mBgm_no0;                 // +0x296
    short mBgm_no1;                 // +0x298
    void event_exit(void);
};

extern classEFC_SYS_COMMON DAT_004e7490;
extern classMESSAGE DAT_004f0830;
extern classBGM_TASK DAT_00555680;
extern classSAVEDATA DAT_00551c00;
extern unsigned int DAT_004ea16c;
extern unsigned short DAT_004be2e6;
extern unsigned short DAT_004be2ea;
extern unsigned short DAT_004be2ec;
extern unsigned char DAT_004be2f5;
extern unsigned char DAT_004be2f6;
extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be2f9;
extern unsigned char DAT_004be2fa;

void classEVENT::event_exit(void)
{
    DAT_004e7490.quit(2, -1);
    DAT_004f0830.reset();
    if (mBgm_no0 >= 0) {
        DAT_00555680.bgm_play_end(1, 1, 0.1f);
    }
    if (mBgm_no1 >= 0) {
        DAT_00555680.bgm_play_end(2, 1, 0.1f);
    }
    DAT_00555680.bgm_play_end(3, 1, 0.1f);
    if (mFlag & 0x20) {
        DAT_004ea16c |= 0x1000000;
    } else if (mFlag & 0x40) {
        DAT_004ea16c |= 0x8000;
    } else if (mFlag & 0x80) {
        DAT_004ea16c |= 0x1000;
    } else if (mFlag & 0x100) {
        DAT_004ea16c |= 0x80;
    } else if (mFlag & 0x2000) {
        DAT_004ea16c |= 0x20;
    } else if (mFlag & 0x10000) {
        DAT_004be2f8 = 5;
        DAT_004be2f9 = 10;
        DAT_004be2ea = 0xffff;
        DAT_004ea16c |= 0x800;
    } else if (mFlag & 0x1000) {
        DAT_004be2f8 = 5;
        DAT_004be2f9 = 8;
        DAT_004be2ea = 0xffff;
        DAT_004ea16c |= 0x800;
    } else if (mFlag & 0x200) {
        DAT_004be2f9 = 0;
        DAT_004be2f8 = 5;
        DAT_004be2ea = 0xffff;
        DAT_004ea16c |= 0x800;
    } else if (mFlag & 0x400) {
        DAT_004be2ea = DAT_004be2ec;
        if (DAT_004be2ec != 0xffff) {
            DAT_004be2f5 = DAT_004be2f6;
            DAT_00551c00.set_scene_no(DAT_004be2ec, DAT_004be2e6);
            DAT_004ea16c |= 0x1000000;
        } else {
            DAT_004be2f8 = 0;
            DAT_004ea16c |= 0x800;
            DAT_004be2fa = 1;
        }
    }
    mRno++;
}

#endif
