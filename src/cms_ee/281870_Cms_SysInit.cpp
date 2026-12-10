// Recovered from cms_ee.cpp: Cms_SysInit at 0x281870, 848 bytes.

#pragma opt_unroll_loops off
#pragma opt_strength_reduction off
#pragma opt_rotateloops off
#pragma opt_lifetimes off
#pragma opt_dead_assignments off
// classCMS_EE::Cms_SysInit  0x281870  (848 bytes)  from cms_ee.c
// Sound/stream system start-up: binds the IOP RPC server (retrying until
// it answers), records the media type and the BGM count, creates the RPC
// lock, carves the IOP heap block (64 KB per BGM channel plus 8 KB) into
// six 64 KB stream buffers, numbers the stream, BGM and voice handles and
// stacks the 32 send buffers, resets the load queues, sends the set-up
// block to the IOP (up to five tries) and sets the CD read mode.
//
// Matching notes (byte-exact): the SifBindRpc retry delay is four
// __I_nop() intrinsic calls per iteration (approved exception to the no-asm
// rule, see CLAUDE.md; one nop per source line in retail's line table). The
// rest of the function keeps unrotated, unrolled-off, non-strength-reduced
// loops and the dead `size += 0x10000`, reproduced by the five
// opt_* off pragmas around it. The handle loops write mId through a byte
// pointer (`(unsigned char *)&tbl[0].mId + cnt * sizeof(tbl[0])`) so the
// base stays the `tbl+8` constant with its own multiply, and the last media
// test is `(int)media == 0` so its andi is redone instead of reused.
#ifndef RECOVERED_CMS_SYSINIT_CPP
#define RECOVERED_CMS_SYSINIT_CPP

struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};

struct CMS_EE_SEND_DATA {
    unsigned char m0;
    unsigned char m1;
    unsigned short m2;
    int m4;
    int m8;
    int mC;
};

// Set-up block sent to the IOP (76 bytes).
struct CMS_INIT_PARAM {
    int mBuff_adr[8];               // +0x0
    int mBuff_size[8];              // +0x20
    int mHeap_end;                  // +0x40
    unsigned char mOn;              // +0x44
    unsigned char mBgm_num;         // +0x45
    short mVol_l;                   // +0x46
    short mVol_r;                   // +0x48
    short m4a;                      // +0x4a
};

struct CMS_STREAM_HANDLE {
    unsigned char _pad_0[8];
    unsigned char mId;              // +0x8
    unsigned char _pad_9[348 - 9];
};

struct CMS_BGM_HANDLE {
    unsigned char _pad_0[8];
    unsigned char mId;              // +0x8
    unsigned char _pad_9[136 - 9];
};

struct CMS_VOICE_HANDLE {
    unsigned char _pad_0[8];
    unsigned char mId;              // +0x8
    unsigned char _pad_9[392 - 9];
};

class classCMS_EE {
public:
    void Cms_SysInit(int bgm_num, int arg2, int arg3, unsigned char media);
};

extern unsigned char DAT_00524660;   // media
extern unsigned char DAT_00524661;
extern int DAT_00524668;             // RPC lock semaphore
extern int DAT_00524670[8];
extern int DAT_00524690[8];
extern int DAT_005246b0;
extern unsigned char DAT_005246b4;
extern unsigned char DAT_005246b5;
extern short DAT_005246b6;
extern short DAT_005246b8;
extern short DAT_005246ba;
extern CMS_EE_SEND_DATA DAT_005246c0[32];
extern CMS_EE_SEND_DATA *DAT_00524920[32];
extern CMS_STREAM_HANDLE DAT_005249a0[6];
extern CMS_BGM_HANDLE DAT_005251d0[2];
extern CMS_VOICE_HANDLE DAT_005252e0[1];
extern CMS_STREAM_HANDLE *DAT_00525470[6];
extern unsigned char DAT_00526960[];  // RPC client data
extern int DAT_004b1ce4 __attribute__((section(".sdata")));
extern CMS_BGM_HANDLE *DAT_004b1ce8[2] __attribute__((section(".sdata")));
extern CMS_VOICE_HANDLE *DAT_004b1cf0[1] __attribute__((section(".sdata")));
extern short DAT_004b1cf4 __attribute__((section(".sdata")));
extern short DAT_004b1cf8 __attribute__((section(".sdata")));
extern short DAT_004b1cfc __attribute__((section(".sdata")));

