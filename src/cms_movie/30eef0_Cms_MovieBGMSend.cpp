// Recovered from cms_movie.cpp: Cms_MovieBGMSend at 0x30eef0, 556 bytes.
// small clean C

// Cms_MovieBGMSend at 0x30eef0, 556 bytes. Recovered from cms_movie.c.
// Sends the decoded movie BGM waiting in the EE ring buffer to the IOP in
// whole 2 KB blocks (flushing a short last block once it is all that is
// left), wrapping at the IOP buffer end, and tells the IOP how much
// arrived. The first send also starts IOP playback and sets its volume.

#ifndef RECOVERED_CMS_MOVIEBGMSEND_CPP
#define RECOVERED_CMS_MOVIEBGMSEND_CPP

struct sceSifDmaData {
    unsigned int data;
    unsigned int addr;
    unsigned int size;
    unsigned int mode;
};

struct CMS_EE_SEND_DATA {
    unsigned char m0;
    unsigned char m1;
    unsigned short m2;
    int m4;
    int m8;
    int mC;
};

struct CMS_MOVIE_STREAM {
    unsigned char _pad_0[8];
    unsigned char CmsStrId;                 // +0x8
    unsigned char _pad_9[0xd0 - 0x9];
    sceSifDmaData CmsMovieBgmDma;           // +0xd0
    unsigned int CmsMovieBgmDid;            // +0xe0
    unsigned char _pad_e4[0x138 - 0xe4];
    unsigned int CmsMovieBGMSendOfst;       // +0x138
    unsigned char CmsMovieBgmPlay;          // +0x13c
    unsigned char _pad_13d[0x143 - 0x13d];
    unsigned char CmsMovieBgmCh;            // +0x143
    unsigned int CmsMovieBgmVol;            // +0x144
    unsigned char _pad_148[0x150 - 0x148];
    unsigned char *CmsMovieBgmBuff;         // +0x150
    unsigned int CmsMovieBgmBuffSize;       // +0x154
    unsigned char _pad_158[4];
    unsigned int CmsMovieBgmTotal;          // +0x15c
    unsigned char _pad_160[0x168 - 0x160];
    unsigned int CmsMovieBgmSize;           // +0x168
    unsigned char _pad_16c[0x174 - 0x16c];
    unsigned int CmsMovieBgmSizeRest;       // +0x174
};

extern unsigned int DAT_00524670[];
extern unsigned int DAT_00524690[];

extern "C" void SyncDCache(void *, void *);
extern "C" unsigned int sceSifSetDma(sceSifDmaData *, int);
CMS_EE_SEND_DATA *Cms_PulSendData(void);
void Cms_CallRpcIOPServer(unsigned int, void *, int, void *, int);
void Cms_PushSendData(CMS_EE_SEND_DATA *);

// Cms_MovieSetVolume (0x30fb30), inlined here by retail.
static inline void Cms_MovieSetVolume(CMS_MOVIE_STREAM *p, unsigned short vol)
{
    CMS_EE_SEND_DATA *buf = Cms_PulSendData();
    p->CmsMovieBgmVol = vol & 0xffff;
    buf->m0 = p->CmsStrId;
    buf->m1 = 17;
    buf->m2 = vol;
    Cms_CallRpcIOPServer(0x00030000, buf, 16, 0, 0);
    Cms_PushSendData(buf);
}

void Cms_MovieBGMSend(CMS_MOVIE_STREAM *mstr)
{
    unsigned int cnt;
    unsigned char *data;
    unsigned char *ptr;
    CMS_EE_SEND_DATA *pData;

    if (mstr->CmsMovieBgmTotal && mstr->CmsMovieBgmSizeRest < 2048 &&
        mstr->CmsMovieBgmTotal == mstr->CmsMovieBgmSizeRest)
        mstr->CmsMovieBgmTotal = 2048;
    if (mstr->CmsMovieBgmTotal < 2048)
        return;
    cnt = mstr->CmsMovieBgmTotal & ~2047;
    if (!cnt)
        return;
    ptr = mstr->CmsMovieBgmBuff + mstr->CmsMovieBGMSendOfst;
    data = (unsigned char *)(mstr->CmsMovieBGMSendOfst + DAT_00524670[mstr->CmsStrId]);
    if ((unsigned int)(data + cnt) >= DAT_00524670[mstr->CmsStrId] + DAT_00524690[mstr->CmsStrId] * 4)
        cnt = DAT_00524670[mstr->CmsStrId] + DAT_00524690[mstr->CmsStrId] * 4 - (unsigned int)data;
    SyncDCache(ptr, ptr + cnt);
    mstr->CmsMovieBgmDma.data = (unsigned int)ptr;
    mstr->CmsMovieBgmDma.addr = (unsigned int)data;
    mstr->CmsMovieBgmDma.size = cnt;
    mstr->CmsMovieBgmDma.mode = 0;
    mstr->CmsMovieBgmDid = sceSifSetDma(&mstr->CmsMovieBgmDma, 1);
    mstr->CmsMovieBgmTotal -= cnt;
    if ((mstr->CmsMovieBGMSendOfst += cnt) >= mstr->CmsMovieBgmBuffSize)
        mstr->CmsMovieBGMSendOfst -= mstr->CmsMovieBgmBuffSize;
    pData = Cms_PulSendData();
    pData->m0 = mstr->CmsStrId;
    pData->m1 = 15;
    pData->m4 = cnt;
    Cms_CallRpcIOPServer(0x30000, pData, 16, 0, 0);
    Cms_PushSendData(pData);
    mstr->CmsMovieBgmSizeRest -= cnt;
    if (!mstr->CmsMovieBgmPlay) {
        pData = Cms_PulSendData();
        mstr->CmsMovieBgmPlay = 1;
        pData->m0 = 0;
        pData->m1 = 14;
        pData->m2 = mstr->CmsMovieBgmCh;
        pData->m4 = mstr->CmsMovieBgmDma.size;
        pData->m8 = mstr->CmsMovieBgmSize;
        Cms_CallRpcIOPServer(0x30000, pData, 16, 0, 0);
        Cms_PushSendData(pData);
        Cms_MovieSetVolume(mstr, mstr->CmsMovieBgmVol);
    }
}

#endif
