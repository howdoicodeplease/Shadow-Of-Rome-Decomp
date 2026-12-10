// Recovered from c_result_task.cpp: save_screen at 0x3dbae0, 712 bytes.
// big10 clean C

#ifndef RECOVERED_SAVE_SCREEN_CPP
#define RECOVERED_SAVE_SCREEN_CPP

// classRESULT_TASK::save_screen at 0x3dbae0: system save, or the story save
// with the next area set up first.

class classSAVELOAD;
class classSAVEDATA;
class classMESSAGE;

struct AREA_TBL {
    short m0;
    unsigned char m2;
    unsigned char m3;
    unsigned char _pad_4[6];
};

class classRESULT_TASK {
public:
    unsigned char mRno0;            // +0x0
    unsigned char mRno1;            // +0x1
    unsigned char mRno2;            // +0x2
    unsigned char mRno3;            // +0x3
    unsigned char _pad_4[0xc8 - 4];
    unsigned int mFlag;             // +0xc8
    unsigned int mcc;               // +0xcc
    void save_screen(void);
};

extern char DAT_00558580;
extern char DAT_00551c00;
extern char DAT_004f0830;
extern unsigned char DAT_004be318;
extern unsigned char DAT_004be319;
extern signed char DAT_004be2ff;
extern unsigned char DAT_004be2fe;
extern signed char DAT_00552668;
extern AREA_TBL DAT_004af040[];
extern unsigned char DAT_0055140f;
extern short DAT_004f573e;

#define SAVELOAD ((classSAVELOAD *)&DAT_00558580)
#define SAVEDATA ((classSAVEDATA *)&DAT_00551c00)
#define MESSAGE ((classMESSAGE *)&DAT_004f0830)

extern "C" int sys_save(classSAVELOAD *);
extern "C" int save(classSAVELOAD *, int);
extern "C" void pl_change(classSAVEDATA *, unsigned char, unsigned char);
extern "C" void set_next_area(classSAVEDATA *, signed char, unsigned char, short, unsigned char, unsigned char);
extern "C" void queue(classMESSAGE *, short, unsigned char, unsigned int);

void classRESULT_TASK::save_screen(void)
{
    if (DAT_004be318 == 6) {
        if (sys_save(SAVELOAD)) {
            mRno1 = 2;
            mRno2 = 0;
            mRno3 = 0;
        }
    } else if (DAT_004be319) {
        switch (mRno3) {
        case 0:
            if (mcc) {
                mRno3 = 1;
            } else {
                mRno3 = 2;
            }
            break;
        case 1:
            if (sys_save(SAVELOAD)) mRno3 = 2;
            break;
        case 2:
            DAT_004be319 = 0;
            mRno1 = 2;
            mRno2 = 0;
            mRno3 = 0;
            break;
        }
    } else {
    switch (mRno3) {
    case 0:
        if (DAT_004be2ff && !(mFlag & 0x10)) {
            mRno3++;
            if (mFlag & 2) {
                pl_change(SAVEDATA, 16, 0);
            } else if (mFlag & 4) {
                pl_change(SAVEDATA, 0, 0);
            }
            set_next_area(SAVEDATA, DAT_00552668, 0, DAT_004af040[DAT_004be2fe].m0,
                          DAT_004af040[DAT_004be2fe].m2, DAT_004af040[DAT_004be2fe].m3);
            queue(MESSAGE, 736, DAT_0055140f ? 3 : 0, 0);
        } else {
            mRno3 += 3;
        }
        break;
    case 1:
        switch (DAT_004f573e) {
        case 1:
            mRno3++;
            break;
        case 2:
            mRno3 += 2;
            break;
        }
        break;
    case 2:
        if (save(SAVELOAD, 1)) mRno3++;
        break;
    case 3:
        if (mFlag & 1) {
            mRno2++;
            mRno3 = 0;
        } else {
            mRno1 = 2;
            mRno2 = 0;
            mRno3 = 0;
        }
        break;
    }
    }
}

#endif
