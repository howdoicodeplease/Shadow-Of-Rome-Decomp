// Recovered from cpsnd_e.cpp: CpInit_Gloval_EE at 0x1491a0, 188 bytes.
// small thread clean C (extern C, .c unit)

#ifndef RECOVERED_CPINIT_GLOVAL_EE_CPP
#define RECOVERED_CPINIT_GLOVAL_EE_CPP

// CpInit_Gloval_EE  0x1491a0  (188 bytes)  from cpsnd_e.c
// Clears the EE-side sound driver globals; two buffers are cleared through
// their uncached (0x20000000) mirror.

extern unsigned int DAT_004b1bb4 __attribute__((section(".sdata")));
extern unsigned int DAT_004b1bb8 __attribute__((section(".sdata")));
extern unsigned int DAT_004b1bbc __attribute__((section(".sdata")));
extern unsigned char DAT_004c8c00[];
extern unsigned char DAT_004c8cc0[];
extern unsigned char DAT_004c9000[];
extern unsigned char DAT_004c9040[];
extern unsigned char DAT_004c9100[];
extern unsigned char DAT_004c9140[];
extern unsigned char DAT_004c91c0[];

extern "C" void FUN_00125d58(void *, int, unsigned int);

extern "C" void CpInit_Gloval_EE(void)
{
    FUN_00125d58(DAT_004c8c00, 0, 176);
    FUN_00125d58(DAT_004c8cc0, 0, 800);
    FUN_00125d58(DAT_004c9000, 0, 16);
    FUN_00125d58(DAT_004c9040, 0, 136);
    FUN_00125d58(DAT_004c9100, 0, 16);
    DAT_004b1bb4 = 0;
    FUN_00125d58((void *)((unsigned int)DAT_004c9140 | 0x20000000), 0, 128);
    DAT_004b1bb8 = 0;
    FUN_00125d58((void *)((unsigned int)DAT_004c91c0 | 0x20000000), 0, 16);
    DAT_004b1bbc = 0;
}

#endif
