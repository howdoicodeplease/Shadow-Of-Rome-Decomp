// _CpEEComReceiveThread  0x148070  (100 bytes)  from cpsnd_e.c
// _CpEEComReceiveThread.  Starts the EE/SPU2 receive thread: initialise the
// SPU2 transfer area, install the receive callback, then start the thread.
//
// The global read from gp-28328 is the emulated SPU2 base pointer at 0x4b1bc8;
// declaring it in .sdata and building with --gp 0x4b8a70 reproduces retail's
// `lw a1,-28328(gp)`.  The data-structure addresses must be extern symbols
// (bound with --defsym), not integer casts: symbol references give retail's
// `lui`+`addiu` in the argument registers, while `(void *)0x...` makes MWCC
// materialise a scratch `lui`+`ori` pair.

extern int DAT_004b1bc8 __attribute__((section(".sdata")));
extern unsigned char DAT_004d3560[];
extern unsigned char DAT_004d3580[];
extern unsigned char DAT_00147f10[];
extern unsigned char DAT_004d2880[];

extern "C" void FUN_00112e68(void *, int);
extern "C" void FUN_00112f00(void *, int, void *, void *, int, int, void *);
extern "C" void FUN_00113318(void *);

void _CpEEComReceiveThread(void *arg)
{
    FUN_00112e68(DAT_004d3560, DAT_004b1bc8);
    FUN_00112f00(DAT_004d3580, 0x77777779, DAT_00147f10, DAT_004d2880,
                 0, 0, DAT_004d3560);
    FUN_00113318(DAT_004d3560);
}
