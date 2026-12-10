// Recovered from area031.cpp: area031_main at 0x397360, 1096 bytes.
// fable2 clean C

// Recovered from area031.cpp: area031_main at 0x397360, 1096 bytes.
// Area 031 state switch. Each round has an entry scene (2, 5, 8, 11, 14)
// that moves to the play scene, saves it and shows message 20, a play scene
// that runs area031_check_sub, and a link scene (4, 7, 10, 13) that clears
// the round flags and starts the next round. Scene 16 ends the area.

#ifndef RECOVERED_AREA031_MAIN_CPP
#define RECOVERED_AREA031_MAIN_CPP

class classAREA {
public:
    unsigned char mRno;
};

class classSAVEDATA {
public:
    void set_scene_no(unsigned short stage, unsigned short scene);
};

class classMESSAGE {
public:
    void set(short no, unsigned char, unsigned int);
};

class classSYSTEM {
public:
    unsigned char _p[0x2c];
    unsigned int mStatus_flg;
};

extern classMESSAGE DAT_004f0830;
extern classSYSTEM DAT_004ea140;
struct AREA_WORK {
    short mScene_no;                // +0x00
    unsigned char _p2[6];
    unsigned short mStage_no;       // +0x08
    short mNext_no;                 // +0x0a
    unsigned char _pc[8];
    unsigned char mFlag0;           // +0x14
    unsigned char mFlag1;           // +0x15
};

extern AREA_WORK DAT_004be2e0;
extern classSAVEDATA DAT_00551c00;

void area031_check_sub(classAREA *pArea);

static inline void area031_round(classAREA *pArea, int entry)
{
    if (pArea->mRno == 0) {
        pArea->mRno++;
    } else if ((pArea->mRno & 0xff) == 1) {
        if (DAT_004be2e0.mScene_no == entry) {
            DAT_004be2e0.mScene_no = entry + 1;
            DAT_00551c00.set_scene_no(DAT_004be2e0.mStage_no, DAT_004be2e0.mScene_no);
            DAT_004f0830.set(20, 255, 0);
        }
        pArea->mRno++;
    } else if ((pArea->mRno & 0xff) == 2) {
        area031_check_sub(pArea);
    }
}

void area031_main(classAREA *pArea)
{
    switch (DAT_004be2e0.mScene_no) {
    case 2:
    case 3:
        area031_round(pArea, 2);
        break;
    case 4:
        DAT_004be2e0.mFlag1 = 0;
        DAT_004be2e0.mFlag0 = 0;
        DAT_004be2e0.mScene_no = 5;
        break;
    case 5:
    case 6:
        area031_round(pArea, 5);
        break;
    case 7:
        DAT_004be2e0.mFlag1 = 0;
        DAT_004be2e0.mFlag0 = 0;
        DAT_004be2e0.mScene_no = 8;
        break;
    case 8:
    case 9:
        area031_round(pArea, 8);
        break;
    case 10:
        DAT_004be2e0.mFlag1 = 0;
        DAT_004be2e0.mFlag0 = 0;
        DAT_004be2e0.mScene_no = 11;
        break;
    case 11:
    case 12:
        area031_round(pArea, 11);
        break;
    case 13:
        DAT_004be2e0.mFlag1 = 0;
        DAT_004be2e0.mFlag0 = 0;
        DAT_004be2e0.mScene_no = 14;
        break;
    case 14:
    case 15:
        area031_round(pArea, 14);
        break;
    case 16:
        DAT_004be2e0.mFlag1 = 0;
        DAT_004be2e0.mNext_no = 101;
        DAT_004ea140.mStatus_flg |= 0x1000000;
        break;
    }
}

#endif
