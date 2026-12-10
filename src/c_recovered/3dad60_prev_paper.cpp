struct PAPER {
    char pad0[8];
    unsigned int f8;
    unsigned int fc;
    char pad10[8];
    unsigned int f18;
    unsigned int f1c;
    char pad20[8];
    unsigned short f28;
    unsigned short f2a;
    unsigned char f2c;
    unsigned char f2d;
    unsigned char f2e;
    unsigned char f2f;
    unsigned char f30;
};

class classPAPER {
public:
    void prev_paper(unsigned char page, unsigned char num, unsigned short top);
};

void classPAPER::prev_paper(unsigned char page, unsigned char num, unsigned short top)
{
    PAPER* p = (PAPER*)this;
    p->f2e = p->f2d;
    if (p->f2d == num - 1) {
        p->f2d = 0;
        p->f2f = 1;
    }
    else {
        p->f2d = p->f2d + 1;
        p->f2f = 0;
    }
    if (p->f2d == 0) {
        p->f30 = page;
        p->f2a = top;
    }
    p->f28 = 0x1e;
    p->f8 = (unsigned int)p->f2d * 0x50000 + 0xf50000;
    p->fc = (unsigned int)p->f2d * 0x50000 + 0xfa0000;
    p->f18 = 0;
    p->f1c = 0;
    p->f2c = 0;
}
