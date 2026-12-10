// Recovered from cpsnd_e.cpp: CpCall_IOPSndDriver at 0x148da0, 204 bytes.
// small thread clean C (extern C, .c unit)

#ifndef RECOVERED_CPCALL_IOPSNDDRIVER_CPP
#define RECOVERED_CPCALL_IOPSNDDRIVER_CPP

// CpCall_IOPSndDriver  0x148da0  (204 bytes)  from cpsnd_e.c
// Queues a command (and an 800-byte payload) for the IOP sound driver ring.

extern signed char DAT_004b1bc0 __attribute__((section(".sdata")));
extern signed char DAT_004b1bc4 __attribute__((section(".sdata")));
extern unsigned int DAT_004c9260[];
extern unsigned char DAT_004c92e0[][800];
extern char DAT_0049de40[];
extern unsigned char DAT_004d2bc0[];

extern "C" void FUN_00125ba0(void *, void *, unsigned int);
extern "C" void FUN_00126f60(char *, ...);

extern "C" void *CpCall_IOPSndDriver(unsigned int command, void *data)
{
    if (!data && !command)
        return 0;
    DAT_004c9260[DAT_004b1bc0] = command;
    if (data)
        FUN_00125ba0(DAT_004c92e0[DAT_004b1bc0], data, 800);
    DAT_004b1bc0++;
    if (DAT_004b1bc0 >= 32)
        DAT_004b1bc0 = 0;
    if (DAT_004b1bc0 == DAT_004b1bc4) {
        FUN_00126f60(DAT_0049de40);
        while (1)
            ;
    }
    return DAT_004d2bc0;
}

#endif
