#ifndef RECOVERED_C_CINESCO_INIT_CPP
#define RECOVERED_C_CINESCO_INIT_CPP

// Recovered from c_cinesco.cpp: classCINESCO::init at 0x2b2550, 20 bytes.

class classCINESCO {
public:
    unsigned char mFlag0;
    unsigned char mFlag1;
    unsigned int mRange;
    void init();
};

void classCINESCO::init()
{
    mFlag0 = 0;
    mFlag1 = 0;
    mRange = 0x7F000000;
}

#endif
