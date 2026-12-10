// Recovered from c_particle.cpp: init at 0x3bae00, 1484 bytes.
// classPARTICLE::init: work clear and shared direction table

// init at 0x3bae00, 1484 bytes.
// classPARTICLE::init: clears the particle work and gets its packet buffer.
// The first call also builds the shared 4096-entry direction table (sine
// and cosine as 16-bit fixed point packed in one word, angle offset -512).

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

class classSYSTEM;

class classPARTICLE {
public:
    void *mpPacket;                // +0x0
    int m4;                        // +0x4
    int m8;                        // +0x8
    int mc;                        // +0xc
    void init(void);
};

extern classSYSTEM DAT_004ea140;
extern float DAT_004232f0[4096];
extern unsigned int DAT_00560980[4096];
extern unsigned char DAT_004b1f68 __attribute__((section(".sdata")));

extern "C" void *packet_malloc(classSYSTEM *, unsigned int);

// Table sine and cosine of a 4096-step angle.
inline float tbl_sin_s(short ang)
{
    return DAT_004232f0[ang & 0xfff];
}

inline float tbl_cos_s(short ang)
{
    return DAT_004232f0[(ang + 1024) & 0xfff];
}

void classPARTICLE::init(void)
{
    unsigned int r;

    mc = 0;
    if (!DAT_004b1f68) {
        for (r = 0; r < 4096; r++) {
            DAT_00560980[r] = ((unsigned short)(32767.0f * tbl_sin_s(r - 512)) << 16)
                | (unsigned short)(32767.0f * tbl_cos_s(r - 512));
        }
        DAT_004b1f68 = 1;
    }
    m4 = 0;
    m8 = 0;
    mpPacket = packet_malloc(&DAT_004ea140, 64);
}

#endif
