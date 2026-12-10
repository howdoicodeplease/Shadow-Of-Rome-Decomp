// Recovered from cms_ee.cpp: Cms_OnMemoryStream at 0x27caf0, 3124 bytes.
// Cms_OnMemoryStream state machine; volatile IOP tables, inlined send-data helpers

// Recovered from cms_ee.c: Cms_OnMemoryStream at 0x27caf0, 3124 bytes.
// Per-frame state machine for an on-memory BGM stream: waits for the start
// command, parses the stream header, DMAs the first block to the IOP,
// starts playback, then double-buffers decoded blocks to the IOP until
// the stream ends or is stopped. Pul/CallRpc/Push are the same inlined
// send-data helpers as in Cms_BgmCommand.

#ifndef RECOVERED_CMS_ONMEMORYSTREAM_CPP
#define RECOVERED_CMS_ONMEMORYSTREAM_CPP

#include "include/vu0.h"

struct CMS_EE_SEND_DATA {
    unsigned char m0;
    unsigned char m1;
    unsigned short m2;
    int m4;
    int m8;
    int mC;
};

struct CMS_HEADER {
    unsigned char _pad_0[4];
    unsigned short m4;              // +0x4
    unsigned short m6;              // +0x6
    unsigned char _pad_8[8];
    int m10;                        // +0x10
    int m14;                        // +0x14
    short m18;                      // +0x18
    short m1A;                      // +0x1a
    int m1C;                        // +0x1c
    int m20;                        // +0x20
};

struct CMS_REQUEST {
    unsigned char _pad_0[2];
    signed char m2;                 // +0x2
};

struct CMS_DMA {
    int data;                       // +0x0
    int addr;                       // +0x4
    int size;                       // +0x8
    int mode;                       // +0xc
};

struct CMS_BGM_STREAM {
    unsigned char _pad_0[4];
    CMS_REQUEST *m4;                // +0x4
    unsigned char m8;               // +0x8
    unsigned char _pad_9;
    unsigned short mA;              // +0xa
    unsigned char mC;               // +0xc
    unsigned char mD;               // +0xd
    unsigned char mE;               // +0xe
    unsigned char mF;               // +0xf
    unsigned char _pad_10[8];
    unsigned short *m18;            // +0x18
    unsigned short *m1C;            // +0x1c
    unsigned char _pad_20[4];
    int m24;                        // +0x24
    unsigned char _pad_28[0x60];
    unsigned char mCmd[16];         // +0x88
    unsigned char mCmdRead;         // +0x98
    unsigned char _pad_99;
    unsigned char mCmdNum;          // +0x9a
    unsigned char mFlag;            // +0x9b
    unsigned char _pad_9c[8];
    int mA4;                        // +0xa4
    unsigned char _pad_a8[8];
    CMS_DMA mDma;                   // +0xb0
    int mC0;                        // +0xc0
    unsigned char _pad_c4[4];
    int mC8;                        // +0xc8
    unsigned int mCC;               // +0xcc
    unsigned short mD0;             // +0xd0
    unsigned short mD2;             // +0xd2
    int mD4;                        // +0xd4
    unsigned short mD8;             // +0xd8
    unsigned char _pad_da[2];
    int mDC;                        // +0xdc
    unsigned int mE0;               // +0xe0
    int mE4;                        // +0xe4
    unsigned short *mE8;            // +0xe8
    unsigned char _pad_ec[0x18];
    int m104;                       // +0x104
    unsigned char m108;             // +0x108
    unsigned char m109;             // +0x109
    short m10A;                     // +0x10a
    unsigned char _pad_10c[0x2c];
    int m138;                       // +0x138
    int m13C;                       // +0x13c
    int m140;                       // +0x140
    int m144;                       // +0x144
    short m148;                     // +0x148
    short m14A;                     // +0x14a
    int m14C;                       // +0x14c
    int m150;                       // +0x150
    int m154;                       // +0x154
    int m158;                       // +0x158
};

struct CMS_BGM_BUF {
    int mState;                     // +0x0
    int mSize;                      // +0x4
    int mAddr;                      // +0x8
};

extern "C" void retail_cms_enter();
extern "C" void retail_cms_leave();
extern "C" CMS_EE_SEND_DATA* Cms_SendDataStack[];
extern "C" volatile int Cms_SendDataCnt __attribute__((section(".sdata")));
extern void *DAT_00524668;
extern unsigned char DAT_00526960[];
extern volatile int DAT_00524670[];
extern volatile int DAT_00524690[];
extern CMS_BGM_BUF DAT_005248c0[];

extern "C" void ext_0010ed20(void *);
extern "C" void ext_0010ed00(void *);
extern "C" int ext_00112c28(void *, unsigned int, int, void *, int, int,
                            int, int, int);
