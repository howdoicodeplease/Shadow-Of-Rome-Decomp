// Recovered from c_saveload.cpp: create_icon_file at 0x33f1a0, 400 bytes.
// memcard state machine

// classSAVELOAD::create_icon_file at 0x33f1a0, 400 bytes.

#ifndef RECOVERED_CREATE_ICON_FILE_CPP
#define RECOVERED_CREATE_ICON_FILE_CPP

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
    char pad0[0x18 - 4];
    void *mpBuf;                // +0x18
    int mSize;                  // +0x1c
    char mName[0x220 - 0x20];   // +0x20
    MCD_INFO mMc[2];            // +0x220

    int mcd_sys_open(int port, int slot);
    int mcd_sys_write(int port, int slot);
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
    int result_error_check();
    int create_icon_file(char *name, void *mem, int size);
};

extern classMEMCARD DAT_004be5b0;
extern "C" char *strcpy(char *, const char *);

int classSAVELOAD::create_icon_file(char *name, void *mem, int size)
{
    char path[256];

    switch (mRno3) {
    case 0:
        mRno3++;
        DAT_004be5b0.mMode = 0x200;
        strcpy(DAT_004be5b0.mName, name);
        break;
    case 1:
        if (DAT_004be5b0.mcd_sys_open(mPort, 0) == 0 && result_error_check() >= 0) {
            mRno3++;
            strcpy(path, DAT_004be5b0.mMc[mPort].path);
            DAT_004be5b0.mpBuf = mem;
            DAT_004be5b0.mSize = size;
        }
        break;
    case 2:
        if (DAT_004be5b0.mcd_sys_write(mPort, 0) == 0 && result_error_check() >= 0)
            mRno3++;
        break;
    case 3:
        if (DAT_004be5b0.mcd_sys_close(mPort, 0) <= 0 && result_error_check() >= 0) {
            mRno3 = 0;
            return 1;
        }
        break;
    }
    return 0;
}

#endif
