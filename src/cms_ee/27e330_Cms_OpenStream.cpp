// Recovered from cms_ee.cpp: Cms_OpenStream at 0x27e330, 560 bytes.
// tooling clean C

#ifndef RECOVERED_CMS_OPENSTREAM_CPP
#define RECOVERED_CMS_OPENSTREAM_CPP

// Cms_OpenStream at 0x27e330 (cms_ee): takes a free stream handle from the
// pool for the mode (0, 2, or 1/3 for BGM) and sets up its buffer. Mode 3
// decodes in place; mode 1 also sets the reload sector count; BGM handles
// clear their command queue.

struct CMS_BGM_STREAM {
    unsigned char CmsCdRMode;           // +0x0
    unsigned char CmsCdRMode1;          // +0x1
    unsigned char CmsCdRMode2;          // +0x2
    unsigned char _pad_3[6];
    unsigned char CmsStrMode;           // +0x9
    short CmsStrStatus;                 // +0xa
    unsigned char CmsStrRno0;           // +0xc
    unsigned char CmsStrRno1;           // +0xd
    unsigned char _pad_e[0x18 - 0xe];
    unsigned char *CmsStrBuffAdr;       // +0x18
    unsigned char *CmsStrBuffEnd;       // +0x1c
    unsigned int CmsStrBuffSize;        // +0x20
    unsigned char _pad_24[0x98 - 0x24];
    unsigned char CmsBgmComQueCurr;     // +0x98
    unsigned char CmsBgmComQueEnd;      // +0x99
    unsigned char CmsBgmComQueCnt;      // +0x9a
    unsigned char CmsBgmComFlag;        // +0x9b
    unsigned short CmsBgmComMode;       // +0x9c
    unsigned short CmsBgmComVol;        // +0x9e
    unsigned char _pad_a0[0xdc - 0xa0];
    unsigned char *CmsBgmDecAdr;        // +0xdc
    int CmsBgmDecSize;                  // +0xe0
    unsigned char _pad_e4[0xf8 - 0xe4];
    unsigned int CmsBgmReloadSct;       // +0xf8
};

extern CMS_BGM_STREAM *DAT_004b1ce8[] __attribute__((section(".sdata")));
extern CMS_BGM_STREAM *DAT_004b1cf0[] __attribute__((section(".sdata")));
extern short DAT_004b1cf4 __attribute__((section(".sdata")));
extern short DAT_004b1cf8 __attribute__((section(".sdata")));
extern short DAT_004b1cfc __attribute__((section(".sdata")));
extern CMS_BGM_STREAM *DAT_00525470[];

static inline void Cms_StreamSet(CMS_BGM_STREAM *handle, unsigned char mode, unsigned char *adrs, unsigned int size)
{
    handle->CmsStrMode = mode;
    handle->CmsCdRMode = 8;
    handle->CmsCdRMode1 = 1;
    handle->CmsCdRMode2 = 0;
    if (mode == 1) {
        handle->CmsBgmReloadSct = size / 2 / 2048;
    }
    if (mode != 3) {
        handle->CmsStrBuffAdr = adrs;
        handle->CmsStrBuffEnd = adrs + size;
        handle->CmsStrBuffSize = size;
        handle->CmsBgmDecAdr = handle->CmsStrBuffEnd;
    } else {
        handle->CmsBgmDecAdr = adrs;
    }
    handle->CmsBgmDecSize = 8192;
}

CMS_BGM_STREAM *Cms_OpenStream(unsigned char mode, unsigned char *adrs, unsigned int size)
{
    CMS_BGM_STREAM *handle = 0;

    if (mode == 0) {
        if (DAT_004b1cf8 > 0) {
            handle = DAT_004b1ce8[--DAT_004b1cf8];
            if (handle) {
                Cms_StreamSet(handle, mode, adrs, size);
            }
        }
    } else if (mode == 2) {
        if (DAT_004b1cfc > 0) {
            handle = DAT_004b1cf0[--DAT_004b1cfc];
            if (handle) {
                Cms_StreamSet(handle, mode, adrs, size);
            }
        }
    } else if (mode == 1 || mode == 3) {
        if (DAT_004b1cf4 > 0) {
            handle = DAT_00525470[--DAT_004b1cf4];
            if (handle) {
                Cms_StreamSet(handle, mode, adrs, size);
                handle->CmsBgmComQueCnt = 0;
                handle->CmsBgmComQueEnd = 0;
                handle->CmsBgmComQueCurr = 0;
                handle->CmsBgmComFlag = handle->CmsBgmComMode = handle->CmsBgmComVol = 0;
            }
        }
    }
    handle->CmsStrStatus = 0;
    handle->CmsStrRno0 = 0;
    handle->CmsStrRno1 = 0;
    return handle;
}

#endif
