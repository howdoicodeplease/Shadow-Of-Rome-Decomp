// Recovered from em06.cpp: Em06_move at 0x2b5ea0, 360 bytes.
// exact; packed rno word store (rno0 & 0xff) + 0x400

#ifndef RECOVERED_EM06_MOVE_CPP
#define RECOVERED_EM06_MOVE_CPP

// Em06_move (0x2b5ea0): picks the em06 routine on the first frame, then
// runs the think table and the controller move table.

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x630];
    unsigned char mRno0;                // +0x630
    unsigned char mRno1;                // +0x631
    unsigned char mRno2;                // +0x632
    unsigned char mRno3;                // +0x633
    unsigned char _pad_634[0x698 - 0x634];
    unsigned char m698;                 // +0x698
};

class EM06_INFO {
public:
    unsigned char _pad_0[0x18];
    int m18;                            // +0x18
    unsigned char _pad_1c[0x2c - 0x1c];
    signed char m2c;                    // +0x2c
};

class EM06_OBJ {
public:
    unsigned char _pad_0[0x3a4];
    EM06_INFO *mpInfo;                  // +0x3a4
};

class EM06_FREE {
public:
    EM06_OBJ *mpObj;                    // +0x00
    unsigned char _pad_4[0xa - 4];
    short mTimer;                       // +0x0a
    unsigned char _pad_c[0x18 - 0xc];
    int m18;                            // +0x18
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x382];
    short m382;                         // +0x382
    unsigned char _pad_384[0x514 - 0x384];
    int m514;                           // +0x514
    unsigned char _pad_518[0x738 - 0x518];
    unsigned char mEmnpc_rno0;          // +0x738
    unsigned char mEmnpc_rno1;          // +0x739
    unsigned char _pad_73a[0x9a0 - 0x73a];
    EM06_FREE mFree;                    // +0x9a0
    unsigned char _pad_9bc[0xa00 - 0x9a0 - sizeof(EM06_FREE)];
    classEM_CONTROLLER *mpCtrl;         // +0xa00
};

extern unsigned char DAT_004b1d7c __attribute__((section(".sdata")));
extern void (*DAT_00465580[])(classEMNPC_EX *);
extern void (*DAT_004655a0[])(classEMNPC_EX *, classEM_CONTROLLER *);

void Em06_move(classEMNPC_EX *pEm)
{
    EM06_FREE *pFree;
    classEM_CONTROLLER *pEmctrl = pEm->mpCtrl;

    pEm->m514 = pEm->mFree.mpObj->mpInfo->m18;
    pFree = &pEm->mFree;
    if (pFree->mTimer) {
        pFree->mTimer--;
    }
    if (pEm->mEmnpc_rno0 == 0) {
        if (DAT_004b1d7c) {
            if (pEm->mFree.mpObj->mpInfo->m2c && pFree->m18) {
                *(unsigned int *)&pEm->mEmnpc_rno0 = (pEm->mEmnpc_rno0 & 0xff) + 0x400;
            } else {
                *(unsigned int *)&pEm->mEmnpc_rno0 = (pEm->mEmnpc_rno0 & 0xff) + 0x300;
            }
        } else if (pEm->m382 < 0) {
            *(unsigned int *)&pEm->mEmnpc_rno0 = (pEm->mEmnpc_rno0 & 0xff) + 0x600;
            {
                classEM_CONTROLLER *pCtrl = pEm->mpCtrl;
                pCtrl->mRno0 = 10;
                pCtrl->mRno1 = 0;
                pCtrl->mRno2 = 0;
                pCtrl->mRno3 = 0;
                pCtrl->m698 = 0;
            }
        } else if (pEm->mFree.mpObj->mpInfo->m2c) {
            *(unsigned int *)&pEm->mEmnpc_rno0 = (pEm->mEmnpc_rno0 & 0xff) + 0x200;
        } else {
            *(unsigned int *)&pEm->mEmnpc_rno0 = (pEm->mEmnpc_rno0 & 0xff) + 0x100;
        }
        pEm->mEmnpc_rno0++;
    }
    DAT_00465580[pEm->mEmnpc_rno1](pEm);
    DAT_004655a0[pEmctrl->mRno0](pEm, pEmctrl);
}

#endif
