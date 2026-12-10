// Recovered from c_random.cpp: init at 0x2b0600, 404 bytes.
// big10 clean C

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

// Recovered from c_random.cpp: classRANDOM::init at 0x2b0600. Seeds the
// Mersenne Twister state (the original sgenrand: two 16-bit halves of a
// 69069 linear congruential generator per word).

#ifndef RECOVERED_RANDOM_INIT_CPP
#define RECOVERED_RANDOM_INIT_CPP

#include "include/vu0.h"

class classRANDOM {
public:
    unsigned int mt[624];               // +0x000
    int mti;                            // +0x9c0
    void init(unsigned int seed);
};

void classRANDOM::init(unsigned int seed)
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

#endif

#endif
