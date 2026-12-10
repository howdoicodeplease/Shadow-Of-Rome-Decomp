// Recovered from area010.cpp: area010_tutrial0 at 0x243eb0, 916 bytes.

#ifndef RECOVERED_AREA010_TUTRIAL0_CPP
#define RECOVERED_AREA010_TUTRIAL0_CPP

// Draft for area010_tutrial0 at 0x243eb0, 916 bytes.

class classCHARACTER_BASE {
public:
    unsigned char _pad_0[2];
    unsigned char mType;            // +0x2
    unsigned char _pad_3[0x1d];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x4c0];
    unsigned long mAct;             // +0x4e8
    unsigned char _pad_4f0[0x2c];
    classCHARACTER_BASE *mpTarget;  // +0x51c
    unsigned char _pad_520[0x100 - 0x0];
    signed char mAttack_no;         // +0x620
};

class classAREA {
public:
    unsigned char mRno0;            // +0x0
    unsigned char mRno1;            // +0x1
    unsigned char _pad_2[8];
    short mTimer;                   // +0xa
    unsigned char _pad_c[8];
    unsigned char mRno2;            // +0x14
    unsigned char mTimer2;          // +0x15
    unsigned char mRno3;            // +0x16
    unsigned char mTimer3;          // +0x17
};

extern classCHARACTER_BASE *DAT_004e6e60;
extern unsigned int DAT_00552548;
extern unsigned char DAT_004f0830[];
extern unsigned char DAT_0055f830[];

extern "C" int area_jump_req_set(classAREA *, unsigned char, unsigned short, unsigned char, unsigned char);
extern "C" int set__12classMESSAGEFsUcUi(void *, short, unsigned char, unsigned int);
extern "C" int queue__12classMESSAGEFsUcUi(void *, short, unsigned char, unsigned int);
extern "C" int all_kill_check__14classCOLOSSEUMFi(void *, int);
extern "C" int work_cond_check__13classWORK_MANFiUli(void *, int, unsigned long, int);
extern unsigned char DAT_004e69e0[];

void area010_tutrial0(classAREA *pArea)
{
    classCHARACTER_BASE *pPl = DAT_004e6e60;
    classCHARACTER_BASE *pEm;

    if (!pArea->mRno0) {
        if (pArea->mRno1 == 0) {
            pArea->mRno1++;
            pArea->mTimer = 2;
        } else if (--pArea->mTimer == 0) {
            pArea->mRno0++;
            pArea->mRno1 = 0;
            set__12classMESSAGEFsUcUi(DAT_004f0830, 31, 255, 0);
        }
    } else if ((unsigned char)pArea->mRno0 == 1) {
        pEm = pPl->mpTarget;
        if (work_cond_check__13classWORK_MANFiUli(DAT_004e69e0, 2, 0x8000, 1)) {
            DAT_00552548 |= 0x800;
        }
        if (!(DAT_00552548 & 0x80)) {
            if (!pArea->mRno2) {
                if (pEm && (pEm->mType == 1 || pEm->mType == 3)) {
                    pArea->mRno2++;
                    pArea->mTimer2 = 10;
                    DAT_00552548 |= 0x100;
                }
            } else if (--pArea->mTimer2 == 0) {
                DAT_00552548 |= 0x80;
                set__12classMESSAGEFsUcUi(DAT_004f0830, 32, 255, 0);
                queue__12classMESSAGEFsUcUi(DAT_004f0830, 33, 255, 0);
            }
        }
        if (!(DAT_00552548 & 0x100)) {
            if (!pArea->mRno3) {
                if (pEm && pEm->mType == 2) {
                    pArea->mRno3++;
                    pArea->mTimer3 = 10;
                    DAT_00552548 |= 0x80;
                }
            } else if (--pArea->mTimer3 == 0) {
                DAT_00552548 |= 0x100;
                set__12classMESSAGEFsUcUi(DAT_004f0830, 33, 255, 0);
                queue__12classMESSAGEFsUcUi(DAT_004f0830, 32, 255, 0);
            }
        }
        if (!(DAT_00552548 & 0x400) && work_cond_check__13classWORK_MANFiUli(DAT_004e69e0, 2, 32, 1)) {
            DAT_00552548 |= 0x400;
            set__12classMESSAGEFsUcUi(DAT_004f0830, 34, 255, 0);
        }
        if (!(DAT_00552548 & 0x200) && work_cond_check__13classWORK_MANFiUli(DAT_004e69e0, 2, 8, 1)
            && work_cond_check__13classWORK_MANFiUli(DAT_004e69e0, 2, 0x100000000, 1)) {
            DAT_00552548 |= 0x200;
            set__12classMESSAGEFsUcUi(DAT_004f0830, 22, 255, 0);
        }
        if (all_kill_check__14classCOLOSSEUMFi(DAT_0055f830, 1)) {
            if (DAT_00552548 & 0x800) {
                area_jump_req_set(pArea, 5, 16, 0, 5);
            } else {
                area_jump_req_set(pArea, 5, 16, 0, 6);
            }
        }
    }
}

#endif
