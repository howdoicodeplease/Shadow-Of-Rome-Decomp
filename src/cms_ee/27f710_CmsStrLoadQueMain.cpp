// Recovered from cms_ee.cpp: CmsStrLoadQueMain at 0x27f710, 1636 bytes.
// byte match with a compiled-out assert holding the vu0.h EeBreak() macro (no code emitted); approved by saeid 2026-12-07

// Recovered from cms_ee.cpp: CmsStrLoadQueMain at 0x27f710, 1636 bytes.
// Steps the four stream-load queues: for the handle at the head of each queue
// it looks up the file, starts the read of the newest request (CD, host image
// or host file), waits for it to end and frees the request. A stopped handle
// drops its requests and goes back to the free pool.

#ifndef RECOVERED_CMSSTRLOADQUEMAIN_CPP
#define RECOVERED_CMSSTRLOADQUEMAIN_CPP

#include "include/vu0.h"

struct CMS_CD_FILE {
    int lsn;                        // +0x0
    unsigned int size;              // +0x4
    char name[16];
    unsigned char date[8];
    unsigned int flag;
};

struct CMS_CD_MODE {
    unsigned char trycount;
    unsigned char spindlctrl;
    unsigned char datapattern;
    unsigned char pad;
};

struct CMS_LOAD_REQ {
    unsigned char *adr;             // +0x0
    int sect;                       // +0x4
    unsigned int size;              // +0x8
};

struct CMS_LOAD_HANDLE {
    unsigned char _pad_0[2];
    char mReq;                      // +0x2
    unsigned char mReqNum;          // +0x3
    unsigned short mReqIdx[16];     // +0x4
    int mLsn;                       // +0x24
    int mFd;                        // +0x28
    char mName[92];                 // +0x2c
    unsigned char mBank;            // +0x88
    unsigned char _pad_89[3];
    CMS_CD_FILE mFile;              // +0x8c
    CMS_CD_MODE mMode;              // +0xb0
};

struct CMS_LOAD_QUE_CONTROL {
    unsigned char mStat;            // +0x0
    unsigned char mNum;             // +0x1
    unsigned char mRead;            // +0x2
    unsigned char mWrite;           // +0x3
    CMS_LOAD_HANDLE *mHandle[12];   // +0x4
};

struct CMS_IMAGE {
    unsigned char _pad_0[0x2c0];
    char name[64];                  // +0x2c0
};

extern CMS_LOAD_QUE_CONTROL DAT_00525490[4];
extern CMS_LOAD_REQ DAT_00525e00[224];
extern unsigned char DAT_00524660;
extern short DAT_00524662;
extern CMS_IMAGE DAT_00523f00;
extern int DAT_004b1d00 __attribute__((section(".sdata")));
extern int DAT_004b1d04 __attribute__((section(".sdata")));
extern CMS_LOAD_HANDLE *DAT_00525dd0[224];
extern unsigned char DAT_00526880[224];
extern char DAT_004a0260[];
extern char DAT_004a0280[];

extern "C" {
int sceCdSearchFile(CMS_CD_FILE *, const char *);
int sceCdRead(unsigned int, unsigned int, void *, CMS_CD_MODE *);
int sceCdGetError(void);
int sceCdSync(int);
int sceOpen(const char *, int, ...);
int sceLseek(int, int, int);
int sceRead(int, void *, int);
int sceClose(int);
int printf(const char *, ...);
}

// The Cms stack asserts trap with `break 0` (see Cms_PulSendData). Here the
// assert is compiled out and leaves no code, but the asm statement is still in
// the function, and CodeWarrior then leaves the level loop unrotated and does
// not strength-reduce it, exactly as retail has it.
#define CMS_STACK_ASSERT(cond)     if (0 && !(cond)) {                EeBreak();                 }

