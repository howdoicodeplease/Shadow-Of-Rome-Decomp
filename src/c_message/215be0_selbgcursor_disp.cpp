// Recovered from c_message.cpp: selbgcursor_disp at 0x215be0, 976 bytes.
// DeepSeek rewrite: comma expression (y, ...) on the Y operand flips the commutative or to retail order

#ifndef RECOVERED_SELBGCURSOR_DISP_CPP
#define RECOVERED_SELBGCURSOR_DISP_CPP

// classMESSAGE::selbgcursor_disp 0x215be0 (c_message.cpp), written clean from retail.

struct POLY_G4 {
    unsigned int mTag;
    unsigned int mMode;
    unsigned char m8[7];
    unsigned char mf;
    unsigned int mCol0;
    unsigned int mCol1;
    unsigned int mXy0;
    unsigned int mZ0;
    unsigned int mXy1;
    unsigned int mZ1;
    unsigned int mCol2;
    unsigned int mCol3;
    unsigned int mXy2;
    unsigned int mZ2;
    unsigned int mXy3;
    unsigned int mZ3;
};

class classSYSTEM { public: void *packet_malloc(unsigned int size); };
class classPRIM_OT { public: void entry(void *p, unsigned int pri); };

extern classSYSTEM DAT_004ea140;
extern classPRIM_OT DAT_004f0800;

class classMESSAGE {
public:
    void selbgcursor_disp(short x, short y, unsigned short w, unsigned short h, unsigned int rgba);
};

