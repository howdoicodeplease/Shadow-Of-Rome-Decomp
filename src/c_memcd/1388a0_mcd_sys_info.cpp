// Recovered from c_memcd.cpp: mcd_sys_info at 0x1388a0, 396 bytes.
// mkdir twin with sceMcGetInfo

// classMEMCARD::mcd_sys_info at 0x1388a0, 396 bytes.
// chgdir from c_memcd.cpp: mcd_sys_mkdir at 0x137a60, 404 bytes.
// classMEMCARD::mcd_sys_mkdir: mcd_sys_close template

#ifndef RECOVERED_MCD_SYS_INFO_CPP
#define RECOVERED_MCD_SYS_INFO_CPP

// classMEMCARD::mcd_sys_mkdir (0x137a60): creates the save directory on
// memory card `port`, slot `slot`: waits for any pending call, issues
// sceMcMkdir and syncs. Success, "already exists" and the no-card/format
// errors end the call; anything else is retried up to five times.
// Returns 1 while busy, otherwise the result.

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
    char pad0[0x220 - 2];
    MCD_INFO mMc[2];            // +0x220

    int mcd_sys_info(int port, int slot);
};


extern "C" int sceMcGetInfo(int port, int slot, int *type, int *free, int *format);
extern "C" int sceMcSync(int mode, int *cmd, int *result);

int classMEMCARD::mcd_sys_info(int port, int slot)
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
        if (sceMcGetInfo(port, slot, &pMc->type, &pMc->free, &pMc->format) == 0)
            pMc->r_no++;
        break;
    case 2:
        if (sceMcSync(1, &pMc->cmd, &pMc->result) == 1) {
            switch (pMc->result) {
            case 0:
            case -1:
                pMc->r_no = 0;
                mBusy = 0;
                return pMc->result;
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
                return pMc->result;
            }
        }
        break;
    }
    return 1;
}

#endif
