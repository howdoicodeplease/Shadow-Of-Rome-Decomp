// Recovered from c_screfc.cpp: begin_module at 0x2e30e0, 340 bytes.
// big10 clean C

// Recovered from c_screfc.cpp: classSCREFC::begin_module at 0x2e30e0, 340 bytes.
// Pushes the packet state, then starts a new packet module: the given one,
// or the first free slot that is not the current module. Returns 0 (with a
// message) when no module is free.

#ifndef RECOVERED_BEGIN_MODULE_CPP
#define RECOVERED_BEGIN_MODULE_CPP

typedef unsigned long u_long;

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
    unsigned int pad18;         // +0x18
    unsigned char *pCur;        // +0x1c
    SCREFC_MODULE *pModule;     // +0x20
    unsigned char za_cache;     // +0x24
    unsigned char m25;          // +0x25
    unsigned char m26;          // +0x26
    unsigned char m27;          // +0x27
    unsigned int m28;           // +0x28
};

class classSCREFC {
public:
    unsigned char pad0000[0x2000];
    SCREFC_MODULE mModule[21];  // +0x2000
    unsigned char pad7400[0x7820 - 0x7400];
    SCREFC_PKT_STATE pkt;       // +0x7820
    SCREFC_PKT_STATE mStack[2]; // +0x7850
    unsigned int mStack_num;    // +0x78b0

    unsigned char begin_module(SCREFC_MODULE *pMod);
};

extern "C" int printf(const char *, ...);
extern char DAT_004a0720[];

unsigned char classSCREFC::begin_module(SCREFC_MODULE *pMod)
{
    unsigned int i;
    SCREFC_MODULE *pTmp;
    unsigned char *p;

    mStack[mStack_num++] = pkt;
    if (pMod == 0) {
        for (i = 0; i < 21; i++) {
            pTmp = &mModule[i];
            if (pTmp != pkt.pModule && pTmp->pData[0] == 0 && pTmp->pData[1] == 0) {
                pMod = pTmp;
                break;
            }
        }
        if (pMod == 0) {
            printf(DAT_004a0720);
            return 0;
        }
    }
    pkt.pModule = pMod;
    pkt.pModule->pBase = pkt.pCur;
    pkt.pModule->mark_pt = 0;
    pkt.pCur = pkt.pModule->pBase;
    p = pkt.pCur;
    pkt.pCur = p + 16;
    pkt.pTop = p;
    pkt.pTag = 0;
    pkt.regs = 0;
    pkt.nreg = 0;
    pkt.flg = 0;
    return 1;
}

#endif
