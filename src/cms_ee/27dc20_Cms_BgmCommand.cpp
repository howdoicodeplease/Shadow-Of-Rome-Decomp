// Recovered from cms_ee.cpp: Cms_BgmCommand at 0x27dc20, 1192 bytes.
// Cms_BgmCommand: queue pop + switch with inlined send-data/RPC helpers

// Recovered from cms_ee.c: Cms_BgmCommand at 0x27dc20, 1192 bytes.
// Drains the stream's 16-entry command queue (with interrupts off for each
// pop) and handles each command until the queue is empty. Commands 6/7
// send a pause packet (cmd 7), command 8 sends a volume packet (cmd 12)
// through the inlined send-data stack and IOP RPC helpers.

#ifndef RECOVERED_CMS_BGMCOMMAND_CPP
#define RECOVERED_CMS_BGMCOMMAND_CPP

#include "include/vu0.h"

struct CMS_EE_SEND_DATA {
    unsigned char m0;
    unsigned char m1;
    unsigned short m2;
    int m4;
    int m8;
    int mC;
};

struct CMS_BGM_STREAM {
    unsigned char _pad_0[8];
    unsigned char m8;               // +0x8
    unsigned char _pad_9[0x7f];
    unsigned char mCmd[16];         // +0x88
    unsigned char mCmdRead;         // +0x98
    unsigned char _pad_99;
    unsigned char mCmdNum;          // +0x9a
    unsigned char mFlag;            // +0x9b
    unsigned short m9C;             // +0x9c
    unsigned short m9E;             // +0x9e
    unsigned short mA0;             // +0xa0
    unsigned char _pad_a2[6];
    float mA8;                      // +0xa8
    float mAC;                      // +0xac
    unsigned char _pad_b0[0x1c];
    unsigned int mCC;               // +0xcc
    unsigned short mD0;             // +0xd0
    unsigned char _pad_d2[6];
    unsigned short mD8;             // +0xd8
};

extern "C" void retail_cms_enter();
extern "C" void retail_cms_leave();
extern "C" CMS_EE_SEND_DATA* Cms_SendDataStack[];
extern "C" volatile int Cms_SendDataCnt __attribute__((section(".sdata")));
extern void *DAT_00524668;
extern unsigned char DAT_00526960[];

extern "C" void ext_0010ed20(void *);
extern "C" void ext_0010ed00(void *);
extern "C" int ext_00112c28(void *, unsigned int, int, void *, int, int,
                            int, int, int);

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

int Cms_BgmCommand(CMS_BGM_STREAM *str)
{
    unsigned char cmd;

    while ((cmd = Cms_BgmGetCommand(str)) != 0) {
        switch (cmd) {
        case 3:
            str->mFlag |= 0x40;
            return -1;
        case 4:
            str->mD8 |= str->m9C;
            str->m9C = 0;
            break;
        case 5:
            str->mD0 = str->m9E;
            break;
        case 8: {
            float l;
            float r;
            r = str->mAC;
            l = str->mA8;
            int vol = str->mA0;
            CMS_EE_SEND_DATA *pData;
            unsigned short v;

            pData = Cms_PulSendData();
            pData->m0 = str->m8;
            pData->m1 = 12;
            pData->m4 = vol;
            v = (unsigned short)(int)(l * (float)(str->mCC >> 11));
            if (v == 0) {
                v = 1;
            }
            pData->m8 = v;
            pData->mC = (unsigned short)(int)(r * (float)(str->mCC >> 11));
            pData->m2 = 0;
            Cms_CallRpcIOPServer(0x30000, pData, 16);
            Cms_PushSendData(pData);
            break;
        }
        case 2:
            str->mFlag |= 0x80;
            break;
        case 6: {
            CMS_EE_SEND_DATA *pData;

            pData = Cms_PulSendData();
            pData->m0 = str->m8;
            pData->m1 = 7;
            pData->m2 = 1;
            Cms_CallRpcIOPServer(0x30000, pData, 16);
            Cms_PushSendData(pData);
            break;
        }
        case 7: {
            CMS_EE_SEND_DATA *pData;

            pData = Cms_PulSendData();
            pData->m0 = str->m8;
            pData->m1 = 7;
            pData->m2 = 0;
            Cms_CallRpcIOPServer(0x30000, pData, 16);
            Cms_PushSendData(pData);
            break;
        }
        }
    }
    return 0;
}

#endif
