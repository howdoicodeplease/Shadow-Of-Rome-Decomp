class classCHARACTER {
public:
    unsigned char guard_flag_get();
};

unsigned char classCHARACTER::guard_flag_get()
{
    int p1;
    int p2;
    p2 = *(int *)(((char*)this + 0x51c));
    p1 = *(int *)(((char*)this + 0x520));

    if (p1 != 0 && (*(unsigned long *)(((char*)p1 + 0x4e8)) & 0x20000000) != 0) {
        return 2;
    }
    if (p2 != 0) {
        return (unsigned char)(((*(unsigned long *)(((char*)p2 + 0x4e8)) & 0x40000000) != 0) ^ 1);
    }
    return 1;
}
