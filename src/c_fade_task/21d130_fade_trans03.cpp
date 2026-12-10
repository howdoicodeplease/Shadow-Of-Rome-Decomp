// Recovered from c_fade_task.cpp: fade_trans03 at 0x21d130, 1000 bytes.
// group3 clean C

#ifndef RECOVERED_FADE_TRANS03_CPP
#define RECOVERED_FADE_TRANS03_CPP

struct PRIM_G4 {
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

class classSYSTEM {
public:
    void *packet_malloc(unsigned int size);
};

class classPRIM_OT {
public:
    void entry(void *p, unsigned int pri);
};

extern classSYSTEM DAT_004ea140;
extern classPRIM_OT DAT_004f0800;

class classFADE_TASK {
public:
    void fade_trans03(unsigned int rgb, unsigned char alpha, unsigned int z_prio, unsigned int ot_prio);
};

void classFADE_TASK::fade_trans03(unsigned int rgb, unsigned char alpha, unsigned int z_prio, unsigned int ot_prio)
{
    unsigned int col1; unsigned int col0; PRIM_G4 *p;
    if ((p = (PRIM_G4 *)DAT_004ea140.packet_malloc(0x200)) != 0) {
        col1 = (col0 = rgb & 0xffffff, alpha << 24 | col0);
        for (int i = 0; i < 2; i++) {
            unsigned short h = alpha * 448 / 2 / 128;
            unsigned short w = alpha * 512 / 2 / 128;
            int x = i * 0x200;
            int y = i * 0x1c0;
            unsigned short yy;
            unsigned short xx;
            unsigned int a, b;

            p[0].mTag = 0x80000000;
            p[0].mMode = 0x5030024c;
            p[0].mMode |= 0x22000;
            p[0].mf = 0;
            p[0].mCol0 = col1;
            p[0].mCol1 = col1;
            p[0].mCol2 = col0;
            p[0].mCol3 = col0;
            yy = y / 2 + 0x70;
            a = (yy + 0xf20) << 19;
            b = (h + yy + 0xf20) << 19;
            p[0].mXy0 = a | 0x7000;
            p[0].mZ0 = z_prio;
            p[0].mXy1 = a | 0x9000;
            p[0].mZ1 = z_prio;
            p[0].mXy2 = b | 0x7000;
            p[0].mZ2 = z_prio;
            p[0].mXy3 = b | 0x9000;
            p[0].mZ3 = z_prio;
            DAT_004f0800.entry(&p[0], ot_prio);
            p[1].mTag = 0x80000000;
            b = (yy - h + 0xf20) << 19;
            p[1].mMode = 0x5030024c;
            p[1].mMode |= 0x22000;
            p[1].mf = 0;
            p[1].mCol0 = col0;
            p[1].mCol1 = col0;
            p[1].mCol2 = col1;
            p[1].mCol3 = col1;
            p[1].mXy0 = b | 0x7000;
            p[1].mZ0 = z_prio;
            p[1].mXy1 = b | 0x9000;
            p[1].mZ1 = z_prio;
            p[1].mXy2 = a | 0x7000;
            p[1].mZ2 = z_prio;
            p[1].mXy3 = a | 0x9000;
            p[1].mZ3 = z_prio;
            DAT_004f0800.entry(&p[1], ot_prio);
            p++;
            p++;

            p[0].mTag = 0x80000000;
            p[0].mMode = 0x5030024c;
            p[0].mMode |= 0x22000;
            p[0].mf = 0;
            p[0].mCol0 = col1;
            p[0].mCol1 = col0;
            p[0].mCol2 = col1;
            p[0].mCol3 = col0;
            xx = x / 2 + 0x80;
            a = ((xx + 0x700) << 4) & 0xffff;
            b = ((w + (unsigned short)(x / 2 + 0x80) + 0x700) << 4) & 0xffff;
            p[0].mXy0 = a | 0x79000000;
            p[0].mZ0 = z_prio;
            p[0].mXy1 = b | 0x79000000;
            p[0].mZ1 = z_prio;
            p[0].mXy2 = a | 0x87000000;
            p[0].mZ2 = z_prio;
            p[0].mXy3 = b | 0x87000000;
            p[0].mZ3 = z_prio;
            DAT_004f0800.entry(&p[0], ot_prio);
            p[1].mTag = 0x80000000;
            p[1].mMode = 0x5030024c;
            b = ((xx - w + 0x700) << 4) & 0xffff;
            p[1].mMode |= 0x22000;
            p[1].mf = 0;
            p[1].mCol0 = col0;
            p[1].mCol1 = col1;
            p[1].mCol2 = col0;
            p[1].mCol3 = col1;
            p[1].mXy0 = b | 0x79000000;
            p[1].mZ0 = z_prio;
            p[1].mXy1 = a | 0x79000000;
            p[1].mZ1 = z_prio;
            p[1].mXy2 = b | 0x87000000;
            p[1].mZ2 = z_prio;
            p[1].mXy3 = a | 0x87000000;
            p[1].mZ3 = z_prio;
            DAT_004f0800.entry(&p[1], ot_prio);
            p += 2;
        }
    }
}

#endif