extern "C" int sceSifBindRpc(void *, unsigned int, int);
extern "C" int CreateSema(SemaParam *);
extern "C" int WaitSema(int);
extern "C" int SignalSema(int);
extern "C" void *sceSifAllocIopHeap(int);
extern "C" int sceSifCallRpc(void *, unsigned int, int, void *, int, void *, int, void *, void *);
extern "C" int sceCdMmode(int);
void CmsStrLoadQueInit(void);

void classCMS_EE::Cms_SysInit(int bgm_num, int arg2, int arg3, unsigned char media)
{
    int cnt;
    int adr;
    int size;
    SemaParam SemParam;

    while (sceSifBindRpc(DAT_00526960, 0x20030314, 0) < 0) {
        for (cnt = 0; cnt < 1000; cnt++) {
            __I_nop();
            __I_nop();
            __I_nop();
            __I_nop();
        }
    }
    DAT_00524660 = media;
    DAT_00524661 = 0;
    DAT_005246b4 = 1;
    SemParam.initCount = 1;
    SemParam.maxCount = 1;
    DAT_005246b5 = bgm_num;
    DAT_005246b6 = 0x3fff;
    DAT_005246b8 = 0x3fff;
    DAT_005246ba = 0;
    DAT_00524668 = CreateSema(&SemParam);
    size = 0;
    adr = 0;
    if (bgm_num)
        adr = (int)sceSifAllocIopHeap((bgm_num << 16) + 0x2000);
    for (cnt = 0; cnt < 6; cnt++) {
        DAT_00524670[cnt] = adr;
        DAT_00524690[cnt] = 0x10000;
        size += 0x10000;
        adr += 0x10000;
    }
    DAT_005246b0 = adr;
    DAT_004b1cf4 = 6;
    for (cnt = 0; cnt < 6; cnt++) {
        *((unsigned char *)&DAT_005249a0[0].mId + cnt * sizeof(DAT_005249a0[0])) = cnt;
        DAT_00525470[cnt] = &DAT_005249a0[cnt];
    }
    DAT_004b1cf8 = 2;
    for (cnt = 0; cnt < 2; cnt++) {
        *((unsigned char *)&DAT_005251d0[0].mId + cnt * sizeof(DAT_005251d0[0])) = cnt;
        DAT_004b1ce8[cnt] = &DAT_005251d0[cnt];
    }
    DAT_004b1cfc = 1;
    for (cnt = 0; cnt < 1; cnt++) {
        *((unsigned char *)&DAT_005252e0[0].mId + cnt * sizeof(DAT_005252e0[0])) = cnt;
        DAT_004b1cf0[cnt] = &DAT_005252e0[cnt];
    }
    DAT_004b1ce4 = 32;
    for (cnt = 0; cnt < 32; cnt++) {
        DAT_00524920[cnt] = &DAT_005246c0[cnt];
    }
    CmsStrLoadQueInit();
    WaitSema(DAT_00524668);
    for (size = 0; size < 5; size++) {
        if (sceSifCallRpc(DAT_00526960, 0x10000, 0, DAT_00524670, 76, 0, 0, 0, 0) == 0)
            break;
    }
    SignalSema(DAT_00524668);
    if (media == 1)
        sceCdMmode(2);
    if ((int)media == 0)
        sceCdMmode(1);
}

#pragma opt_unroll_loops reset
#pragma opt_strength_reduction reset
#pragma opt_rotateloops reset
#pragma opt_lifetimes reset
#pragma opt_dead_assignments reset

#endif
