// Recovered from c_cinesco.cpp: trans at 0x2b2100, 444 bytes.
// group3 clean C

#ifndef RECOVERED_TRANS_CPP
#define RECOVERED_TRANS_CPP

// classCINESCO::trans (0x2b2100): draws the two cinema-scope bars as
// tiles, wrapped in register packets that set and reset the blend state.

class classSYSTEM {
public:
    void *packet_malloc(unsigned int);
};

class classPRIM_OT {
public:
    void entry(void *, unsigned int);
};

class REG {
public:
    unsigned int Tag;
    unsigned int Attribute;
    unsigned long Reg;
};

class TILE_WH {
public:
    unsigned int Tag;
    unsigned int Attribute;
    unsigned char R0;
    unsigned char G0;
    unsigned char B0;
    unsigned char A0;
    unsigned char Fog_r;
    unsigned char Fog_g;
    unsigned char Fog_b;
    unsigned char Fix;
    unsigned short X0;
    unsigned short Y0;
    unsigned int Z0;
    unsigned short W;
    unsigned short H;
    unsigned int reserved;
};

class classCINESCO {
public:
    unsigned char m0;
    unsigned char m1;
    short m2;
    unsigned int m4;

    void trans(unsigned int);
};

extern classSYSTEM System;
extern classPRIM_OT DAT_004f0800;

void classCINESCO::trans(unsigned int rgba)
{
    REG *pReg;
    TILE_WH *pPrim;

    {
    pReg = (REG *)System.packet_malloc(96);
    pReg->Tag = 0x80000000;
    pReg->Attribute = 0x4100048;
    pReg->Reg = 0x5020b;
    DAT_004f0800.entry(pReg, 2);

    pPrim = (TILE_WH *)(pReg + 1);
    pPrim->Tag = 0x80000000;
    pPrim->Attribute = 0x18180046;
    pPrim->Attribute |= 0x32000;
    pPrim->Fix = rgba >> 24;
    *(unsigned int *)&pPrim->R0 = (rgba & 0xffffff) | 0x80000000;
    *(unsigned int *)&pPrim->X0 = 0x79007000;
    pPrim->Z0 = 0xfffffa;
    *(unsigned int *)&pPrim->W = (m2 << 20) | 0x2000;
    DAT_004f0800.entry(pPrim, 2);

    pPrim[1].Tag = 0x80000000;
    pPrim[1].Attribute = 0x18180246;
    pPrim[1].Attribute |= 0x32000;
    pPrim[1].Fix = rgba >> 24;
    *(unsigned int *)&pPrim[1].R0 = (rgba & 0xffffff) | 0x80000000;
    *(unsigned int *)&pPrim[1].X0 = ((4320 - m2) << 19) | 0x7000;
    pPrim[1].Z0 = 0xfffffa;
    *(unsigned int *)&pPrim[1].W = (m2 << 20) | 0x2000;
    DAT_004f0800.entry(&pPrim[1], 2);
    }

    {
    pPrim++;
    pPrim++;
    REG *pReg = (REG *)pPrim;
    pReg->Tag = 0x80000000;
    pReg->Attribute = 0x4100048;
    pReg->Reg = 0x3002b;
    DAT_004f0800.entry(pReg, 2);
    }
}

#endif
