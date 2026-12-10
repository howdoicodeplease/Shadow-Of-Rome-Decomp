// Recovered from c_memcd.cpp: mcd_sys_read at 0x1380d0, 388 bytes.
// close twin; sceMcRead size unsigned

// classMEMCARD::mcd_sys_read at 0x1380d0, 388 bytes.
// Recovered from c_memcd.cpp: mcd_sys_read at 0x1383e0, 356 bytes.
// small thread: classMEMCARD::mcd_sys_read

#ifndef RECOVERED_MCD_SYS_READ_CPP
#define RECOVERED_MCD_SYS_READ_CPP

// classMEMCARD::mcd_sys_read  0x1383e0  (356 bytes)  from c_memcd.cpp
// Close the open file on memory card `port`: wait for any pending call,
// sceMcClose, then sync; a failed close is retried up to five times.
// Returns 1 while busy, otherwise the close result.

struct MCD_INFO {
    int r_no;                   // +0x0
    int cmd;                    // +0x4
    int type;                   // +0x8
    char pad0[0x10 - 0xc];
    int result;                 // +0x10
    char pad1[0x64 - 0x14];
    int fd;                     // +0x64
    char pad2[0x74 - 0x68];
};

class classMEMCARD {
public:
    unsigned char mRetry;       // +0x0
    unsigned char mBusy;        // +0x1
    char pad0[0x18 - 2];
    void *mpBuf;                // +0x18
    int mSize;                  // +0x1c
    char pad1[0x220 - 0x20];
    MCD_INFO mMc[2];            // +0x220

    int mcd_sys_read(int port, int);
};

extern "C" int sceMcRead(int fd, void *buf, unsigned int size);
extern "C" int sceMcSync(int mode, int *cmd, int *result);

int classMEMCARD::mcd_sys_read(int port, int)
{
    MCD_INFO *pMc = &mMc[port];

    switch (pMc->r_no) {
    case 0:
        if (sceMcSync(1, &pMc->cmd, &pMc->result) == 0)
            return 1;
        pMc->r_no++;
        mBusy = 1;
        mRetry = 5;
    case 1:
        if (sceMcRead(pMc->fd, mpBuf, mSize) == 0)
            pMc->r_no++;
        break;
    case 2:
        if (sceMcSync(1, &pMc->cmd, &pMc->result) == 1) {
            if (pMc->result >= 0) {
                pMc->r_no = 0;
                mBusy = 0;
                return 0;
            }
            switch (pMc->result) {
            case -3:
            case -4:
                pMc->r_no = 0;
                mBusy = 0;
                return 0;
            case -2:
            case -5:
            default:
                if (mRetry) {
                    pMc->r_no = 1;
                    mRetry--;
                    break;
                }
                pMc->r_no = 0;
                mBusy = 0;
                return 0;
            }
        }
        break;
    }
    return 1;
}

#endif
