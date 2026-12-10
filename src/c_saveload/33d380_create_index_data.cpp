// Recovered from c_saveload.cpp: create_index_data at 0x33d380, 668 bytes.
// tooling clean C

#ifndef RECOVERED_CREATE_INDEX_DATA_CPP
#define RECOVERED_CREATE_INDEX_DATA_CPP

// classSAVELOAD::create_index_data at 0x33d380 (668 bytes, c_saveload.cpp).
// Fills save slot idx_no of the index block from the current game state,
// then stores a byte sum and a word xor of the block.

struct SVLD_INDEX {
    unsigned char m0;               // +0x00
    unsigned char m1;               // +0x01
    unsigned short m2;              // +0x02
    short m4;                       // +0x04
    unsigned short m6;              // +0x06
    unsigned int m8;                // +0x08
    unsigned char padc[4];
    signed char m10;                // +0x10
    unsigned char pad11;
    signed char m12;                // +0x12
    unsigned char m13;              // +0x13
    unsigned char pad14[0x20 - 0x14];
    unsigned short m20;             // +0x20
    unsigned char m22;              // +0x22
    unsigned char pad23[0x30 - 0x23];
};

struct SVLD_INDEX_DATA {
    SVLD_INDEX mIndex[10];          // +0x000
    unsigned char pad1e0[0x1f8 - 0x1e0];
    unsigned int mSum;              // +0x1f8
    unsigned int mXor;              // +0x1fc
};

class classPLAYER {
public:
    unsigned char _pad_0[2];
    unsigned char m2;               // +0x2
};

class classWORK_MAN {
public:
    classPLAYER *get_pl_work_adr(int mode, float (*pPos)[4]);
};

class classSAVELOAD {
public:
    unsigned char _pad_0[0x48];
    unsigned short m48;             // +0x48
    unsigned char _pad_4a[0x53 - 0x4a];
    unsigned char m53;              // +0x53
    void create_index_data(signed char idx_no);
};

extern classWORK_MAN DAT_004e69e0;
extern SVLD_INDEX_DATA DAT_0055c160;
extern short DAT_004be2e0;
extern unsigned short DAT_004be2e8;
extern unsigned char DAT_004be304;
extern unsigned short DAT_004be308;
extern unsigned char DAT_004be30a;
extern unsigned char DAT_004be30b;
extern unsigned int DAT_004be314;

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

void classSAVELOAD::create_index_data(signed char idx_no)
{
    classPLAYER *pPl;

    pPl = DAT_004e69e0.get_pl_work_adr(0, 0);
    if (DAT_0055c160.mIndex[idx_no].m0) {
        DAT_0055c160.mIndex[idx_no].m1 = DAT_004be304;
        DAT_0055c160.mIndex[idx_no].m2 = DAT_004be2e8;
        DAT_0055c160.mIndex[idx_no].m4 = DAT_004be2e0;
        DAT_0055c160.mIndex[idx_no].m12 = DAT_004be30b;
        DAT_0055c160.mIndex[idx_no].m6 = m48;
        DAT_0055c160.mIndex[idx_no].m10 = m53 == 0 ? pPl->m2 : -1;
        DAT_0055c160.mIndex[idx_no].m8 = DAT_004be314;
        DAT_0055c160.mIndex[idx_no].m20 = DAT_004be308;
        DAT_0055c160.mIndex[idx_no].m22 = DAT_004be30a;
        DAT_0055c160.mIndex[idx_no].m13 = m53;
        DAT_0055c160.mSum = calc_sum((unsigned char *)&DAT_0055c160, 0x1f8);
        DAT_0055c160.mXor = calc_xor((unsigned int *)&DAT_0055c160, 0x1f8 / 4);
    }
}

#endif
