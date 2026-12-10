// Recovered from area010.cpp: area010_tutrial3 at 0x2438e0, 344 bytes.
// inline_miner clean C

#ifndef RECOVERED_AREA010_TUTRIAL3_CPP
#define RECOVERED_AREA010_TUTRIAL3_CPP

// area010_tutrial3 at 0x2438e0 (area010.cpp), rewritten from the kit and tutrial2.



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
extern int DAT_004ff5b8;
extern int DAT_004ff5bc;
extern unsigned char DAT_004f0830[];
extern unsigned char DAT_0055f830[];

extern "C" int area_jump_req_set(classAREA *, unsigned char, unsigned short, unsigned char, unsigned char);
extern "C" int set__12classMESSAGEFsUcUi(void *, short, unsigned char, unsigned int);
extern "C" int all_kill_check__14classCOLOSSEUMFi(void *, int);
extern "C" int work_cond_check__13classWORK_MANFiUli(void *, int, unsigned long, int);
extern unsigned char DAT_004e69e0[];

void area010_tutrial3(classAREA *pArea)
{
    classCHARACTER_BASE *pPl = DAT_004e6e60;

    if (!pArea->mRno0) {
        if (pArea->mRno1 == 0) {
            pArea->mRno1++;
            pArea->mTimer = 2;
        } else if (--pArea->mTimer == 0) {
            pArea->mRno0++;
            pArea->mRno1 = 0;
            set__12classMESSAGEFsUcUi(DAT_004f0830, 25, 255, 0);
        }
    } else if ((unsigned char)pArea->mRno0 == 1) {
        if ((DAT_004ff5b8 >= DAT_004ff5bc) != 0 && (pPl->mCondition & 0x2000000)) {
            pArea->mRno0++;
            DAT_00552548 |= 0x10;
        }
    }
    if (all_kill_check__14classCOLOSSEUMFi(DAT_0055f830, 1)) {
        if (DAT_00552548 & 0x10) {
            area_jump_req_set(pArea, 5, 16, 0, 22);
        } else {
            area_jump_req_set(pArea, 5, 16, 0, 21);
        }
    }
}

#endif
