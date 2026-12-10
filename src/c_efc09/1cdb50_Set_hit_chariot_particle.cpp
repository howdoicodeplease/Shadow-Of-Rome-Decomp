// Recovered from c_efc09.cpp: Set_hit_chariot_particle at 0x1cdb50, 792 bytes.
// small clean C

// Set_hit_chariot_particle  0x1cdb50  (792 bytes)
// Chariot hit sparks: jitters Pos by up to +-5 on each axis from the
// random float table, then emits a particle burst facing dir_y (the
// 0x40000000 mode flag picks the second random seed and particle type 2).

#ifndef RECOVERED_SET_HIT_CHARIOT_PARTICLE_CPP
#define RECOVERED_SET_HIT_CHARIOT_PARTICLE_CPP

union DWORD {
    unsigned long d;
    unsigned int w[2];
    unsigned char b[8];
};

extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004ec270;
extern unsigned int DAT_004ec274;
// 64 random floats in [0, 1).
extern float DAT_004272f0[64];

#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)
#define RAND_STEP2() (DAT_004ec274 = ((DAT_004ec274 << 1) + (DAT_004ec274 >> 31) + 1) ^ 0x873ca9e5u)

void Set_particle(unsigned long Data0, unsigned long Data1, unsigned long Data2, float Speed, float Range, float * Pos, float * Add);

void Set_hit_chariot_particle(float *Pos, short dir_y)
{
    DWORD data0;
    DWORD data1;
    DWORD data2;
    float add[4] __attribute__((aligned(16)));

    if (DAT_004ea16c & 0x40000000) {
        data0.w[0] = 2;
        data1.b[0] = (RAND_STEP2() & 3) + 2;
        Pos[0] += 10.0f * DAT_004272f0[RAND_STEP2() & 0x3f] - 5.0f;
        Pos[1] += 10.0f * DAT_004272f0[RAND_STEP2() & 0x3f] - 5.0f;
        Pos[2] += 10.0f * DAT_004272f0[RAND_STEP2() & 0x3f] - 5.0f;
    } else {
        data0.w[0] = 3072;
        data1.b[0] = (RAND_STEP() & 3) + 2;
        Pos[0] += 10.0f * DAT_004272f0[RAND_STEP() & 0x3f] - 5.0f;
        Pos[1] += 10.0f * DAT_004272f0[RAND_STEP() & 0x3f] - 5.0f;
        Pos[2] += 10.0f * DAT_004272f0[RAND_STEP() & 0x3f] - 5.0f;
    }
    data0.w[1] = 0x7f3080ff;
    data1.b[1] = 2;
    data1.b[2] = 1;
    data1.b[3] = 4;
    data1.w[1] = 0x03ff01ff;
    data2.w[0] = (dir_y << 16) | 0xf00;
    data2.w[1] = 0;
    add[3] = 0.0f;
    add[2] = 0.0f;
    add[1] = -1.6f;
    add[0] = 0.0f;
    Set_particle(data0.d, data1.d, data2.d, 15.0f, 20.0f, Pos, add);
}

#endif
