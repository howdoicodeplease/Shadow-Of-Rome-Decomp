class classCHARACTER {
public:
    char pad0[2];
    unsigned char mType;
    char pad1[0x100];
};

int search_sight_opt03(classCHARACTER *p, unsigned long id)
{
    for (int i = 0; i < 8; i++) {
        long c = (long)(id & 0xff);
        if (c != 0xff && c == p->mType) return 1;
        id >>= 8;
    }
    return 0;
}
