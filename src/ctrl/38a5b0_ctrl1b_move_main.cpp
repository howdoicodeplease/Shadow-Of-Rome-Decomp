class classEFC_SYS_COMMON {
public:
    void quit(unsigned int, int);
};

class classSOMETHING;

class classTEX_ANM {
public:
    int m0;
    char pad[0x10];
    classSOMETHING *m14;
    void move();
};

class classCTRL {
public:
    char pad0[4];
    unsigned char m4;
    char pad1[0x3b0 - 5];
    classTEX_ANM m3b0;
};

extern unsigned short DAT_0053e326;
extern classEFC_SYS_COMMON DAT_004e7490;

typedef void (*FN)(classCTRL *);

extern FN table[] __attribute__((section(".sdata")));

void ctrl1b_move_main(classCTRL *p)
{
    classTEX_ANM *q = &p->m3b0;
    if (q->m0 > DAT_0053e326) {
        DAT_004e7490.quit(0x01000000, -1);
        classSOMETHING *x = q->m14;
        if (x != 0) {
            *(unsigned char *)((char *)x + 0x1b) = 1;
            q->m14 = 0;
        }
    }
    if (p->m3b0.m0 != DAT_0053e326) {
        table[p->m4](p);
    }
    p->m3b0.m0 = DAT_0053e326;
    q->move();
}
