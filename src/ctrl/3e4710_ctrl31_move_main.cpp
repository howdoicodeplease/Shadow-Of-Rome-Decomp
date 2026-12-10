class classEFC_SYS_COMMON {
public:
    void quit(unsigned int, int);
};

class classCTRL {
public:
    char pad0[4];
    unsigned char m4;
    char pad1[0x3b0 - 5];
    int m3b0;
};

extern unsigned short DAT_0053e326;
extern classEFC_SYS_COMMON DAT_004e7490;

typedef void (*FN)(classCTRL *);

extern FN table[] __attribute__((section(".sdata")));

void ctrl31_move_main(classCTRL *p)
{
    if (p->m3b0 > DAT_0053e326) {
        DAT_004e7490.quit(0x01000000, -1);
    }
    if (p->m3b0 != DAT_0053e326) {
        table[p->m4](p);
    }
    p->m3b0 = DAT_0053e326;
}
