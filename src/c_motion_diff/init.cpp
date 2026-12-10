extern "C" void base_init__16classMOTION_BASEFv(void*);

class classMOTION_DIFF {
public:
    unsigned char pad0[0xc0];
    unsigned int mArray[0x40];
    float m1c0;
    float m1c4;
    unsigned int m1c8;
    unsigned int m1cc;
    unsigned int m1d0;
    unsigned char m1d4;
    void init();
};

void classMOTION_DIFF::init()
{
    base_init__16classMOTION_BASEFv(this);

    for (unsigned int i = 0; i < 0x40; i += 8) {
        mArray[i + 0] = 0;
        mArray[i + 1] = 0;
        mArray[i + 2] = 0;
        mArray[i + 3] = 0;
        mArray[i + 4] = 0;
        mArray[i + 5] = 0;
        mArray[i + 6] = 0;
        mArray[i + 7] = 0;
    }
    m1c0 = 1.0f;
    m1c4 = 1.0f;
    m1c8 = 0;
    m1cc = 0;
    m1d0 = 0;
    m1d4 = 0;
}
