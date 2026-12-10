// Recovered from c_screfc.cpp: end_packet at 0x2e4770, 492 bytes.
// big10 clean C

// classSCREFC::end_packet at 0x2e4770, 492 bytes.
// Closes the open packet: finishes the pending GIF tag (loop count from the
// packet size, register count and mode), writes the DMA cnt/direct tag at
// the top and, for a display level, an end tag and the display list entry.
// Returns the end of the packet, or 0 when nothing was open.

#ifndef RECOVERED_END_PACKET_CPP
#define RECOVERED_END_PACKET_CPP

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

class classSCREFC {
public:
    unsigned char pad0000[0x2000];
    SCREFC_MODULE mModule[21];  // +0x2000
    unsigned char pad7400[0x7820 - 0x7400];
    SCREFC_PKT_STATE pkt;       // +0x7820
    SCREFC_PKT_STATE mStack[2]; // +0x7850
    unsigned int mStack_num;    // +0x78b0

    void close_tag(void);
    QWORD *end_packet(int displv);
};

class classDISPLAY_LIST {
public:
    void entry(void *pTop, void *pEnd, unsigned int displv);
};

extern classDISPLAY_LIST DAT_004ec4f0;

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

QWORD *classSCREFC::end_packet(int displv)
{
    QWORD *pEnd_tag;
    int n;

    if (pkt.pOt == 0) {
        return 0;
    }
    if (pkt.pTag == 0) {
        return 0;
    }
    close_tag();
    pEnd_tag = (QWORD *)pkt.pCur;
    n = (pkt.pCur - pkt.pTop) / 16 - 1;
    if (n == 0) {
        return 0;
    }
    if (displv >= 0) {
        pkt.pCur += 16;
        *(u_long *)pkt.pTop = (u_long)(unsigned int)n | 0x10000000;
        ((unsigned int *)pkt.pTop)[2] = 0;
        ((unsigned int *)pkt.pTop)[3] = n | 0x50000000;
        *(u_long *)pEnd_tag = 0x70000000;
        ((unsigned int *)pEnd_tag)[2] = 0;
        ((unsigned int *)pEnd_tag)[3] = 0;
        DAT_004ec4f0.entry(pkt.pOt, pEnd_tag, displv);
        pkt.pOt = 0;
    } else {
        *(u_long *)pkt.pTop = (u_long)(unsigned int)n | 0x10000000;
        ((unsigned int *)pkt.pTop)[2] = 0;
        ((unsigned int *)pkt.pTop)[3] = n | 0x50000000;
    }
    pkt.pTop = 0;
    pkt.pTag = 0;
    return pEnd_tag;
}

#endif
