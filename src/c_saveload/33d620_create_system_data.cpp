// Recovered from c_saveload.cpp: create_system_data at 0x33d620, 1308 bytes.
// fable2 clean C

// Recovered from c_saveload.cpp: classSAVELOAD::create_system_data at 0x33d620, 1308 bytes.
// Builds the system save block: copies the config and the system record
// member by member, merges the slot flags, then stores a byte sum and a
// word xor of the block.

#ifndef RECOVERED_CREATE_SYSTEM_DATA_CPP
#define RECOVERED_CREATE_SYSTEM_DATA_CPP

struct CONFIG_PAIR_F {
    float m0;
    float m4;
};

struct CONFIG_PAIR_I {
    int m0;
    int m4;
};

class classCONFIGDATA {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char m3;
    unsigned char m4;
    signed char mScr_x;             // +0x5
    signed char mScr_y;             // +0x6
    unsigned char m7;
    unsigned char m8;
    unsigned char m9;
    unsigned char ma;
    unsigned char mb;
    unsigned char mc;
    unsigned char md;
    unsigned char me;
    unsigned char mf;
    unsigned char m10;
    unsigned char m11;
    unsigned char m12;
    unsigned char m13;
    int m14;                        // +0x14
    CONFIG_PAIR_F m18;              // +0x18
    CONFIG_PAIR_I m20[192];         // +0x20
};

struct SYSTEM_RECORD {
    int m0;                         // +0x00
    CONFIG_PAIR_F m4;               // +0x04
    int mc;                         // +0x0c
    int m10;
    int m14;
    int m18;
    int m1c;
    int m20;
    float m24[3];                   // +0x24
    int m30;                        // +0x30
    float m34[2][4];                // +0x34
    float m54[2][4];                // +0x54
    int m74[91];                    // +0x74
};

struct SYSTEM_DATA {
    classCONFIGDATA mConfig;        // +0x000
    SYSTEM_RECORD mRecord;          // +0x620
    unsigned char m800;             // +0x800
    unsigned char mSlot_flag;       // +0x801
    signed char mSlot_no;           // +0x802
    unsigned char _pad_803[0x81c - 0x803];
    unsigned int mSum;              // +0x81c
    unsigned int mXor;              // +0x820
};

struct SLOT_INFO {
    unsigned char mFlag;
    unsigned char _pad_1[47];
};

class classSAVELOAD {
public:
    unsigned char _pad_0[8];
    signed char mSlot_no;           // +0x8
    unsigned char _pad_9[0x885 - 9];
    unsigned char mSlot_flag;       // +0x885
    void create_system_data(void);
};

extern classCONFIGDATA Configdata;
extern SYSTEM_RECORD DAT_00551a20;
extern SYSTEM_DATA tmpSystem_data;
extern SLOT_INFO DAT_0055c160[10];

static inline unsigned int calc_sum(unsigned char *p, unsigned int size)
{
    unsigned int sum = 0;
    int i;

    for (i = 0; i < size; i++) {
        sum += *p++;
    }
    return sum;
}

static inline unsigned int calc_xor(unsigned int *p, unsigned int size)
{
    unsigned int sum = 0;
    int i;

    for (i = 0; i < size; i++) {
        sum ^= *p++;
    }
    return sum;
}

void classSAVELOAD::create_system_data(void)
{
    int i;

    tmpSystem_data.mConfig = Configdata;
    tmpSystem_data.mRecord = DAT_00551a20;
    tmpSystem_data.mSlot_flag = mSlot_flag;
    for (i = 0; i < 10; i++) {
        tmpSystem_data.mSlot_flag |= DAT_0055c160[i].mFlag;
    }
    tmpSystem_data.mSlot_no = mSlot_no;
    tmpSystem_data.mSum = calc_sum((unsigned char *)&tmpSystem_data, 0x81c);
    tmpSystem_data.mXor = calc_xor((unsigned int *)&tmpSystem_data, 0x81c / 4);
}

#endif
