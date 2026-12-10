// Recovered from em06.cpp: em06_start_wait at 0x2b5d90, 272 bytes.
// em06_start_wait matched (group2)

#ifndef RECOVERED_EM06_START_WAIT_CPP
#define RECOVERED_EM06_START_WAIT_CPP

// em06_start_wait at 0x2b5d90 (em06.cpp).

struct EM06_REF {
    unsigned char _pad_0[0x3c];
    short m3c;                      // +0x3c
};

struct EM06_OWNER {
    unsigned char _pad_0[0x3a4];
    EM06_REF * m3a4;                // +0x3a4
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x630];
    unsigned char mTask_rno[4];     // +0x630
    unsigned char _pad_634[0x698 - 0x634];
    unsigned char m698;             // +0x698
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x270];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x738 - 0x272];
    unsigned char mEmnpc_rno0;      // +0x738
    unsigned char mEmnpc_rno1;      // +0x739
    unsigned char mEmnpc_rno2;      // +0x73a
    unsigned char _pad_73b[0xa00 - 0x73b];
    classEM_CONTROLLER * mpCtrl;    // +0xa00
};

extern EM06_OWNER * DAT_004b1d84 __attribute__((section(".sdata")));
extern unsigned char DAT_004b1d7c __attribute__((section(".sdata")));
extern unsigned int DAT_004ec270;

#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

void em06_start_wait(classEMNPC_EX * pEm)
{
    classEM_CONTROLLER * pCtrl;
    short t;

    switch (pEm->mEmnpc_rno2) {
    case 0:
        pCtrl = pEm->mpCtrl;
        pCtrl->mTask_rno[0] = 7;
        pCtrl->mTask_rno[1] = 0;
        pCtrl->mTask_rno[2] = 0;
        pCtrl->mTask_rno[3] = 0;
        pCtrl->m698 = 0;
        pEm->mTimer0 = 200;
        pEm->mEmnpc_rno2 = 1;
        break;
    case 1:
        t = DAT_004b1d84->m3a4->m3c;
        if (t <= 180) {
            if (t == 180) {
                if (DAT_004b1d7c) {
                    pEm->mTimer0 = 180;
                } else {
                    pEm->mTimer0 = 180 - (RAND_STEP() & 0xf);
                }
            }
            if (--pEm->mTimer0 == 0) {
                if (DAT_004b1d7c) {
                    *(unsigned int *)&pEm->mEmnpc_rno0 = pEm->mEmnpc_rno0 + 0x300;
                } else {
                    *(unsigned int *)&pEm->mEmnpc_rno0 = pEm->mEmnpc_rno0 + 0x100;
                }
            }
        }
        break;
    }
}

#endif
