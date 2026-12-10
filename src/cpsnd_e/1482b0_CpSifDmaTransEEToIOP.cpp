// Recovered from cpsnd_e.cpp: CpSifDmaTransEEToIOP at 0x1482b0, 520 bytes.
// small clean C

// CpSifDmaTransEEToIOP at 0x1482b0, 520 bytes. Recovered from cpsnd_e.c.
// SIF-DMAs size bytes from EE src to IOP dst, using the thread-context
// (mode 0) or interrupt-context (mode 1) library calls, and waits for the
// transfer to finish. Returns 0, or -1 (too big), -2/-4 (bad mode),
// -3 (DMA not queued).

#ifndef RECOVERED_CPSIFDMATRANSEETOIOP_CPP
#define RECOVERED_CPSIFDMATRANSEETOIOP_CPP

struct sceSifDmaData {
    unsigned int data;
    unsigned int addr;
    unsigned int size;
    unsigned int mode;
};

extern sceSifDmaData DAT_004c9100;
extern volatile unsigned int DAT_004b1bb4 __attribute__((section(".sdata")));
extern char DAT_0049dc40[];
extern char DAT_0049dc80[];
extern char DAT_0049dcc0[];

extern "C" void FUN_00126f60(char *, ...);
extern "C" void SyncDCache(void *, void *);
extern "C" void iSyncDCache(void *, void *);
extern "C" unsigned int sceSifSetDma(sceSifDmaData *, int);
extern "C" unsigned int isceSifSetDma(sceSifDmaData *, int);
extern "C" int sceSifDmaStat(unsigned int);
extern "C" int isceSifDmaStat(unsigned int);

extern "C" int CpSifDmaTransEEToIOP(unsigned int src, unsigned int dst, unsigned int size, unsigned int mod, unsigned int mode)
{
    int ret = 0;
    int sifret;

    if (size > 0xffff0) {
        FUN_00126f60(DAT_0049dc40);
        ret = -1;
    } else {
        switch (mode) {
        case 0:
            do {
                DAT_004c9100.data = src;
                DAT_004c9100.addr = dst;
                DAT_004c9100.size = size;
                DAT_004c9100.mode = mod;
                SyncDCache((void *)src, (void *)(src + size));
                DAT_004b1bb4 = sceSifSetDma(&DAT_004c9100, 1);
            } while (DAT_004b1bb4 == 0);
            break;
        case 1:
            do {
                DAT_004c9100.data = src;
                DAT_004c9100.addr = dst;
                DAT_004c9100.size = size;
                DAT_004c9100.mode = mod;
                iSyncDCache((void *)src, (void *)(src + size));
                DAT_004b1bb4 = isceSifSetDma(&DAT_004c9100, 1);
            } while (DAT_004b1bb4 == 0);
            break;
        default:
            FUN_00126f60(DAT_0049dc80);
            ret = -2;
            goto end;
        }
        if (DAT_004b1bb4 == 0) {
            FUN_00126f60(DAT_0049dcc0);
            ret = -3;
            goto end;
        }
        do {
            switch (mode) {
            case 0:
                sifret = sceSifDmaStat(DAT_004b1bb4);
                break;
            case 1:
                sifret = isceSifDmaStat(DAT_004b1bb4);
                break;
            default:
                FUN_00126f60(DAT_0049dc80);
                ret = -4;
            goto end;
            }
        } while (sifret >= 0);
    }
end:
    return ret;
}

#endif
