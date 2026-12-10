// Recovered from cpsnd_e.cpp: _CpDivideEECom at 0x147f10, 340 bytes.
// _CpDivideEECom

#ifndef RECOVERED__CPDIVIDEEECOM_CPP
#define RECOVERED__CPDIVIDEEECOM_CPP

// _CpDivideEECom  0x147f10  (340 bytes)  from cpsnd_e.c
// Dispatches a command from the IOP sound driver to the EE side: command 1
// starts a DMA transfer to the IOP (or returns the address when DMA is
// off), commands 2-5 store the argument in the uncached gEEStat block; the
// result word is returned through a static buffer.

struct jamloadsetcom {
    int no;
    int com;
    unsigned int arg_1;             // +0x8
    unsigned int arg_2;             // +0xc
    unsigned int arg_3;             // +0x10
    unsigned int arg_4;             // +0x14
    unsigned int arg_5;             // +0x18
};

struct EE_STAT {
    unsigned char _pad_0[0x20];
    unsigned int m20;
    unsigned char _pad_24[0xc];
    unsigned int m30;
    unsigned char _pad_34[0xc];
    unsigned int m40;
    unsigned char _pad_44[0xc];
    unsigned int m50;
};

extern EE_STAT gEEStat;
extern unsigned short DAT_004b1be4 __attribute__((section(".sdata")));
extern int DAT_004b1bf0 __attribute__((section(".sdata")));
extern unsigned char DAT_0049dbd0[];

extern "C" int CpSifDmaTransEEToIOP(unsigned int src, unsigned int dst, unsigned int size,
                                    unsigned int mode, unsigned int flag);
extern "C" void func_126f60(const char *);

#define EE_STAT_UNCACHED ((EE_STAT *)((unsigned int)&gEEStat | 0x20000000))

void *_CpDivideEECom(unsigned int com, void *data, int)
{
    void *retPtr;
    jamloadsetcom *p;

    retPtr = 0;
    switch (com & 0xffff0000) {
    case 0x10000:
        p = (jamloadsetcom *)data;
        if (DAT_004b1be4 == 1) {
            retPtr = (void *)p->arg_1;
        } else {
            DAT_004b1bf0 = CpSifDmaTransEEToIOP(p->arg_1, p->arg_2, p->arg_3, p->arg_4, p->arg_5);
            retPtr = &DAT_004b1bf0;
        }
        break;
    case 0x20000:
        EE_STAT_UNCACHED->m30 = ((jamloadsetcom *)data)->arg_1;
        DAT_004b1bf0 = 0;
        retPtr = &DAT_004b1bf0;
        break;
    case 0x30000:
        EE_STAT_UNCACHED->m20 = ((jamloadsetcom *)data)->arg_1;
        DAT_004b1bf0 = 0;
        retPtr = &DAT_004b1bf0;
        break;
    case 0x40000:
        EE_STAT_UNCACHED->m40 = ((jamloadsetcom *)data)->arg_1;
        DAT_004b1bf0 = 0;
        retPtr = &DAT_004b1bf0;
        break;
    case 0x50000:
        EE_STAT_UNCACHED->m50 = ((jamloadsetcom *)data)->arg_1;
        DAT_004b1bf0 = 0;
        retPtr = &DAT_004b1bf0;
        break;
    default:
        func_126f60((const char *)DAT_0049dbd0);
        break;
    }
    return retPtr;
}

#endif
