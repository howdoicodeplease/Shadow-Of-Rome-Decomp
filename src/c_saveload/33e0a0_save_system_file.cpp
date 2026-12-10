// Recovered from c_saveload.cpp: save_system_file at 0x33e0a0, 440 bytes.
// group2: classSAVELOAD::save_system_file (case 0 falls into case 1)

// classSAVELOAD::save_system_file at 0x33e0a0, 440 bytes.

#ifndef RECOVERED_SAVE_SYSTEM_FILE_CPP
#define RECOVERED_SAVE_SYSTEM_FILE_CPP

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
    int mcd_sys_write(int port, int slot);
    int mcd_sys_seek(int port, int slot);
    int mcd_sys_close(int port, int slot);
};

class classSAVELOAD {
public:
    unsigned char mRno0;        // +0x0
    unsigned char mRno1;        // +0x1
    unsigned char mRno2;        // +0x2
    unsigned char mRno3;        // +0x3
    unsigned char _pad_4[3];
    signed char mPort;          // +0x7
    signed char m8;             // +0x8
    unsigned char _pad_9[0x886 - 9];
    signed char m886;           // +0x886
    void create_system_data();
    int save_system_file();
    int result_error_check();
    int create_icon_file(char *name, void *mem, int size);
};

extern classMEMCARD DAT_004be5b0;
extern char DAT_004a1330[];
extern unsigned char DAT_0055b930[];
extern "C" char *strcpy(char *, const char *);

int classSAVELOAD::save_system_file()
{
    switch (mRno3) {
    case 0:
        mRno3++;
        DAT_004be5b0.mMode = 2;
        strcpy(DAT_004be5b0.mName, DAT_004a1330);
    case 1:
        if (DAT_004be5b0.mcd_sys_open(mPort, 0) == 0 && result_error_check() >= 0) {
            mRno3++;
            DAT_004be5b0.m4 = 0;
            DAT_004be5b0.m8 = 0;
        }
        break;
    case 2:
        if (DAT_004be5b0.mcd_sys_seek(mPort, 0) == 0 && result_error_check() >= 0) {
            mRno3++;
            m8 = m886;
            create_system_data();
            DAT_004be5b0.mpBuf = DAT_0055b930;
            DAT_004be5b0.mSize = 2084;
        }
        break;
    case 3:
        if (DAT_004be5b0.mcd_sys_write(mPort, 0) == 0 && result_error_check() >= 0)
            mRno3++;
        break;
    case 4:
        if (DAT_004be5b0.mcd_sys_close(mPort, 0) <= 0 && result_error_check() >= 0) {
            mRno3 = 0;
            return 1;
        }
        break;
    }
    return 0;
}

#endif