extern "C" void ext_0010f5d8(void *, void *);
extern "C" int ext_0010f0a0(CMS_DMA *, int);
extern "C" int ext_0010f080(int);

int Cms_BgmCommand(CMS_BGM_STREAM *str);
int Cms_StrDecode(CMS_BGM_STREAM *str, int size);

static inline CMS_EE_SEND_DATA* Cms_PulSendData()
{
    retail_cms_enter();
    const int next = --Cms_SendDataCnt;
    if (next < 0) {
        EeBreak();
    }
    CMS_EE_SEND_DATA* item = Cms_SendDataStack[Cms_SendDataCnt];
    retail_cms_leave();
    return item;
}

static inline void Cms_CallRpcIOPServer(unsigned int cmd, void *data, int size)
{
    ext_0010ed20(DAT_00524668);
    for (int i = 0; i < 5; i++) {
        if (ext_00112c28(DAT_00526960, cmd, 0, data, size, 0, 0, 0, 0) == 0)
            break;
    }
    ext_0010ed00(DAT_00524668);
}

static inline void Cms_PushSendData(CMS_EE_SEND_DATA *item)
{
    retail_cms_enter();
    Cms_SendDataStack[Cms_SendDataCnt] = item;
    Cms_SendDataCnt++;
    retail_cms_leave();
}

static inline int Cms_BgmEmpty(CMS_BGM_STREAM *str)
{
    return (str->mCmdNum != 0) ^ 1;
}

static inline unsigned char Cms_BgmGetCommand(CMS_BGM_STREAM *str)
{
    unsigned char cmd;

    cmd = 0;
    retail_cms_enter();
    if (!Cms_BgmEmpty(str)) {
        str->mCmdNum--;
        cmd = str->mCmd[str->mCmdRead];
        if (++str->mCmdRead >= 16) {
            str->mCmdRead = 0;
        }
    }
    retail_cms_leave();
    return cmd;
}

static inline int Cms_ReqNotDone(CMS_REQUEST *req)
{
    if (req == 0) {
        return 1;
    }
    if (req->m2 < 0) {
        return -1;
    }
    return req->m2 != 3;
}

