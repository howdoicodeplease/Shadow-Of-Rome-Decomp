// Recovered from c_saveload.cpp: load_index_file at 0x33e5e0, 848 bytes.
// tooling clean C

#ifndef RECOVERED_LOAD_INDEX_FILE_CPP
#define RECOVERED_LOAD_INDEX_FILE_CPP

// classSAVELOAD::load_index_file at 0x33e5e0 (848 bytes, c_saveload.cpp).
// Reads the index file into the index block, then checks its byte sum and
// word xor; a bad block resets the save/load state to the error screen.

struct MCD_INFO {
    int r_no;                   // +0x0
    int cmd;                    // +0x4
    int type;                   // +0x8
    int free;                   // +0xc
    int result;                 // +0x10
    int format;                 // +0x14
    char path[0x64 - 0x18];     // +0x18
    int fd;                     // +0x64
    char pad2[0x74 - 0x68];
};

class classMEMCARD {
public:
    unsigned char mRetry;       // +0x0
    unsigned char mBusy;        // +0x1
    short mMode;                // +0x2
    int m4;                     // +0x4
    int m8;                     // +0x8
    char pad0[0x18 - 0xc];
    void *mpBuf;                // +0x18
    int mSize;                  // +0x1c
    char mName[0x220 - 0x20];   // +0x20
    MCD_INFO mMc[2];            // +0x220

    int mcd_sys_open(int port, int slot);
    int mcd_sys_read(int port, int slot);
    int mcd_sys_seek(int port, int slot);
    int mcd_sys_close(int port, int slot);
};

struct SVLD_INDEX_DATA {
    unsigned char mIndex[0x1f8];    // +0x000
    unsigned int mSum;              // +0x1f8
    unsigned int mXor;              // +0x1fc
};

class classSAVELOAD {
public:
    unsigned char mRno0;        // +0x0
    unsigned char mRno1;        // +0x1
    unsigned char mRno2;        // +0x2
    unsigned char mRno3;        // +0x3
    unsigned char mRno4;        // +0x4
    unsigned char _pad_5[2];
    signed char mPort;          // +0x7
    unsigned char _pad_8[2];
    unsigned char mA;           // +0xa
    unsigned char _pad_b[0x14 - 0xb];
    short m14;                  // +0x14
    int load_index_file();
    int result_error_check();
};

extern classMEMCARD DAT_004be5b0;
extern char DAT_004a1330[];
extern SVLD_INDEX_DATA DAT_0055c160;
extern "C" char *strcpy(char *, const char *);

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

int classSAVELOAD::load_index_file()
{
    switch (mRno3) {
    case 0:
        mRno3++;
        DAT_004be5b0.mMode = 1;
        strcpy(DAT_004be5b0.mName, DAT_004a1330);
    case 1:
        if (DAT_004be5b0.mcd_sys_open(mPort, 0) == 0 && result_error_check() >= 0) {
            mRno3++;
            DAT_004be5b0.m4 = 0xcb24;
            DAT_004be5b0.m8 = 0;
        }
        break;
    case 2:
        if (DAT_004be5b0.mcd_sys_seek(mPort, 0) == 0 && result_error_check() >= 0) {
            mRno3++;
            DAT_004be5b0.mpBuf = &DAT_0055c160;
            DAT_004be5b0.mSize = 512;
        }
        break;
    case 3:
        if (DAT_004be5b0.mcd_sys_read(mPort, 0) == 0 && result_error_check() >= 0)
            mRno3++;
        break;
    case 4:
        if (DAT_004be5b0.mcd_sys_close(mPort, 0) <= 0 && result_error_check() >= 0) {
            mRno3 = 0;
            if (DAT_0055c160.mSum != calc_sum((unsigned char *)&DAT_0055c160, 0x1f8)) {
                mRno4 = 0;
                mRno3 = 0;
                mRno2 = 0;
                mA = 1;
                m14 = 5;
                return 0;
            }
            if (DAT_0055c160.mXor != calc_xor((unsigned int *)&DAT_0055c160, 0x1f8 / 4)) {
                mRno4 = 0;
                mRno3 = 0;
                mRno2 = 0;
                mA = 1;
                m14 = 5;
                return 0;
            }
            return 1;
        }
        break;
    }
    return 0;
}

#endif
