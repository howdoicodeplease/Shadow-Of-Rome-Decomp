// Recovered from c_efc00.cpp: Set_hit_particle at 0x18fff0, 288 bytes.
// Set_hit_particle

#ifndef RECOVERED_SET_HIT_PARTICLE_CPP
#define RECOVERED_SET_HIT_PARTICLE_CPP

// Set_hit_particle at 0x18fff0 (288 bytes, c_efc00.cpp).

union DWORD {
    unsigned long d;
    unsigned int w[2];
    unsigned char b[8];
};

extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004ec270;
extern unsigned int DAT_004ec274;

#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)
#define RAND_STEP2() (DAT_004ec274 = ((DAT_004ec274 << 1) + (DAT_004ec274 >> 31) + 1) ^ 0x873ca9e5u)

void Set_particle(unsigned long Data0, unsigned long Data1, unsigned long Data2, float Speed, float Range, float * Pos, float * Add);

void Set_hit_particle(float * Pos)
{
    DWORD data0;
    DWORD data1;
    float add[4] __attribute__((aligned(16)));

    if (DAT_004ea16c & 0x40000000) {
        data0.w[0] = 2;
        data1.b[0] = (RAND_STEP2() & 7) + 20;
    } else {
        data0.w[0] = 3072;
        data1.b[0] = (RAND_STEP() & 7) + 20;
    }
    data0.w[1] = 0x7f3080ff;
    data1.b[1] = 1;
    data1.b[2] = 1;
    data1.b[3] = 4;
    data1.w[1] = 0x0fff07ff;
    add[3] = 0.0f;
    add[2] = 0.0f;
    add[1] = -0.4f;
    add[0] = 0.0f;
    Set_particle(data0.d, data1.d, 0x100000000000000UL, 7.2f, 0.0f, Pos, add);
}

#endif
