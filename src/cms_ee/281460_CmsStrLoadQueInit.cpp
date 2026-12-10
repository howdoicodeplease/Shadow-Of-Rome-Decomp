// Recovered from cms_ee.cpp: CmsStrLoadQueInit at 0x281460, 324 bytes.
// big10 clean C

// Recovered from CmsStrLoadQueInit at 0x281460, 324 bytes.
// Resets the four stream-load queues and the 224-entry buffer pool: every
// pool pointer to its 180-byte slot and the free list to 0..223.

#ifndef RECOVERED_CMSSTRLOADQUEINIT_CPP
#define RECOVERED_CMSSTRLOADQUEINIT_CPP

struct CMS_LOAD_QUE_CONTROL {
    unsigned char mRead;            // +0x0
    unsigned char mWrite;           // +0x1
    unsigned char mNum;             // +0x2
    unsigned char mStat;            // +0x3
    unsigned char _pad_4[0x34 - 4];
};

extern CMS_LOAD_QUE_CONTROL DAT_00525490[4];
extern unsigned char DAT_00525560[224][180];
extern int DAT_004b1d00 __attribute__((section(".sdata")));
extern int DAT_004b1d04 __attribute__((section(".sdata")));
extern unsigned char *DAT_00525dd0[224];
extern unsigned char DAT_00526880[224];

void CmsStrLoadQueInit(void)
{
    CMS_LOAD_QUE_CONTROL *pQue;
    int cnt;

    for (cnt = 0; cnt < 4; cnt++) {
        pQue = &DAT_00525490[cnt];
        pQue->mRead = 0;
        pQue->mWrite = 0;
        pQue->mNum = 0;
        pQue->mStat = 0;
    }
    DAT_004b1d00 = 12;
    for (cnt = 0; cnt < 224; cnt++) {
        DAT_00525dd0[cnt] = DAT_00525560[cnt];
    }
    DAT_004b1d04 = 224;
    for (cnt = 0; cnt < 224; cnt++) {
        DAT_00526880[cnt] = cnt;
    }
}

#endif
