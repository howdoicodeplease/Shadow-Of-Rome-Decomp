struct QWORD {
    unsigned long a;
    unsigned long b;
};

void Dma_ot_init(QWORD* p, unsigned int count)
{
    int i = count - 1;
    QWORD* q;
    do {
        q = p;
        i = i - 1;
        unsigned long addr = (unsigned long)(q + 1);
        q->a = (addr << 0x20) | 0x20000000;
        q->b = 0;
        p = q + 1;
    } while (i != 0);
    p->a = 0x70000000;
    p->b = 0;
    return;
}
