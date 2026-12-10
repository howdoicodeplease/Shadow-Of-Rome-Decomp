class classCHARACTER {
public:
    char pad0[0x20];
    unsigned long m20;
    unsigned long m28;
    char pad1[0x620 - 0x30];
    signed char mKind;
    char pad2[0x100];
};

int search_sight_opt09(classCHARACTER *p, unsigned long id)
{
    signed char kind = p->mKind;
    switch (kind) {
    case 45:
    case 46:
        break;
    default:
        goto R0;
    }
    if (p->m20 & 0x20000000000000UL) goto R1;
    if (!(p->m28 & 0x20000000000000UL)) goto R0;
R1:
    return 1;
R0:
    return 0;
}
