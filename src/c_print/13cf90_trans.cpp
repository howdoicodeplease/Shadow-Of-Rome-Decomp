class PRINT_WK;
class classPRINT;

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
    void trans();
    void trans_main(PRINT_WK* wk);
};

void classPRINT::trans()
{
    trans_main((PRINT_WK*)this);
    int n;
    char* p = (char*)this;
    n = 0x100;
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
