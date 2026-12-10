// Recovered from cms_ee.cpp: Cms_ReadSect at 0x27f330, 476 bytes.
// small clean C

// Cms_ReadSect at 0x27f330, 476 bytes. Recovered from cms_ee.cpp.
// Queues load requests for the stream's pending sector runs into its ring
// buffer, wrapping at the buffer end, and records where the requested
// sector count is reached. Returns -1 for no sectors, 0 when no load handle
// is free, else 1.

#ifndef RECOVERED_CMS_READSECT_CPP
#define RECOVERED_CMS_READSECT_CPP

struct CMS_LOAD_HANDLE {
    unsigned char _pad_0[2];
    unsigned char mReq;             // +0x2
};

struct CMS_BGM_STREAM {
    unsigned char _pad_0[4];
    CMS_LOAD_HANDLE *CmsLoadHandle;     // +0x04
    unsigned char CmsStrId;             // +0x08
    unsigned char CmsStrMode;           // +0x09
    unsigned short CmsStrStatus;        // +0x0a
    unsigned char CmsStrRno0;           // +0x0c
    unsigned char CmsStrRno1;           // +0x0d
    unsigned char CmsStrCnt0;           // +0x0e
    unsigned char CmsStrCnt1;           // +0x0f
    unsigned char CmsStrImageBank;      // +0x10
    unsigned char _pad_11[0x18 - 0x11];
    unsigned short *CmsStrBuffTop;      // +0x18
    unsigned short *CmsStrBuffEnd;      // +0x1c
    unsigned char _pad_20[0x24 - 0x20];
    int CmsStrFileID;                   // +0x24
    char CmsStrFilename[96];            // +0x28
    unsigned char _pad_88[0xe8 - 0x88];
    unsigned short *CmsStrLoadAdr;      // +0xe8
    unsigned char _pad_ec[4];
    unsigned short *CmsStrReqAdr;       // +0xf0
    unsigned short *CmsStrLoadEnd;      // +0xf4
    unsigned int CmsStrStopSect;        // +0xf8
    unsigned int CmsStrStopOfs;         // +0xfc
    unsigned char _pad_100[0x10c - 0x100];
    unsigned char CmsStrReqNum;         // +0x10c
    unsigned char _pad_10d[3];
    unsigned short *CmsStrReqLoadAdr[4]; // +0x110
    unsigned int CmsStrReqSectIdx[4];   // +0x120
    unsigned short CmsStrReqSectCnt[8]; // +0x130
};

CMS_LOAD_HANDLE *Cms_GetLoadHandle(int, CMS_BGM_STREAM *, int, char *, int);
int Cms_StrSetLoadReqData(CMS_LOAD_HANDLE *handle, unsigned char *adr, unsigned int sect_idx, unsigned short sect_size);
void Cms_StrLoadReqSort(CMS_LOAD_HANDLE *);

int Cms_ReadSect(CMS_BGM_STREAM *handle, int sect_cnt)
{
    CMS_LOAD_HANDLE *load_handle;
    int cnt;
    int req_idx = 0;
    unsigned short *load_adr;

    load_adr = handle->CmsStrLoadAdr;
    if (sect_cnt == 0)
        return -1;
    if (handle->CmsStrFileID < 0) {
        if ((load_handle = Cms_GetLoadHandle(1, handle, -1, handle->CmsStrFilename, 0)) == 0)
            return 0;
    } else {
        if ((load_handle = Cms_GetLoadHandle(1, handle, handle->CmsStrFileID, 0, handle->CmsStrImageBank)) == 0)
            return 0;
    }
    handle->CmsStrReqAdr = load_adr;
    for (; req_idx < handle->CmsStrReqNum;) {
        handle->CmsStrReqLoadAdr[req_idx] = load_adr;
        for (cnt = 0; cnt < handle->CmsStrReqSectCnt[req_idx];) {
            if (sect_cnt >= 0) {
                if ((unsigned int)sect_cnt-- <= handle->CmsStrStopSect) {
                    handle->CmsStrStopOfs = (unsigned int)load_adr - (unsigned int)handle->CmsStrBuffTop;
                    sect_cnt = -1;
                }
            }
            load_adr += 0x400;
            if (load_adr >= handle->CmsStrBuffEnd) {
                load_adr = handle->CmsStrBuffTop;
                cnt++;
                break;
            }
            cnt++;
        }
        Cms_StrSetLoadReqData(load_handle, (unsigned char *)handle->CmsStrReqLoadAdr[req_idx],
                              handle->CmsStrReqSectIdx[req_idx], cnt);
        handle->CmsStrReqSectIdx[req_idx] += cnt;
        handle->CmsStrReqSectCnt[req_idx] -= (unsigned short)cnt;
        if (handle->CmsStrReqSectCnt[req_idx] <= 0) {
            if (++req_idx >= 8)
                break;
        }
    }
    handle->CmsStrLoadAdr = load_adr;
    Cms_StrLoadReqSort(load_handle);
    handle->CmsStrLoadEnd = load_adr;
    load_handle->mReq = 1;
    return 1;
}

#endif
