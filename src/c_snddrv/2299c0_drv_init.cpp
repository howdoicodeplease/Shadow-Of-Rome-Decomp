// Recovered from c_snddrv.cpp: drv_init at 0x2299c0, 552 bytes.
// small clean C

// classSNDDRV::drv_init at 0x2299c0, 552 bytes. Recovered from c_snddrv.cpp.
// Starts the EE side of the sound driver: the RPC/communication threads,
// loads the two IOP modules (retrying until each loads), binds the RPC
// clients, resets the driver status block, then sets up the CMS loader and
// registers the three sound image files.

#ifndef RECOVERED_DRV_INIT_CPP
#define RECOVERED_DRV_INIT_CPP

struct arg_cpdriverthread {
    int c0e;
    int c1e;
    int iflg;
    int tspc;
    unsigned short dth;
    unsigned short crth;
    unsigned short cr2th;
    unsigned short weth;
    unsigned short adsth;
    unsigned short comod;
};

struct SND_IOP_VCH {
    unsigned char _pad_0[7];
    unsigned char mStatus;          // +0x7
    unsigned char _pad_8[8];
};

struct SND_IOP_STAT {
    unsigned char _pad_0[8];
    int m8;                         // +0x8
    unsigned char _pad_c[0x20 - 0xc];
    SND_IOP_VCH mVch[48];           // +0x20
};

struct SND_STRM {
    int m0;
    unsigned char _pad_4[0xc];
};

class classCMS_EE {
public:
    void Cms_SysInit(int, int, int, unsigned char);
    void Cms_ImageRegist(unsigned char, char *, unsigned int *, char **);
};

class classSNDDRV {
public:
    unsigned char _pad_0[0x2f90];
    SND_STRM mStrm[4];              // +0x2f90
    unsigned char _pad_2fd0[0x3190 - 0x2fd0];
    int m3190;                      // +0x3190
    unsigned char _pad_3194[0x31bc - 0x3194];
    int m31bc;                      // +0x31bc
    unsigned char _pad_31c0[4];
    int m31c4;                      // +0x31c4
    int m31c8;                      // +0x31c8
    void drv_init(void);
};

extern arg_cpdriverthread DAT_004c8bc0;
extern SND_IOP_STAT DAT_004c8cc0;
extern classCMS_EE DAT_00523f00;
extern char DAT_0049f280[];
extern char DAT_0049f2a0[];
extern char DAT_0049f2c0[];
extern char DAT_0049f2d0[];
extern char DAT_0049f2e0[];
extern unsigned int DAT_0045b1a0[];
extern unsigned int DAT_0045c510[];
extern unsigned int DAT_0045c600[];

extern "C" void FUN_001491a0(void);
extern "C" void CpCreateEEComReceiveThread(int prio, int stacksize);
extern "C" void CpCreateEEComPublishThread(int prio, int stacksize);
extern "C" char CpMakeSnddrvInitStr(char *s, arg_cpdriverthread *arg);
extern "C" int sceSifLoadModule(const char *, int, const char *);
extern "C" void CpEEInit_RpcClient(void);
extern "C" void CpExchangeTransBuffer(void);
extern "C" void *CpCall_IOPSndDriver_2(unsigned int command, void *data);
extern "C" void *memset(void *, int, unsigned int);

void classSNDDRV::drv_init(void)
{
    unsigned int cnt0;
    char snddrv_arg[256];

    FUN_001491a0();
    CpCreateEEComReceiveThread(10, 0x1000);
    CpCreateEEComPublishThread(1, 0x1000);
    DAT_004c8bc0.comod = 0;
    DAT_004c8bc0.c0e = 0x1ffff;
    DAT_004c8bc0.c1e = 0x1fffff;
    DAT_004c8bc0.iflg = 1;
    DAT_004c8bc0.tspc = 4167;
    DAT_004c8bc0.dth = 27;
    DAT_004c8bc0.adsth = 23;
    DAT_004c8bc0.crth = 27;
    DAT_004c8bc0.cr2th = 27;
    DAT_004c8bc0.weth = 27;
    while (sceSifLoadModule(DAT_0049f280, CpMakeSnddrvInitStr(snddrv_arg, &DAT_004c8bc0), snddrv_arg) < 0)
        ;
    while (sceSifLoadModule(DAT_0049f2a0, 0, 0) < 0)
        ;
    CpEEInit_RpcClient();
    CpExchangeTransBuffer();
    DAT_004c8cc0.m8 = 0;
    CpCall_IOPSndDriver_2(0x70000, &DAT_004c8cc0);
    m31c4 = 0;
    m31c8 = 0;
    memset(&DAT_004c8cc0, 0, 800);
    cnt0 = 48;
    do {
        cnt0--;
        DAT_004c8cc0.mVch[cnt0].mStatus = 0xff;
    } while (cnt0);
    m3190 = 10000;
    cnt0 = 4;
    do {
        cnt0--;
        mStrm[cnt0].m0 = 0;
    } while (cnt0);
    DAT_00523f00.Cms_SysInit(6, 1, 2, 1);
    DAT_00523f00.Cms_ImageRegist(0, DAT_0049f2c0, DAT_0045b1a0, 0);
    DAT_00523f00.Cms_ImageRegist(1, DAT_0049f2d0, DAT_0045c510, 0);
    DAT_00523f00.Cms_ImageRegist(2, DAT_0049f2e0, DAT_0045c600, 0);
    m31bc = 0;
}

#endif
