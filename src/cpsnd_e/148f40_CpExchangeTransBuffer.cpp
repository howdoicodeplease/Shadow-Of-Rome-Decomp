#ifndef RECOVERED_CPSND_E_CP_EXCHANGE_TRANS_BUFFER_CPP
#define RECOVERED_CPSND_E_CP_EXCHANGE_TRANS_BUFFER_CPP

// Recovered from cpsnd_e.c: CpExchangeTransBuffer at 0x148f40, 116 bytes.
// Publishes the uncached address of gEEStat as the JSLCOM arg_1, asks the IOP
// sound driver for the transfer address (command 0x40000) and stores the
// returned word in gAdrIOPStat, then DMA-transfers 128 bytes from arg_1 to
// that IOP address.  A failing transfer reports via 0x126f60 with the string
// at 0x49dec0.
//
// Both the string and gAdrIOPStat must be symbols: the string gives retail's
// lui 0x4a/addiu -8512 pair (a literal 0x49dec0 produces lui 0x49/ori), and
// gAdrIOPStat is gp-relative (.sdata at 0x4b1bb8).

struct jamloadsetcom {
    int no;
    int com;
    unsigned int arg_1;
    unsigned int arg_2;
};

extern jamloadsetcom gTransJSLCOM;
extern unsigned char gEEStat[];
extern int gAdrIOPStat __attribute__((section(".sdata")));

extern "C" void *CpCall_IOPSndDriver_2(unsigned int command, void *data);
extern "C" int CpSifDmaTransEEToIOP(unsigned int src, unsigned int dst,
                                    unsigned int size, unsigned int mode,
                                    unsigned int flag);
extern "C" void func_126f60(const char *);
extern unsigned char DAT_0049dec0[];

extern "C" void CpExchangeTransBuffer()
{
    void *ret;

    gTransJSLCOM.arg_1 = (unsigned int)gEEStat | 0x20000000;
    ret = CpCall_IOPSndDriver_2(0x40000, &gTransJSLCOM);
    gAdrIOPStat = *(int *)ret;
    if (CpSifDmaTransEEToIOP(gTransJSLCOM.arg_1, gAdrIOPStat, 128, 0, 0) != 0)
        func_126f60((const char *)DAT_0049dec0);
}

#endif
