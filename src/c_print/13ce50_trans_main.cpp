// Recovered from c_print.cpp: trans_main at 0x13ce50, 320 bytes.
// small thread: classPRINT::trans_main

#ifndef RECOVERED_TRANS_MAIN_CPP
#define RECOVERED_TRANS_MAIN_CPP

// classPRINT::trans_main  0x13ce50  (320 bytes)  from c_print.cpp
// Walk the queued print records (x, y, then a glyph record whose bits
// 12-13 pick the font) and emit each through trans_mm or trans_ss, then
// queue a texture-flush register packet on the print OT.

class classSYSTEM {
public:
    void *packet_malloc(unsigned int size);
};

class classPRIM_OT {
public:
    void entry(void *pPacket, unsigned int pri);
};

struct REG {
    unsigned int mTag;
    unsigned int mAttr;
    unsigned long mData;    // +0x8
};

class PRINT_WK {
public:
    unsigned char Moji_buff[4096];
    unsigned char *pBuff_ptr;   // +0x1000
};

class classPRINT {
public:
    void trans_main(PRINT_WK *pMoji);
    unsigned char *trans_mm(unsigned char *pBuff, short x, short y, PRINT_WK *pMoji);
    unsigned char *trans_ss(unsigned char *pBuff, short x, short y, PRINT_WK *pMoji);
};

extern classSYSTEM DAT_004ea140;
extern classPRIM_OT DAT_004f0800;

void classPRINT::trans_main(PRINT_WK *pMoji)
{
    unsigned char *pBuff0;
    unsigned char *pBuff1;
    unsigned short Pos_x;
    unsigned short Pos_y;
    REG *pReg;

    pBuff1 = pMoji->pBuff_ptr;
    if (pBuff1 == pMoji->Moji_buff)
        return;
    pBuff0 = pMoji->Moji_buff;
    do {
        Pos_x = *(unsigned short *)pBuff0;
        Pos_y = *(unsigned short *)(pBuff0 + 2);
        pBuff0 += 4;
        switch (*(unsigned short *)pBuff0 & 0x3000) {
        case 0:
            pBuff0 = trans_mm(pBuff0, Pos_x, Pos_y, pMoji);
            break;
        case 0x1000:
            pBuff0 = trans_ss(pBuff0, Pos_x, Pos_y, pMoji);
            break;
        case 0x2000:
            pBuff0 = trans_ss(pBuff0, Pos_x, Pos_y, pMoji);
            break;
        }
    } while (!(pBuff0 >= pBuff1));
    if ((pReg = (REG *)DAT_004ea140.packet_malloc(16)) != 0) {
        pReg->mTag = 0x80000000;
        pReg->mAttr = 0x04100015;
        pReg->mData = 0x61;
        DAT_004f0800.entry(pReg, 6);
    }
}

#endif
