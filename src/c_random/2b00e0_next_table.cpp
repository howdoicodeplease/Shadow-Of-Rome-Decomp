// Recovered from c_random.cpp: next_table at 0x2b00e0, 1300 bytes.
// fable2 clean C

// Recovered from c_random.cpp: classRANDOM::next_table at 0x2b00e0, 1300 bytes.
// Mersenne Twister (MT19937, 1998 version): regenerate the 624-word table,
// seeding it with 4357 first when it was never seeded.

#ifndef RECOVERED_NEXT_TABLE_CPP
#define RECOVERED_NEXT_TABLE_CPP

class classRANDOM {
public:
    unsigned int mt[624];          // +0x000
    int mti;                       // +0x9c0

    void init(unsigned int seed)
    {
        int i;

        for (i = 0; i < 624; i++) {
            mt[i] = seed & 0xffff0000;
            seed = 69069 * seed + 1;
            mt[i] |= (seed & 0xffff0000) >> 16;
            seed = 69069 * seed + 1;
        }
        mti = 624;
    }
    void next_table(void);
};

// Function-local static `mag01` in the original: { 0, 0x9908b0df }.
extern unsigned int DAT_004b1418[2] __attribute__((section(".sdata")));

void classRANDOM::next_table(void)
{
    int kk;
    unsigned int y;

    if (mti == 625) {
        init(4357);
    }
    for (kk = 0; kk < 624 - 397; kk++) {
        y = (mt[kk] & 0x80000000) | (mt[kk + 1] & 0x7fffffff);
        mt[kk] = mt[kk + 397] ^ (y >> 1) ^ DAT_004b1418[y & 1];
    }
    for (; kk < 623; kk++) {
        y = (mt[kk] & 0x80000000) | (mt[kk + 1] & 0x7fffffff);
        mt[kk] = mt[kk + (397 - 624)] ^ (y >> 1) ^ DAT_004b1418[y & 1];
    }
    y = (mt[623] & 0x80000000) | (mt[0] & 0x7fffffff);
    mt[623] = mt[396] ^ (y >> 1) ^ DAT_004b1418[y & 1];
    mti = 0;
}

#endif
