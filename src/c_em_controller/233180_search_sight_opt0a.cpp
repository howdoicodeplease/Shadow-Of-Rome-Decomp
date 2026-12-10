class classCHARACTER {
public:
    char pad0[0x20];
    unsigned long m20;
    unsigned long m28;
    unsigned long m30;
    unsigned long m38;
    char pad1[0x100];
};

extern unsigned long DAT_00458ad0[];

int search_sight_opt0a(classCHARACTER *p, unsigned long mask)
{
    unsigned long flags = p->m30 | p->m38;
    unsigned long *e;
    unsigned long acc;
    acc = 0;
    e = DAT_00458ad0;
    while (*e != 0) {
        if ((flags & e[0]) != 0) {
            acc |= 1UL << e[1];
        }
        e += 2;
    }
    return (acc & mask) != 0;
}
