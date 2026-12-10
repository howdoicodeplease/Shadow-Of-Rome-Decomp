// Recovered from cpsnd_e.cpp: CpCall_IOPSndDriver_2 at 0x148830, 1380 bytes.
// same WAIT_RPC macro shape as CpCall_IOPSndDriver_3; case labels listed in reverse of the compare order; no DWARF symbol, extern C name

#ifndef RECOVERED_CPCALL_IOPSNDDRIVER_2_CPP
#define RECOVERED_CPCALL_IOPSNDDRIVER_2_CPP

struct SEMA_PARAM {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};

struct sceSifClientData {
    unsigned char _pad_0[0x30];
};

extern int DAT_004b1be8 __attribute__((section(".sdata")));
extern char DAT_0049dda0[];
extern char DAT_0049de00[];
extern sceSifClientData DAT_004c9200;
extern unsigned char DAT_004d2f00[];

extern "C" void FUN_00126f60(char *, ...);
extern "C" int FUN_0010ece0(SEMA_PARAM *);
extern "C" int FUN_0010ea60(int, void (*)(void), void *);
extern "C" int FUN_0010ed20(int);
extern "C" int FUN_0010ecf0(int);
extern "C" int FUN_00112e28(sceSifClientData *);
extern "C" int FUN_00112c28(sceSifClientData *, unsigned int, unsigned int, void *, int, void *, int, void (*)(void *), void *);
extern "C" void FUN_00149260(void);
extern "C" void _CpCB_Null(void *);

#define WAIT_RPC() \
    while (FUN_00112e28(&DAT_004c9200) == 1) { \
        SEMA_PARAM s; \
        FUN_00126f60(DAT_0049dda0); \
        s.initCount = 0; \
        s.maxCount = 1; \
        DAT_004b1be8 = FUN_0010ece0(&s); \
        if (DAT_004b1be8 >= 0) { \
            FUN_0010ea60(1, FUN_00149260, 0); \
            FUN_0010ed20(DAT_004b1be8); \
            FUN_0010ecf0(DAT_004b1be8); \
        } \
    }

extern "C" void *CpCall_IOPSndDriver_2(unsigned int command, void *data)
{
    if (!data && !command)
        return 0;
    switch (command & 0xffff0000) {
    case 0x800000:
        WAIT_RPC();
        while (FUN_00112c28(&DAT_004c9200, command, 0, data, 0, DAT_004d2f00, 4, 0, 0) != 0)
            ;
        return DAT_004d2f00;
    case 0x310000:
        WAIT_RPC();
        while (FUN_00112c28(&DAT_004c9200, command, 0, data, 0, DAT_004d2f00, 16, 0, 0) != 0)
            ;
        return DAT_004d2f00;
    case 0x40000:
    case 0x70000:
    case 0x140000:
    case 0x150000:
    case 0x60000:
        WAIT_RPC();
        while (FUN_00112c28(&DAT_004c9200, command, 0, data, 800, DAT_004d2f00, 4, 0, 0) != 0)
            ;
        return DAT_004d2f00;
    case 0x260000:
        WAIT_RPC();
        while (FUN_00112c28(&DAT_004c9200, command, 0, data, 136, DAT_004d2f00, 4, 0, 0) != 0)
            ;
        return DAT_004d2f00;
    case 0x270000:
        WAIT_RPC();
        while (FUN_00112c28(&DAT_004c9200, command, 0, data, 136, DAT_004d2f00, 4, _CpCB_Null, 0) != 0)
            ;
        break;
    case 0x2c0000:
        WAIT_RPC();
        while (FUN_00112c28(&DAT_004c9200, command, 0, data, 0, DAT_004d2f00, 4, 0, 0) != 0)
            ;
        break;
    default:
        FUN_00126f60(DAT_0049de00);
        break;
    }
    return DAT_004d2f00;
}

#endif
