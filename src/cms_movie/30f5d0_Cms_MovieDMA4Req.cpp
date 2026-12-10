// Recovered from cms_movie.cpp: Cms_MovieDMA4Req at 0x30f5d0, 580 bytes.
// small clean C

// Cms_MovieDMA4Req at 0x30f5d0, 580 bytes. Recovered from cms_movie.c.
// Starts DMA channel 4 (to the IPU) on the whole quadwords of the current
// MPEG buffer half. At stream end the last partial quadword is zero-padded
// and sent too; otherwise one quadword is held back. The unsent tail is
// copied (uncached) to the start of the other half, which becomes current.

#ifndef RECOVERED_CMS_MOVIEDMA4REQ_CPP
#define RECOVERED_CMS_MOVIEDMA4REQ_CPP

#define D_ENABLEW (*(volatile unsigned int *)0x1000f590)
#define D4_CHCR   (*(volatile unsigned int *)0x1000b400)
#define D4_MADR   (*(volatile unsigned int *)0x1000b410)
#define D4_QWC    (*(volatile unsigned int *)0x1000b420)

struct CMS_MOVIE_STREAM {
    unsigned char _pad_0[0xa];
    unsigned short CmsStrStatus;            // +0xa
    unsigned char _pad_c[0xf0 - 0xc];
    unsigned char *CmsMovieDMABuff;         // +0xf0
    int CmsMovieDMABuffSize;                // +0xf4
    int CmsMovieDMAReqSize[2];              // +0xf8
    unsigned int CmsMovieDMANext;           // +0x100
    unsigned char CmsMovieDMAFlag;          // +0x104
    unsigned char CmsMovieDMASendBufNo;     // +0x105
    unsigned char CmsMovieDMAPermission[2]; // +0x106
    unsigned char CmsMovieDMABuffFull;      // +0x108
    unsigned char CmsMovieDemuxBuffNo;      // +0x109
    unsigned char CmsMovieDemuxPermission[2]; // +0x10a
};

extern "C" void Cms_EnterCriticalSection(void);
extern "C" void Cms_LeaveCriticalSection(void);
extern "C" void FlushCache(int);
extern "C" void *memset(void *, int, unsigned int);
extern "C" void *memcpy(void *, const void *, unsigned int);

void Cms_MovieDMA4Req(CMS_MOVIE_STREAM *mstr)
{
    unsigned char *buff;
    int cnt;
    unsigned int size;

    Cms_EnterCriticalSection();
    buff = mstr->CmsMovieDMABuff + mstr->CmsMovieDMANext;
    size = mstr->CmsMovieDMAReqSize[mstr->CmsMovieDMASendBufNo] / 16;
    if (mstr->CmsStrStatus & 8) {
        cnt = (16 - mstr->CmsMovieDMAReqSize[mstr->CmsMovieDMASendBufNo]) & 15;
        if (cnt) {
            size++;
            memset(buff + mstr->CmsMovieDMAReqSize[mstr->CmsMovieDMASendBufNo], 0, cnt);
            mstr->CmsMovieDMAReqSize[mstr->CmsMovieDMASendBufNo] += cnt;
        }
    } else if (size > 1) {
        size--;
    }
    FlushCache(0);
    mstr->CmsMovieDMAFlag = 1;
    D4_QWC = size;
    D4_MADR = (unsigned int)buff & 0x0fffffff;
    D_ENABLEW = D_ENABLEW | 0x10000;
    D4_CHCR = D4_CHCR | 0x100;
    D_ENABLEW = D_ENABLEW & ~0x10000;
    if (size) {
        cnt = mstr->CmsMovieDMAReqSize[mstr->CmsMovieDMASendBufNo] - size * 16;
        if (cnt < 0)
            cnt = 0;
        if (!mstr->CmsMovieDMASendBufNo) {
            memcpy((void *)(((unsigned int)(mstr->CmsMovieDMABuff + mstr->CmsMovieDMABuffSize / 2) & 0x0fffffff) | 0x20000000),
                   mstr->CmsMovieDMABuff + mstr->CmsMovieDMANext + size * 16, cnt);
            mstr->CmsMovieDMANext = mstr->CmsMovieDMABuffSize / 2;
        } else {
            memcpy((void *)(((unsigned int)mstr->CmsMovieDMABuff & 0x0fffffff) | 0x20000000),
                   mstr->CmsMovieDMABuff + mstr->CmsMovieDMANext + size * 16, cnt);
            mstr->CmsMovieDMANext = 0;
        }
        mstr->CmsMovieDMASendBufNo ^= 1;
        mstr->CmsMovieDMABuffFull &= ~(1 << mstr->CmsMovieDMASendBufNo);
        mstr->CmsMovieDemuxPermission[mstr->CmsMovieDMASendBufNo] = 1;
        mstr->CmsMovieDMAReqSize[mstr->CmsMovieDMASendBufNo] = cnt;
    }
    Cms_LeaveCriticalSection();
}

#endif