void classMESSAGE::selbgcursor_disp(short x, short y, unsigned short w, unsigned short h, unsigned int rgba)
{
    POLY_G4 *pPrim;
    unsigned int rgba0;

    rgba0 = rgba & 0xff000000;
    if ((pPrim = (POLY_G4 *)DAT_004ea140.packet_malloc(320)) == 0) {
        return;
    }
    pPrim[0].mTag = 0x80000000;
    pPrim[0].mMode = 0x5030024c;
    pPrim[0].mMode |= 0x34000;
    pPrim[0].mf = 56;
    pPrim[0].mCol0 = rgba;
    pPrim[0].mCol1 = rgba;
    pPrim[0].mCol2 = rgba;
    pPrim[0].mCol3 = rgba;
    pPrim[0].mXy0 = ((((x) + 0x700) << 4) & 0xffff) | (((y) + 0xf20) << 19);
    pPrim[0].mZ0 = 0xfffffb;
    pPrim[0].mXy1 = (((y) + 0xf20) << 19) | ((((x + w) + 0x700) << 4) & 0xffff);
    pPrim[0].mZ1 = 0xfffffb;
    pPrim[0].mXy2 = ((((x) + 0x700) << 4) & 0xffff) | (((y + h) + 0xf20) << 19);
    pPrim[0].mZ2 = 0xfffffb;
    pPrim[0].mXy3 = ((((x + w) + 0x700) << 4) & 0xffff) | (((y + h) + 0xf20) << 19);
    pPrim[0].mZ3 = 0xfffffb;
    DAT_004f0800.entry(&pPrim[0], 4);
    pPrim[1].mTag = 0x80000000;
    pPrim[1].mMode = 0x5030024c;
    pPrim[1].mMode |= 0x34000;
    pPrim[1].mf = 56;
    pPrim[1].mCol0 = rgba0;
    pPrim[1].mCol1 = rgba0;
    pPrim[1].mCol2 = rgba;
    pPrim[1].mCol3 = rgba;
    pPrim[1].mXy0 = ((((x - 8) + 0x700) << 4) & 0xffff) | (((y - 8) + 0xf20) << 19);
    pPrim[1].mZ0 = 0xfffffb;
    pPrim[1].mXy1 = ((((x + w + 8) + 0x700) << 4) & 0xffff) | (y, (((y - 8) + 0xf20) << 19));
    pPrim[1].mZ1 = 0xfffffb;
    pPrim[1].mXy2 = ((((x) + 0x700) << 4) & 0xffff) | (((y) + 0xf20) << 19);
    pPrim[1].mZ2 = 0xfffffb;
    pPrim[1].mXy3 = (((y) + 0xf20) << 19) | ((((x + w) + 0x700) << 4) & 0xffff);
    pPrim[1].mZ3 = 0xfffffb;
    DAT_004f0800.entry(&pPrim[1], 4);
    pPrim++;
    pPrim++;
    pPrim[0].mTag = 0x80000000;
    pPrim[0].mMode = 0x5030024c;
    pPrim[0].mMode |= 0x34000;
    pPrim[0].mf = 56;
    pPrim[0].mCol0 = rgba;
    pPrim[0].mCol1 = rgba;
    pPrim[0].mCol2 = rgba0;
    pPrim[0].mCol3 = rgba0;
    pPrim[0].mXy0 = ((((x) + 0x700) << 4) & 0xffff) | (((y + h) + 0xf20) << 19);
    pPrim[0].mZ0 = 0xfffffb;
    pPrim[0].mXy1 = ((((x + w) + 0x700) << 4) & 0xffff) | (((y + h) + 0xf20) << 19);
    pPrim[0].mZ1 = 0xfffffb;
    pPrim[0].mXy2 = ((((x - 8) + 0x700) << 4) & 0xffff) | (((y + h + 8) + 0xf20) << 19);
    pPrim[0].mZ2 = 0xfffffb;
    pPrim[0].mXy3 = ((((x + w + 8) + 0x700) << 4) & 0xffff) | (((y + h + 8) + 0xf20) << 19);
    pPrim[0].mZ3 = 0xfffffb;
    DAT_004f0800.entry(&pPrim[0], 4);
    pPrim[1].mTag = 0x80000000;
    pPrim[1].mMode = 0x5030024c;
    pPrim[1].mMode |= 0x34000;
    pPrim[1].mf = 56;
    pPrim[1].mCol0 = rgba0;
    pPrim[1].mCol1 = rgba;
    pPrim[1].mCol2 = rgba0;
    pPrim[1].mCol3 = rgba;
    pPrim[1].mXy0 = ((((x - 8) + 0x700) << 4) & 0xffff) | (((y - 8) + 0xf20) << 19);
    pPrim[1].mZ0 = 0xfffffb;
    pPrim[1].mXy1 = ((((x) + 0x700) << 4) & 0xffff) | (((y) + 0xf20) << 19);
    pPrim[1].mZ1 = 0xfffffb;
    pPrim[1].mXy2 = ((((x - 8) + 0x700) << 4) & 0xffff) | (((y + h + 8) + 0xf20) << 19);
    pPrim[1].mZ2 = 0xfffffb;
    pPrim[1].mXy3 = ((((x) + 0x700) << 4) & 0xffff) | (((y + h) + 0xf20) << 19);
    pPrim[1].mZ3 = 0xfffffb;
    DAT_004f0800.entry(&pPrim[1], 4);
    pPrim++;
    pPrim++;
    pPrim[0].mTag = 0x80000000;
    pPrim[0].mMode = 0x5030024c;
    pPrim[0].mMode |= 0x34000;
    pPrim[0].mf = 56;
    pPrim[0].mCol0 = rgba;
    pPrim[0].mCol1 = rgba0;
    pPrim[0].mCol2 = rgba;
    pPrim[0].mCol3 = rgba0;
    pPrim[0].mXy0 = (((y) + 0xf20) << 19) | ((((x + w) + 0x700) << 4) & 0xffff);
    pPrim[0].mZ0 = 0xfffffb;
    pPrim[0].mXy1 = ((((x + w + 8) + 0x700) << 4) & 0xffff) | (((y - 8) + 0xf20) << 19);
    pPrim[0].mZ1 = 0xfffffb;
    pPrim[0].mXy2 = ((((x + w) + 0x700) << 4) & 0xffff) | (((y + h) + 0xf20) << 19);
    pPrim[0].mZ2 = 0xfffffb;
    pPrim[0].mXy3 = ((((x + w + 8) + 0x700) << 4) & 0xffff) | (((y + h + 8) + 0xf20) << 19);
    pPrim[0].mZ3 = 0xfffffb;
    DAT_004f0800.entry(&pPrim[0], 4);
}

#endif
