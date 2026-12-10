// Recovered from c_screfc.cpp: end_module at 0x2e2cb0, 1072 bytes.
// classSCREFC::end_module

// Recovered from c_screfc.cpp: end_module at 0x2e2cb0, 1072 bytes.
// classSCREFC::end_module: closes the packet module opened by begin_module.
// It finishes the pending GIF tag, writes the DMA cnt tag at the top and a
// ret tag at the end, copies the module out of the work buffer into its own
// memory for the current frame buffer and pops the packet state. Returns
// the module, or 0 when nothing was built.

#ifndef RECOVERED_END_MODULE_CPP
#define RECOVERED_END_MODULE_CPP

typedef unsigned long u_long;
typedef unsigned int QWORD[4];

class SCREFC_MODULE {
public:
    void *pData[2];
    unsigned char *pBase;
    unsigned short size;
    unsigned short mark_pt;
    unsigned short mark[504];
};

struct SCREFC_PKT_STATE {
    u_long regs;                // +0x00
    unsigned int nreg;          // +0x08
    unsigned int flg;           // +0x0c
    u_long *pTag;               // +0x10
    unsigned char *pTop;        // +0x14
    void *pOt;                  // +0x18
    unsigned char *pCur;        // +0x1c
    SCREFC_MODULE *pModule;     // +0x20
    unsigned char za_cache;     // +0x24
    unsigned char m25;          // +0x25
    unsigned char m26;          // +0x26
    unsigned char m27;          // +0x27
    unsigned int m28;           // +0x28
};

class classHEAP;

class classSCREFC {
public:
    unsigned char pad0000[0x2000];
    SCREFC_MODULE mModule[21];  // +0x2000
    unsigned char pad7400[0x7820 - 0x7400];
    SCREFC_PKT_STATE pkt;       // +0x7820
    SCREFC_PKT_STATE mStack[2]; // +0x7850
    unsigned int mStack_num;    // +0x78b0

    void close_tag(void);
    SCREFC_MODULE *end_module(void);
};

extern int DAT_004bd6c0;

extern "C" void *malloc(classHEAP *, unsigned int, int);
extern "C" void *FUN_00125ba0(void *, const void *, unsigned int);

inline void classSCREFC::close_tag(void)
{
    unsigned int n;
    unsigned int nloop;

    if (pkt.regs) {
        n = (pkt.pCur - (unsigned char *)pkt.pTag) / 16 - 1;
        if (pkt.flg == 1) {
            n <<= 1;
        }
        if (pkt.nreg) {
            nloop = n / pkt.nreg;
        } else {
            nloop = n >> 4;
        }
        if (pkt.flg == 2) {
            nloop = n;
        }
        pkt.pTag[0] = (u_long)pkt.nreg << 60 | ((u_long)pkt.flg << 58 | ((u_long)nloop | 0x8000));
        pkt.pTag[1] = pkt.regs;
        pkt.flg = 0;
        pkt.nreg = 0;
        pkt.regs = 0;
    }
}

SCREFC_MODULE *classSCREFC::end_module(void)
{
    SCREFC_MODULE *pMod;
    QWORD *pEnd_tag;
    int n;
    int size;

    pMod = pkt.pModule;
    if (pMod == 0) {
        return 0;
    }
    pkt.pModule = 0;
    if (pkt.pTag == 0) {
        pkt = mStack[--mStack_num];
        return 0;
    }
    close_tag();
    pEnd_tag = (QWORD *)pkt.pCur;
    pkt.pCur += 16;
    n = ((unsigned char *)pEnd_tag - pkt.pTop) / 16 - 1;
    if (n == 0) {
        pkt = mStack[--mStack_num];
        return 0;
    }
    *(u_long *)pkt.pTop = (u_long)(unsigned int)n | 0x10000000;
    ((unsigned int *)pkt.pTop)[2] = 0;
    ((unsigned int *)pkt.pTop)[3] = n | 0x50000000;
    *(u_long *)pEnd_tag = 0x60000000;
    ((unsigned int *)pEnd_tag)[2] = 0;
    ((unsigned int *)pEnd_tag)[3] = 0;
    size = ((unsigned char *)pEnd_tag - pMod->pBase) / 16 + 1;
    if (size == 0) {
        pkt = mStack[--mStack_num];
        return 0;
    }
    pMod->size = size;
    pMod->pData[pkt.m28] = malloc((classHEAP *)&DAT_004bd6c0, size * 16, 16);
    if (pMod->pData[pkt.m28] == 0) {
        return 0;
    }
    FUN_00125ba0(pMod->pData[pkt.m28], pMod->pBase, size * 16);
    pkt = mStack[--mStack_num];
    return pMod;
}

#endif
