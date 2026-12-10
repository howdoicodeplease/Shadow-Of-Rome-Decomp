// Recovered from c_system.cpp: draw_to_disp at 0x1e79d0, 812 bytes.
// group3 clean C

#ifndef RECOVERED_DRAW_TO_DISP_CPP
#define RECOVERED_DRAW_TO_DISP_CPP

typedef unsigned long u_long;
typedef unsigned int u_int;

class classSYSTEM {
public:
    char pad0[10];
    unsigned char m0a;
    void draw_to_disp();
};

struct QW {
    u_long data;
    u_long reg;
};

struct DISP_PKT {
    u_long d[80];
};

extern DISP_PKT DAT_004f5c00[];
extern volatile unsigned char DAT_00551402;
extern char *DAT_004ec27c;

extern "C" void FlushCache(int);
extern "C" void FUN_001011c8(int, int);

#define D2_CHCR (*(volatile u_int *)0x1000a000)
#define D2_QWC  (*(volatile u_int *)0x1000a020)
#define D2_TADR (*(volatile u_int *)0x1000a030)

void classSYSTEM::draw_to_disp()
{
    u_long *top = DAT_004f5c00[m0a].d;
    u_long *p;
    QW *q;

    top[0] = 0x10000013;
    ((u_int *)top)[2] = 0x11000000;
    ((u_int *)top)[3] = 0x50000013;
    top[2] = 0x108b400000008012UL;
    top[3] = 0xe;
    q = (QW *)(top + 4);
    if (DAT_00551402 == 2) {
        q->data = 0x100000001ff0000UL;
    } else {
        q->data = 0xe0000001ff0000UL;
    }
    q->reg = 0x40;
    q++;
    q->data = 0x1310000b0UL;
    q->reg = 0x4e;
    q++;
    q->data = 0x790000007000UL;
    q->reg = 0x18;
    q++;
    q->data = 0x30802;
    q->reg = 0x47;
    q++;
    if (DAT_00551402 == 2) {
        q->data = 0x3fc007fc00aUL;
    } else {
        q->data = 0x37c007fc00aUL;
    }
    q->reg = 8;
    q++;
    q->data = 0x624020000UL;
    q->reg = 6;
    q++;
    q->data = 0xff00000000080038UL;
    q->reg = 0x4c;
    q++;
    q->data = 0x3f80000080808080UL;
    q->reg = 1;
    q++;
    q->data = 0x80008;
    q->reg = 3;
    q++;
    q->data = 0x79007000;
    q->reg = 0xd;
    q++;
    q->data = 0xe092009;
    q->reg = 3;
    q++;
    if (DAT_00551402 == 2) {
        q->data = 0x89009000UL;
        q->reg = 5;
    } else {
        q->data = 0x87009000UL;
        q->reg = 5;
    }
    q++;
    q->data = 0x80000;
    q->reg = 0x4c;
    q++;
    q->data = 0xdf000001ff0000UL;
    q->reg = 0x40;
    q++;
    q->data = 0x310000b0;
    q->reg = 0x4e;
    q++;
    q->data = *(u_long *)(DAT_004ec27c + 0x40);
    q->reg = 0x18;
    q++;
    q->data = 0x517fd;
    q->reg = 0x47;
    q++;
    q->data = 0;
    q->reg = 8;
    q++;
    p = (u_long *)q;
    p[0] = 0x70000000;
    ((u_int *)p)[2] = 0;
    ((u_int *)p)[3] = 0;
    FlushCache(0);
    FUN_001011c8(0, 0);
    D2_QWC = 0;
    D2_TADR = (u_int)top;
    D2_CHCR = 5;
    D2_CHCR = 0x105;
}

#endif
