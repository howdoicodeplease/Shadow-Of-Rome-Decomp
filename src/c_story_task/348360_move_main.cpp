// Recovered from c_story_task.cpp: move_main at 0x348360, 1760 bytes.
// clean C; jump table 0x4a1630

#ifndef RECOVERED_MOVE_MAIN_CPP
#define RECOVERED_MOVE_MAIN_CPP

// Recovered from c_story_task.cpp: classSTORY_TASK::move_main at 0x348360, 1760 bytes.
// The story screen sequence: fades the picture and its three caption sprites
// in one after another, cross-fades to the text page, waits for the button,
// fades out and shows the closing message. Then draws the page text, sets the
// sprite colours and enters the screen.

#ifndef RECOVERED_STORY_TASK_MOVE_MAIN_CPP
#define RECOVERED_STORY_TASK_MOVE_MAIN_CPP

class classTEX_HANDLE;

class classMESSAGE {
public:
    int queue(short, unsigned char, unsigned int);
    int set(short, unsigned char, unsigned int);
    short mess_print(unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
};

class classFADE_TASK {
public:
    unsigned int fade_check();
    int fade_out(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
    int fade_in(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
};

class classANM_SPR {
public:
    int work_set(int no, unsigned int id, int x, int y, int z, int pri, unsigned int col, int sx, int sy);
    int get_work_seq_attr(int);
    int set_work_rgba(unsigned char, unsigned int);
    int work_move(int);
};

struct STORY_SPR_POS {
    int z;
    int pri;
};

extern classMESSAGE DAT_004f0830;
extern classFADE_TASK DAT_00503b40;
extern unsigned int DAT_004bd318;
extern unsigned int DAT_004bd2f4;
extern unsigned int DAT_004ea170;
extern signed char DAT_004be300;
extern short DAT_004f5742;
extern int DAT_004f579c;
extern unsigned char DAT_00551404;
extern unsigned char DAT_0055140f;
extern STORY_SPR_POS DAT_004a1590[4];
extern unsigned short DAT_004a15b0[];
extern unsigned short DAT_004a15d0[];

void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
void sevol_clear(void);

class classSTORY_TASK {
public:
    unsigned char m0;
    unsigned char m1;               // +0x1
    unsigned char m2;               // +0x2
    unsigned char m3;
    unsigned char m4;               // +0x4
    char pad5[3];
    classTEX_HANDLE *m8;
    classTEX_HANDLE *mc;
    classTEX_HANDLE *m10;           // +0x10
    char pad14[4];
    classANM_SPR m18;               // +0x18
    char pad19[0xfc4 - 0x19];
    unsigned char mfc4;             // +0xfc4
    unsigned char mfc5;             // +0xfc5
    unsigned short mfc6;            // +0xfc6
    unsigned short mfc8;            // +0xfc8
    char padfca[2];
    unsigned int mfcc;              // +0xfcc
    char padfd0[4];
    int mfd4;                       // +0xfd4
    int mfd8;                       // +0xfd8
    int mfdc;                       // +0xfdc
    int mfe0;                       // +0xfe0

    void screen_entry();
    void move_main();
};

void classSTORY_TASK::move_main()
{
    unsigned int trg = DAT_004bd318;
    unsigned int on = DAT_004bd2f4;

    if (!(DAT_004ea170 & 0x800000)) {
        switch (m2) {
        case 0:
            if (m10) {
                mfcc |= 4;
                mfc5 = 128;
                mfd4 = m18.work_set(0, 0, 0, 0, DAT_004a1590[2].z, DAT_004a1590[2].pri, 0x80808080, 256, 256);
                m2++;
                mfc6 = 1;
            } else {
                mfc5 = 0;
                m2 = 6;
            }
            break;
        case 1:
            if (!DAT_00503b40.fade_check()) {
                mfc6 = 60;
                m2++;
            }
            break;
        case 2:
            if (--mfc6 == 0) {
                mfe0 = m18.work_set(3, 0, 0, 0, DAT_004a1590[2].z, DAT_004a1590[2].pri, 0x80808080, 256, 256);
                m2++;
            }
            break;
        case 3:
            if (m18.get_work_seq_attr(mfe0) & 8) {
                mfd8 = m18.work_set(1, 0, 0, 0, DAT_004a1590[1].z, DAT_004a1590[1].pri, 0x80808080, 256, 256);
                m2++;
                se_call(0x1150c00, (unsigned int)this, 0, 0, 0, 0);
            }
            break;
        case 4:
            if (m18.get_work_seq_attr(mfd8) & 8) {
                mfdc = m18.work_set(2, 0, 0, 0, DAT_004a1590[0].z, DAT_004a1590[0].pri, 0x80808080, 256, 256);
                mfc6 = 90;
                m2++;
                se_call(0x150c00, (unsigned int)this, 0, 0, 0, 0);
            }
            break;
        case 5:
            if (--mfc6 == 0) {
                m2++;
            }
            break;
        case 6:
            mfcc |= 1;
            m2++;
            break;
        case 7:
            if (!DAT_00503b40.fade_check()) {
                m2++;
            }
            break;
        case 8:
            if (mfc4 == 128) {
                mfc5 = 0;
                mfcc &= ~4;
                m2++;
            } else {
                mfc4 += 2;
                if (mfc5 < 2) {
                    mfc5 = 0;
                } else {
                    mfc5 -= 2;
                }
            }
            break;
        case 9:
            DAT_004f0830.queue(DAT_004be300 + 1, 255, 0);
            mfc8 = 120;
            mfcc |= 8;
            m2++;
            break;
        case 10:
            if (mfc8 == 0) {
                if (trg & 1) {
                    se_call(0x4000400, (unsigned int)this, 0, 0, 0, 0);
                    DAT_00503b40.fade_out(60, 0, 0, 255, 0xfffffd);
                    m4 = 1;
                    m2++;
                }
            } else {
                mfc8--;
            }
            break;
        case 11:
            if (!DAT_00503b40.fade_check()) {
                mfcc = 0;
                if (DAT_004a15b0[DAT_004be300]) {
                    if (DAT_004f5742) {
                        DAT_004f579c = 1;
                    }
                    DAT_00503b40.fade_in(1, 0, 0, 255, 0xfffffd);
                    DAT_004f0830.set(DAT_004a15b0[DAT_004be300], DAT_0055140f ? 7 : 6, (DAT_00551404 != 1 ? 153 : 136) | 0xc00);
                    m2++;
                } else {
                    m2 += 2;
                }
            }
            break;
        case 12:
            if (DAT_004f5742 == 0) {
                m4 = 0;
                m2++;
            }
            break;
        default:
            m1 = 2;
            m2 = 0;
            sevol_clear();
            break;
        }
        if (on & 8) {
            m1 = 2;
            m2 = 0;
            sevol_clear();
        }
    }
    if (DAT_004a15d0[DAT_004be300] != 0 && m2 > 7 && m2 < 12) {
        DAT_004f0830.mess_print(DAT_004a15d0[DAT_004be300], DAT_0055140f ? 7 : 6, 256, 200,
                                (DAT_00551404 != 1 ? 135 : 118) | 0x2002000, 0xfffffc, mfc4 >> 1);
    }
    m18.set_work_rgba(mfd4, (mfc5 << 24) | 0x808080);
    m18.set_work_rgba(mfd8, (mfc5 << 24) | 0x808080);
    m18.set_work_rgba(mfdc, (mfc5 << 24) | 0x808080);
    m18.set_work_rgba(mfe0, (mfc5 << 24) | 0x808080);
    m18.work_move(-1);
    screen_entry();
}

#endif

#endif