void Cms_OnMemoryStream(CMS_BGM_STREAM *handle)
{
    CMS_HEADER *header;
    int ret;
    CMS_EE_SEND_DATA *pData;
    int ch;
    unsigned char cmd;

    ch = handle->m8;
    switch (handle->mC) {
    case 0:
        while ((cmd = Cms_BgmGetCommand(handle)) != 1) {
            if (cmd == 0) {
                break;
            }
        }
        if (cmd != 1) {
            break;
        }
        handle->m24 = handle->mA4;
        handle->mC = 2;
        handle->mD = 0;
    case 2:
        handle->mC = 3;
        handle->mA = 1;
        handle->mD8 = 0;
        handle->mD0 = 0;
        handle->mD2 = 0;
    case 3:
        switch (handle->mD) {
        case 0:
            handle->mD++;
            header = (CMS_HEADER *)handle->m18;
            handle->mD8 |= (unsigned short)((header->m4 - 1) << 12);
            handle->mD8 |= (unsigned short)(header->m6 << 14);
            handle->mC8 = header->m1C;
            handle->mCC = header->m20;
            handle->m138 = 0;
            handle->m13C = header->m10;
            handle->m140 = header->m14;
            handle->m148 = header->m18;
            handle->m14A = header->m1A;
            handle->m1C = handle->m18 + ((header->m4 * (handle->mC8 * 2)) >> 1);
            ret = Cms_BgmCommand(handle);
            if (ret < 0) {
                break;
            }
            if (handle->m13C == -1) {
                handle->m13C = 0;
                handle->m148 = 0;
                handle->m14A = 0;
            }
            if (handle->m140 == -1) {
                handle->m140 = handle->mC8 & ~1;
            }
            handle->m144 = header->m1C;
            handle->m104 = -1;
            handle->m109 = 0;
            handle->mD4 = 128;
            handle->mE4 = 0;
            handle->m108 = 0;
            handle->mE8 = handle->m18;
            handle->m10A = 0;
            handle->m138 = 0;
            handle->m14C = 0;
            handle->m150 = 0;
            handle->m154 = 0;
            handle->m158 = 0;
            Cms_StrDecode(handle, 0);
        case 1:
            handle->mD++;
            handle->mDma.data = handle->mDC;
            handle->mDma.addr = DAT_00524670[ch];
            handle->mDma.size = DAT_00524690[ch] / 2;
            handle->mDma.mode = 0;
            ext_0010f5d8((void *)handle->mDC,
                         (char *)handle->mDC + ((DAT_00524690[ch] / 2) & ~1));
            handle->mC0 = ext_0010f0a0(&handle->mDma, 1);
        case 2:
            if (ext_0010f080(handle->mC0) >= 0) {
                break;
            }
            handle->mD++;
        case 3:
            ret = Cms_BgmCommand(handle);
            if (ret < 0) {
                break;
            }
            if (!(handle->mFlag & 0x80)) {
                break;
            }
            handle->mA = 4;
            handle->mC = 4;
            handle->mD = 0;
            handle->mE = 0;
            handle->mF = 0;
            handle->m109 = 1;
            handle->mE4 = 0;
            handle->mD = 1;
            pData = Cms_PulSendData();
            pData->m0 = ch;
            pData->m1 = 5;
            pData->m2 = handle->mCC;
            pData->m4 = handle->mDma.size;
            Cms_CallRpcIOPServer(0x30000, pData, 16);
            pData->m0 = ch;
            pData->m1 = 10;
            pData->m4 = handle->mD0;
            Cms_CallRpcIOPServer(0x30000, pData, 16);
            Cms_PushSendData(pData);
            Cms_StrDecode(handle, handle->mE0 >> 2);
            break;
        }
        break;
    case 4:
        ret = Cms_BgmCommand(handle);
        if (ret < 0) {
            break;
        }
        if (handle->mD0 != handle->mD2) {
            pData = Cms_PulSendData();
            handle->mD2 = handle->mD0;
            pData->m0 = handle->m8;
            pData->m1 = 10;
            pData->m4 = handle->mD0;
            Cms_CallRpcIOPServer(0x30000, pData, 16);
            Cms_PushSendData(pData);
        }
        if (DAT_005248c0[ch].mState == 2) {
            goto stop;
        }
        if (handle->mD == 1) {
            ret = Cms_StrDecode(handle, handle->mE0 >> 2);
            if (ret != 0) {
                if (ret > 0) {
                    if (handle->mE0 != handle->mE4 && handle->m10A >= 0) {
                        break;
                    }
                } else {
                    handle->mF++;
                    handle->mA = 16;
                }
                handle->mD = 2;
                ext_0010f5d8((unsigned short *)handle->mDC + ((handle->m109 << 15) >> 1),
                             (unsigned short *)handle->mDC + ((handle->m109 << 15) >> 1) + 0x4000);
            }
        }
        if (handle->mD == 2 && DAT_005248c0[ch].mSize > 0) {
            if (handle->mF != 0) {
                pData = Cms_PulSendData();
                pData->m0 = ch;
                pData->m1 = 6;
                pData->m4 = (handle->mE4 & 0x7fffffff) << 2;
                Cms_CallRpcIOPServer(0x30000, pData, 16);
                Cms_PushSendData(pData);
            }
            handle->mDma.data = handle->mDC + (handle->m109 << 15);
            handle->mDma.addr = DAT_005248c0[ch].mAddr;
            handle->mDma.size = DAT_005248c0[ch].mSize;
            handle->mDma.mode = 0;
            handle->mC0 = ext_0010f0a0(&handle->mDma, 1);
            handle->mD = 0;
            handle->mE4 = 0;
            handle->m109 ^= 1;
        }
        if (handle->mD != 0) {
            break;
        }
        if (ext_0010f080(handle->mC0) >= 0) {
            break;
        }
        if (handle->mA == 16) {
            handle->mC = 9;
            handle->mD = 0;
        } else {
            handle->mD = 1;
        }
        pData = Cms_PulSendData();
        pData->m0 = ch;
        pData->m1 = 11;
        Cms_CallRpcIOPServer(0x30000, pData, 16);
        Cms_PushSendData(pData);
        break;
    case 7:
        if (handle->mD == 0) {
            handle->mD++;
            if (handle->m4 != 0) {
                handle->m4->m2 |= 0x80;
            }
            pData = Cms_PulSendData();
            pData->m0 = ch;
            pData->m1 = 6;
            pData->m4 = -1;
            Cms_CallRpcIOPServer(0x30000, pData, 16);
            Cms_PushSendData(pData);
            break;
        }
        if (Cms_ReqNotDone(handle->m4)) {
            handle->mA = 0;
            handle->mC = 0;
            handle->mD = 0;
            handle->mFlag = 0;
        }
        break;
    case 9:
        if (DAT_005248c0[ch].mState == 2) {
        stop:
            handle->mA = 0;
            handle->mC = 0;
            handle->mD = 0;
            handle->mFlag = 0;
            pData = Cms_PulSendData();
            pData->m0 = ch;
            pData->m1 = 6;
            pData->m4 = -1;
            Cms_CallRpcIOPServer(0x30000, pData, 16);
            Cms_PushSendData(pData);
        }
        break;
    }
}

#endif
