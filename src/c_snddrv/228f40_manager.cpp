// Recovered from c_snddrv.cpp: manager at 0x228f40, 388 bytes.
// small thread clean C; static inline snd_req_send needed (loads both requests before the stores; temps are copy-propagated)

#ifndef RECOVERED_MANAGER_CPP
#define RECOVERED_MANAGER_CPP

// classSNDDRV::manager  0x228f40  (388 bytes)  from c_snddrv.cpp
// Per-frame sound driver update: clears the IOP command buffer, reads the
// driver status, kills finished SEs, checks the voice channels, sends the
// extracted sound data and any pending reverb/volume request, then runs
// the auto delay system and the torch SE controller.

struct SND_COM_ENTRY {
    unsigned char _pad_0[7];
    unsigned char mCh;              // +0x7
    unsigned char _pad_8[8];
};

struct SND_COM_BUFF {
    unsigned char _pad_0[8];
    unsigned int m8;                // +0x8
    unsigned int mc;                // +0xc
    unsigned char _pad_10[0x10];
    SND_COM_ENTRY mEntry[48];       // +0x20
};

struct SND_STATUS {
    unsigned int m0;
    unsigned int m4;
    unsigned int m8;
    unsigned int mc;
};

class classSNDDRV {
public:
    unsigned char _pad_0[0x3171];
    unsigned char mSdt_req;         // +0x3171
    unsigned char _pad_3172[0x31b4 - 0x3172];
    unsigned int mSdt_result;       // +0x31b4
    unsigned char _pad_31b8[0x31c4 - 0x31b8];
    unsigned int mReq0;             // +0x31c4
    unsigned int mReq1;             // +0x31c8
    unsigned int mStat0;            // +0x31cc
    unsigned int mStat1;            // +0x31d0
    unsigned int manager(void);
    void se_kill_ex(void);
    void check_vch(void);
    int sdt_extraction(void);
    void auto_delay_system(void);
};

extern SND_COM_BUFF DAT_004c8cc0;
extern SND_STATUS DAT_00504c60;

extern "C" void *memset(void *, int, unsigned int);
extern "C" void *CpCall_IOPSndDriver(unsigned int command, void *data);
extern "C" void *CpCall_IOPSndDriver_2(unsigned int command, void *data);
extern "C" void FUN_00147880(void);
void WepTorch_SE_Controler(void);

static inline void snd_req_send(unsigned int req0, unsigned int req1)
{
    DAT_004c8cc0.m8 = req0;
    DAT_004c8cc0.mc = req1;
    CpCall_IOPSndDriver(0x320000, &DAT_004c8cc0);
}

unsigned int classSNDDRV::manager(void)
{
    unsigned char cnt0;

    memset(&DAT_004c8cc0, 0, 800);
    cnt0 = 48;
    do {
        cnt0--;
        DAT_004c8cc0.mEntry[cnt0].mCh = 255;
    } while (cnt0);
    DAT_00504c60 = *(SND_STATUS *)CpCall_IOPSndDriver_2(0x310000, 0);
    mStat0 = DAT_00504c60.m0;
    mStat1 = DAT_00504c60.m4;
    se_kill_ex();
    mStat0 = DAT_00504c60.m0;
    mStat1 = DAT_00504c60.m4;
    check_vch();
    if (mSdt_req > 0 && sdt_extraction())
        mSdt_result = (unsigned int)CpCall_IOPSndDriver(0x300000, &DAT_004c8cc0);
    if (mReq0 || mReq1) {
        snd_req_send(mReq0, mReq1);
    }
    mReq1 = 0;
    mReq0 = 0;
    FUN_00147880();
    if (mSdt_result)
        mSdt_req = 0;
    auto_delay_system();
    WepTorch_SE_Controler();
    return 0;
}

#endif
