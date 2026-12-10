// Recovered from emf3.cpp: emf3_escape_bird at 0x3bc7d0, 832 bytes.
// group3 clean C

#ifndef RECOVERED_EMF3_ESCAPE_BIRD_CPP
#define RECOVERED_EMF3_ESCAPE_BIRD_CPP

struct EMF3_MOT_TBL {
    unsigned short mNo;             // +0x0
    unsigned short mNo_hi;          // +0x2
    unsigned int mBlend;            // +0x4
    unsigned long mCondition;       // +0x8
};

struct EMF3_ESC_POS {
    float x;                        // +0x0
    float z;                        // +0x4
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void motion_set(int no, unsigned int blend);
};

struct EMF3_FREE {
    unsigned char _pad_0[0xe];
    short mTimer;                   // +0xe
    unsigned char _pad_10[2];
    unsigned char mEsc_no;          // +0x12
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x17];
    unsigned char mAct_rno;         // +0x17
    unsigned char _pad_18[8];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x68];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x168];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x519];
    unsigned char mEmnpc_rno1;      // +0x739
    unsigned char _pad_73a[0x266];
    EMF3_FREE mFree;                // +0x9a0
};

extern EMF3_MOT_TBL DAT_00484c30[];
extern EMF3_ESC_POS DAT_004b1868[] __attribute__((section(".sdata")));

extern "C" float sqrtf(float);
int Dir_get(float x0, float z0, float x1, float z1);
int Dir_move(short *pDir, short target, short spd);

void emf3_escape_bird(classEMNPC_EX *pEm)
{
    EMF3_FREE *pFree;
    EMF3_MOT_TBL *mot_tbl;
    float dist;
    unsigned char tbl_no;

    pFree = &pEm->mFree;

    switch (pEm->mAct_rno) {
    case 0:
        tbl_no = 1;
        mot_tbl = &DAT_00484c30[tbl_no];
        pEm->mCondition |= mot_tbl->mCondition;
        pEm->mpMotion->motion_set(mot_tbl->mNo | (mot_tbl->mNo_hi << 8), mot_tbl->mBlend);
        pFree->mTimer = 240;
        pFree->mEsc_no = 0;
        pEm->mAct_rno++;
        break;
    case 1:
        tbl_no = 1;
        mot_tbl = &DAT_00484c30[tbl_no];
        pEm->mCondition |= mot_tbl->mCondition;
        if (pFree->mTimer > 0) {
            pFree->mTimer--;
        } else {
            pEm->mAct_rno = 3;
            return;
        }
        dist = sqrtf((pEm->mPos[0] - DAT_004b1868[pFree->mEsc_no].x) * (pEm->mPos[0] - DAT_004b1868[pFree->mEsc_no].x)
                   + (pEm->mPos[2] - DAT_004b1868[pFree->mEsc_no].z) * (pEm->mPos[2] - DAT_004b1868[pFree->mEsc_no].z));
        if (dist < 100.0f) {
            pEm->mAct_rno++;
        }
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->motion_set(mot_tbl->mNo | (mot_tbl->mNo_hi << 8), mot_tbl->mBlend);
        }
        Dir_move(&pEm->mDir_y, (short)Dir_get(pEm->mPos[0], pEm->mPos[2], DAT_004b1868[pFree->mEsc_no].x, DAT_004b1868[pFree->mEsc_no].z), 40);
        break;
    case 2:
        if (pFree->mTimer > 0) {
            pFree->mTimer--;
        } else {
            pEm->mAct_rno++;
            return;
        }
        tbl_no = 1;
        mot_tbl = &DAT_00484c30[tbl_no];
        pEm->mCondition |= mot_tbl->mCondition;
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->motion_set(mot_tbl->mNo | (mot_tbl->mNo_hi << 8), mot_tbl->mBlend);
        }
        break;
    case 3:
        tbl_no = 2;
        mot_tbl = &DAT_00484c30[tbl_no];
        pEm->mCondition |= mot_tbl->mCondition;
        pEm->mpMotion->motion_set(mot_tbl->mNo | (mot_tbl->mNo_hi << 8), mot_tbl->mBlend);
        pFree->mTimer = 480;
        pEm->mAct_rno++;
        break;
    case 4:
        tbl_no = 2;
        mot_tbl = &DAT_00484c30[tbl_no];
        if (pFree->mTimer > 0) {
            pFree->mTimer--;
        } else {
            pEm->mEmnpc_rno1 = 1;
            return;
        }
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->motion_set(mot_tbl->mNo | (mot_tbl->mNo_hi << 8), mot_tbl->mBlend);
        }
        break;
    }
}

#endif
