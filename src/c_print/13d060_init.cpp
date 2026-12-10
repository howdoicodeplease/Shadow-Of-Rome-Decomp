class classPRINT {
public:
    char pad0[0x1000];
    classPRINT* m1000;
    char pad1[0x1020 - 0x1004];
    short m1020;
    short m1022;
    short m1024;
    short m1026;
    char pad2[0x1029 - 0x1028];
    unsigned char m1029;
    unsigned char m102a;
    char pad3[0x1040 - 0x102b];
    unsigned char m1040;
    void init();
};

void classPRINT::init()
{
    m102a = 1;
    int n = 0x100;
    char* p = (char*)this;
    do {
        *(__int128 *)p = 0;
        p += 16;
        n--;
    } while (n > 0);
    m1000 = this;
    m1020 = 0;
    m1022 = 0;
    m1024 = m1020;
    m1026 = m1022;
    m1029 = 0;
    m1040 = 0;
}
