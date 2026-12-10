// Recovered from c_game_task.cpp: game_clear_check at 0x140c10, 1276 bytes.
// fable2 clean C

// Recovered from game_task.cpp: classGAME_TASK::game_clear_check at 0x140c10, 1276 bytes.
// Decides how the running area ends: soft reset, the result already latched
// in the clear type, or one of the game flags (area clear, next scene,
// retry, game over, continue). Sets the task step and returns 1 to leave
// the game loop, -1 to restart it and 0 to keep going.

#ifndef RECOVERED_GAME_CLEAR_CHECK_CPP
#define RECOVERED_GAME_CLEAR_CHECK_CPP

class classEFC_SYS_COMMON;
class classMESSAGE;
class classSAVEDATA;

class classGAME_TASK {
public:
    unsigned char _pad_0[1];
    unsigned char mRno1;           // +0x1
    unsigned char mRno2;           // +0x2
    unsigned char _pad_3[5];
    unsigned char m8;              // +0x8
    int game_clear_check(void);
};

extern unsigned int DAT_004ea168;
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_004ea14b;
extern unsigned int DAT_004bd2ec;
extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be2f9;
extern unsigned char DAT_004be2fa;
extern short DAT_004be2e0;
extern short DAT_004be2e2;
extern short DAT_004be2e4;
extern unsigned short DAT_004be2e8;
extern unsigned char DAT_004be2f4;
extern unsigned char DAT_004be2f5;
extern unsigned char DAT_00551413;
extern unsigned char DAT_00552657;
extern unsigned char DAT_00552508[];
extern classSAVEDATA DAT_00551c00;
extern classEFC_SYS_COMMON DAT_004e7490;
extern classMESSAGE DAT_004f0830;

extern "C" void set_scene_no(classSAVEDATA *, unsigned short, unsigned short);
extern "C" void *memset(void *, int, unsigned int);
extern "C" void quit(classEFC_SYS_COMMON *, unsigned int, int);
extern "C" int queue_update(classMESSAGE *, short, unsigned char);

static inline int soft_reset_check(void)
{
    int ret = 0;

    if (!(DAT_004ea168 & 0x1000) && !(DAT_004ea16c & 0x40000000) &&
        (DAT_004bd2ec & 0xf09) == 0xf09 && !(DAT_004ea16c & 0x800)) {
        DAT_004be2f8 = 0;
        DAT_004ea16c |= 0x800;
        DAT_004be2fa = 1;
        DAT_00551413 &= 0xd1;
        ret = -1;
    }
    return ret;
}

int classGAME_TASK::game_clear_check(void)
{
    int ret;

    ret = 0;
    if (m8 == 0) {
    if (soft_reset_check()) {
        return -1;
    }
    if (DAT_004ea16c & 0x800) {
        if (DAT_004be2f8 == 2 || DAT_004be2f8 == 0 || DAT_004be2f8 == 9 || DAT_004be2f8 == 13) {
            DAT_004ea14b = 1;
            mRno1 = 2;
            mRno2 = 0;
            ret = 1;
        } else if (DAT_004be2f8 == 5) {
            switch (DAT_004be2f9) {
            case 1:
            case 5:
            case 6:
            case 7:
                break;
            default:
                switch (DAT_004be2f9) {
                case 0:
                case 2:
                case 3:
                case 4:
                case 8:
                case 10:
                    mRno1 = 2;
                    mRno2 = 3;
                    DAT_004ea14b = 1;
                    ret = 1;
                    break;
                case 1:
                case 5:
                case 6:
                case 7:
                case 9:
                    break;
                }
                break;
            }
        } else if (DAT_004be2f8 == 8) {
            mRno1 = 2;
            mRno2 = 1;
            DAT_004be2fa = 1;
            DAT_004ea14b = 1;
            ret = 1;
        } else if (DAT_004be2f8 == 13) {
            mRno1 = 2;
            mRno2 = 3;
            ret = 1;
        }
    } else if (DAT_004ea16c & 0x1000000) {
        mRno1 = 2;
        mRno2 = 1;
        DAT_004be2f8 = 3;
        DAT_004be2fa = 1;
        DAT_004ea14b = 1;
        set_scene_no(&DAT_00551c00, DAT_004be2e8, DAT_004be2e0);
        if (DAT_004be2e2 >= 0) {
            set_scene_no(&DAT_00551c00, DAT_004be2e8, DAT_004be2e2);
            DAT_004be2e2 = -1;
        }
        ret = 1;
    } else if (DAT_004ea16c & 0x8000) {
        mRno1 = 2;
        mRno2 = 2;
        DAT_004ea168 &= ~0x400;
        memset(DAT_00552508, 0, 32);
        DAT_004ea16c &= ~0x8000;
        if (DAT_004be2e4 >= 0) {
            DAT_004be2e0 = DAT_004be2e4;
            DAT_004be2e4 = -1;
        } else {
            DAT_004be2e0++;
        }
        DAT_004be2f4 = DAT_004be2f5;
        if (DAT_004be2f5 == 0xff) {
            DAT_00552657 = 1;
        }
        set_scene_no(&DAT_00551c00, DAT_004be2e8, DAT_004be2e0);
        quit(&DAT_004e7490, 0xa0cc01, -1);
        DAT_004be2fa = 1;
        DAT_004ea14b = 1;
        queue_update(&DAT_004f0830, -1, 255);
        ret = 1;
    } else if (DAT_004ea16c & 0x1000) {
        mRno1 = 2;
        mRno2 = 1;
        DAT_004be2f8 = 7;
        DAT_004be2e0++;
        set_scene_no(&DAT_00551c00, DAT_004be2e8, DAT_004be2e0);
        DAT_004be2fa = 1;
        DAT_004ea14b = 1;
        ret = 1;
    } else if (DAT_004ea16c & 0x80) {
        mRno1 = 2;
        mRno2 = 1;
        DAT_004be2f8 = 6;
        set_scene_no(&DAT_00551c00, DAT_004be2e8, DAT_004be2e0);
        DAT_004be2fa = 1;
        DAT_004ea14b = 1;
        ret = 1;
    } else if (DAT_004ea16c & 0x20) {
        mRno1 = 2;
        mRno2 = 3;
        DAT_004be2f8 = 5;
        DAT_004be2f9 = 4;
        DAT_004be2e0++;
        set_scene_no(&DAT_00551c00, DAT_004be2e8, DAT_004be2e0);
        ret = -1;
    }
    }
    return ret;
}

#endif
