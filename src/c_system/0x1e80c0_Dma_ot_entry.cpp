struct QWORD {
    unsigned long a;
    unsigned long b;
};

void Dma_ot_entry(void* pp, void* paddr, void* pnext)
{
    QWORD* p = (QWORD *)pp;
    unsigned int addr = (unsigned int)paddr;
    QWORD* next = (QWORD *)pnext;
    next->a = (p->a & 0xFFFFFFFF0000FFFF) | 0x20000000;
    p->a = ((unsigned long)addr << 0x20) | 0x20000000 | (p->a & 0x8fffffff);
}
