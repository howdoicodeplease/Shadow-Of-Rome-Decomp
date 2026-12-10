// Recovered from area010.cpp: area010_tutrial2 at 0x243a40, 580 bytes.

#ifndef RECOVERED_AREA010_TUTRIAL2_CPP
#define RECOVERED_AREA010_TUTRIAL2_CPP

// Draft for area010_tutrial2 at 0x243a40, 580 bytes.

class classCHARACTER_BASE {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x4c0];
    unsigned long mAct;             // +0x4e8
    unsigned char _pad_4f0[0x2c];
    classCHARACTER_BASE *mpTarget;  // +0x51c
    unsigned char _pad_520[0x100];
    signed char mAttack_no;         // +0x620
};

class classAREA {
public:
    unsigned char mRno0;            // +0x0
    unsigned char mRno1;            // +0x1
    unsigned char _pad_2[8];
    short mTimer;                   // +0xa
};

extern classCHARACTER_BASE *DAT_004e6e60;
extern unsigned int DAT_00552548;
extern unsigned char DAT_004f0830[];
extern unsigned char DAT_0055f830[];

extern "C" int area_jump_req_set(classAREA *, unsigned char, unsigned short, unsigned char, unsigned char);
extern "C" int set__12classMESSAGEFsUcUi(void *, short, unsigned char, unsigned int);
extern "C" int all_kill_check__14classCOLOSSEUMFi(void *, int);
extern "C" int work_cond_check__13classWORK_MANFiUli(void *, int, unsigned long, int);
extern unsigned char DAT_004e69e0[];

void area010_tutrial2(classAREA *pArea)
{
    classCHARACTER_BASE *pPl = DAT_004e6e60;

    if (!pArea->mRno0) {
        if (pArea->mRno1 == 0) {
            pArea->mRno1++;
            pArea->mTimer = 1;
        } else if (--pArea->mTimer == 0) {
            pArea->mRno0++;
            pArea->mRno1 = 0;
            set__12classMESSAGEFsUcUi(DAT_004f0830, 18, 255, 0);
        }
    } else if ((unsigned char)pArea->mRno0 == 1) {
        if (!(DAT_00552548 & 0x20) && work_cond_check__13classWORK_MANFiUli(DAT_004e69e0, 2, 8, 1)
            && work_cond_check__13classWORK_MANFiUli(DAT_004e69e0, 2, 0x100000000, 1)) {
            DAT_00552548 |= 0x20;
            set__12classMESSAGEFsUcUi(DAT_004f0830, 22, 255, 0);
        }
        if (!pArea->mRno1) {
            if (pPl->mCondition & 0x200000) {
                pArea->mRno1++;
                pArea->mTimer = 15;
            }
        } else if ((unsigned char)pArea->mRno1 == 1) {
            if (--pArea->mTimer == 0) {
                pArea->mRno1++;
                set__12classMESSAGEFsUcUi(DAT_004f0830, 19, 255, 0);
            }
        } else if (pPl->mCondition & 0x1000000) {
            pArea->mRno0++;
            pArea->mRno1 = 0;
            DAT_00552548 |= 8;
        }
    }
    if (all_kill_check__14classCOLOSSEUMFi(DAT_0055f830, 1)) {
        if (DAT_00552548 & 8) {
            area_jump_req_set(pArea, 5, 16, 0, 15);
        } else {
            area_jump_req_set(pArea, 5, 16, 0, 16);
        }
    }
}

#endif
