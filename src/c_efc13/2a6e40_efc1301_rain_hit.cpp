// Recovered from c_efc13.cpp: efc1301_rain_hit at 0x2a6e40, 388 bytes.
// group1 clean C

#ifndef RECOVERED_EFC1301_RAIN_HIT_CPP
#define RECOVERED_EFC1301_RAIN_HIT_CPP

// Recovered from c_efc13.cpp: efc1301_rain_hit at 0x2a6e40, 388 bytes.
// Rain splash effect: allocates 16 packets of kind 4, fills each with a
// grey splash of random size using the model's current frame table, then
// moves them every frame. The effect ends when the packets are done, when
// allocation fails, or when the stop flag (+0x94) is set.

struct EFC_PCKT_HEAD;

struct EFC_PCKT {
    unsigned char _pad_0[7];
    unsigned char m7;                   // +0x07
    unsigned int m8;                    // +0x08
    unsigned char _pad_c[0x11 - 0xc];
    unsigned char m11;                  // +0x11
    unsigned char _pad_12[2];
    unsigned char *mpTbl;               // +0x14
    unsigned int mRgba;                 // +0x18
    unsigned int mSize;                 // +0x1c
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
    unsigned char _pad_3c[0x94 - 0x3c];
    unsigned char mStop;                // +0x94
    unsigned int packet_malloc(unsigned char kind, unsigned short num, unsigned int size);
    void efc1301_rain_hit();
};

extern unsigned int DAT_004ec270;
extern void efc1301_rain_hit_move(EFC_PCKT_HEAD *);

#define RAND_STEP() \
    (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

void classEFC13::efc1301_rain_hit()
{
    classEFC_PCKT_SYS *pSys;
    EFC_PCKT *pPk;

    switch (mRno) {
    case 0:
        if (packet_malloc(4, 16, 0) == 0) {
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
        while ((pPk = pSys->call()) != 0) {
            pPk->m7 = 0;
            pPk->mRgba = 0x7f202020;
            pPk->mSize = (RAND_STEP() & 0xfff000f) + 64;
            pPk->m8 = 2;
            pPk->mpTbl = (unsigned char *)mpData + mpData->mNo * 4;
            pPk->m11 = pPk->mpTbl[2];
        }
        mRno = 2;
    case 2:
    case 3:
        break;
    }
    if (mpPckt->move(efc1301_rain_hit_move) == 0 || mStop) {
        mFlag |= 0x8000;
        return;
    }
}

#endif
