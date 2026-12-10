class classCHARACTER {
public:
    char pad0[0x20];
    unsigned long m20;
    unsigned long m28;
    char pad1[0x100];
};

extern unsigned long DAT_004587f0[];

int search_sight_opt01(classCHARACTER *p, unsigned long mask)
{
    unsigned long flags = p->m20 | p->m28;
    unsigned long *e;
    unsigned long acc;
    acc = 0;
    e = DAT_004587f0;
    while (*e != 0) {
        if ((flags & e[0]) != 0) {
            acc |= 1UL << e[1];
        }
        e += 2;
    }
    return (acc & mask) != 0;
}
