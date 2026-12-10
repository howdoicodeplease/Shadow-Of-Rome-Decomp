// Recovered from c_efc13.cpp: efc1300_rain at 0x2a7320, 556 bytes.
// big10 clean C

// classEFC13::efc1300_rain at 0x2a7320, 556 bytes (after efc1301_rain_hit).

#ifndef RECOVERED_EFC1300_RAIN_CPP
#define RECOVERED_EFC1300_RAIN_CPP

// Rain effect: allocates 64 packets, gives each drop a random size from the
// shared random table, then moves them until the effect is stopped.

struct EFC_PCKT_HEAD;

struct EFC_PCKT {
    unsigned char _pad_0[6];
    unsigned char m6;                   // +0x06
    unsigned char m7;                   // +0x07
    unsigned char _pad_8[8];
    float m10;                          // +0x10
    float m14;                          // +0x14
    float m18;                          // +0x18
    int m1c;                            // +0x1c
};

class classEFC_PCKT_SYS {
public:
    EFC_PCKT *call();
    int move(void (*func)(EFC_PCKT_HEAD *));
};

struct EFC13_DATA {
    unsigned char _pad_0[0x2c];
    int mNo;                            // +0x2c
};

class classEFC13 {
public:
    unsigned char _pad_0[0x10];
    unsigned short mFlag;               // +0x10
    unsigned char _pad_12[0x18 - 0x12];
    EFC13_DATA *mpData;                 // +0x18
    unsigned char _pad_1c[0x2c - 0x1c];
    unsigned char mRno;                 // +0x2c
    unsigned char _pad_2d[0x38 - 0x2d];
    classEFC_PCKT_SYS *mpPckt;          // +0x38
    unsigned char _pad_3c[0x90 - 0x3c];
    int m90;                            // +0x90
    unsigned char mStop;                // +0x94
    unsigned int packet_malloc(unsigned char kind, unsigned short num, unsigned int size);
    void efc1300_rain();
};

extern unsigned int DAT_004ec270;
extern void efc1300_rain_move(EFC_PCKT_HEAD *);
extern float DAT_004272f0[64];

#define RAND_STEP() \
    (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

void classEFC13::efc1300_rain()
{
    classEFC_PCKT_SYS *pSys;
    EFC_PCKT *pPckt;

    switch (mRno) {
    case 0:
        if (packet_malloc(0, 64, 0) == 0) {
            mFlag |= 0x8000;
            return;
        }
        mRno = 1;
    case 1:
        if (mStop) {
            mRno = 3;
            break;
        }
        pSys = mpPckt;
        while ((pPckt = pSys->call()) != 0) {
            pPckt->m7 = 0;
            pPckt->m6 = 127;
            pPckt->m10 = 50.0f * (0.5f + 0.5f * DAT_004272f0[RAND_STEP() & 0x3f]);
            pPckt->m14 = 120.0f * (0.5f + 0.5f * DAT_004272f0[RAND_STEP() >> 6 & 0x3f]);
            pPckt->m18 = 10.0f * (0.5f + 0.5f * DAT_004272f0[RAND_STEP() >> 12 & 0x3f]);
            pPckt->m1c = 0;
        }
        mRno = 2;
    case 2:
    case 3:
        break;
    }
    pSys = mpPckt;
    *(int *)0x700002e0 = m90;
    if (pSys->move(efc1300_rain_move) == 0 || mStop) {
        mFlag |= 0x8000;
        return;
    }
}

#endif