int CmsStrLoadQueMain(void)
{
    CMS_LOAD_REQ *pReq;
    CMS_LOAD_QUE_CONTROL *pCtrl;
    CMS_LOAD_HANDLE *pHandle;
    int retry;
    int level;
    int ret = 0;
    int stop_flag;
    int size;
    int Len;

    for (level = 0; level < 4; level++) {
        pCtrl = &DAT_00525490[level];
        if (pCtrl->mRead == pCtrl->mWrite) {
            continue;
        }
        pHandle = pCtrl->mHandle[pCtrl->mRead];
        stop_flag = 0;
        switch (pCtrl->mStat) {
        case 0:
            if (pCtrl->mNum == 0) {
                break;
            }
            if (pHandle->mReq & 0x80) {
                stop_flag = 1;
                break;
            }
            if (DAT_00524662 != 0) {
                break;
            }
            pCtrl->mStat++;
            pCtrl->mNum--;
        case 1:
            if (pHandle->mReq & 0x80) {
                stop_flag = 1;
                break;
            }
            if (pHandle->mReq == 0) {
                break;
            }
            DAT_00524662 = 1 << level;
            pReq = &DAT_00525e00[pHandle->mReqIdx[pHandle->mReqNum - 1]];
            if (pHandle->mLsn < 0) {
                if (DAT_00524660 == 0 || DAT_00524660 == 1) {
                    if (!sceCdSearchFile(&pHandle->mFile, pHandle->mName)) {
                        goto out;
                    }
                    if (pReq->size == 0) {
                        pReq->size = (pHandle->mFile.size + 2047) >> 11;
                    }
                    pHandle->mLsn = pHandle->mFile.lsn;
                }
            }
            pCtrl->mStat++;
        case 2:
            if (pHandle->mReq & 0x80) {
                stop_flag = 1;
                break;
            }
            pReq = &DAT_00525e00[pHandle->mReqIdx[pHandle->mReqNum - 1]];
            if (DAT_00524660 == 0 || DAT_00524660 == 1) {
                if ((ret = sceCdRead(pHandle->mLsn + pReq->sect, pReq->size, pReq->adr, &pHandle->mMode)) == 0) {
                    ret = sceCdGetError();
                    goto out;
                }
            } else if (DAT_00524660 == 2) {
                while ((pHandle->mFd = sceOpen((&DAT_00523f00)[0].name + pHandle->mBank * 64, 1)) < 0) {
                }
                while (sceLseek(pHandle->mFd, (pHandle->mLsn + pReq->sect) << 11, 0) < 0) {
                }
                size = pReq->size << 11;
                while ((ret = sceRead(pHandle->mFd, pReq->adr, size)) < 0) {
                }
            } else {
                do {
                    for (retry = 0; retry < 5; retry++) {
                        if ((pHandle->mFd = sceOpen(pHandle->mName, 1)) < 0) {
                            stop_flag = 1;
                        } else if (ret != 0x10004) {
                            break;
                        }
                    }
                } while (retry == 5);
                if (pReq->size == 0) {
                    size = sceLseek(pHandle->mFd, 0, 2);
                    if ((ret = sceLseek(pHandle->mFd, 0, 0)) < 0) {
                        printf(DAT_004a0260, ret);
                        goto out;
                    }
                    pReq->size = (size + 2047) / 2048;
                }
                Len = pReq->size << 11;
                if ((ret = sceLseek(pHandle->mFd, pReq->sect << 11, 0)) < 0) {
                    printf(DAT_004a0260, ret);
                    goto out;
                }
                if (Len != (ret = sceRead(pHandle->mFd, pReq->adr, Len)) && ret < 0) {
                    printf(DAT_004a0280, ret);
                    goto out;
                }
            }
            pCtrl->mStat++;
        case 3:
            if (DAT_00524660 == 0 || DAT_00524660 == 1) {
                if (sceCdSync(1)) {
                    goto out;
                }
                if ((ret = sceCdGetError()) != 0) {
                    pCtrl->mStat--;
                    goto out;
                }
            } else {
                if (pHandle->mFd >= 0) {
                    sceClose(pHandle->mFd);
                }
            }
            if (pHandle->mReq & 0x80) {
                stop_flag = 1;
                break;
            }
            DAT_00526880[DAT_004b1d04] = pHandle->mReqIdx[--pHandle->mReqNum];
            DAT_004b1d04++;
            if (pHandle->mReqNum != 0) {
                pCtrl->mStat--;
                break;
            }
            pCtrl->mStat++;
            pHandle->mReq = 3;
            DAT_00524662 &= ~(1 << level);
        case 4:
            if (++pCtrl->mRead >= 12) {
                pCtrl->mRead = 0;
            }
            pCtrl->mStat = 0;
            break;
        }
    out:
        if (stop_flag) {
            while (pHandle->mReqNum) {
                DAT_00526880[DAT_004b1d04] = pHandle->mReqIdx[--pHandle->mReqNum];
                DAT_004b1d04++;
            }
            DAT_00524662 &= ~(1 << level);
            pCtrl->mStat = 0;
            pHandle->mReq = -1;
            if (++pCtrl->mRead >= 12) {
                pCtrl->mRead = 0;
            }
            CMS_STACK_ASSERT(DAT_004b1d00 < 12);
            DAT_00525dd0[DAT_004b1d00] = pHandle;
            DAT_004b1d00++;
        }
    }
    return ret;
}


#endif
