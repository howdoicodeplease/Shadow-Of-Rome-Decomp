// Recovered from c_memcd.cpp: mcd_sys_open at 0x138550, 460 bytes.
// memcard open state machine

// classMEMCARD::mcd_sys_open at 0x138550, 460 bytes.
// chgdir from c_memcd.cpp: mcd_sys_mkdir at 0x137a60, 404 bytes.
// classMEMCARD::mcd_sys_mkdir: mcd_sys_close template

#ifndef RECOVERED_MCD_SYS_OPEN_CPP
#define RECOVERED_MCD_SYS_OPEN_CPP

// classMEMCARD::mcd_sys_mkdir (0x137a60): creates the save directory on
// memory card `port`, slot `slot`: waits for any pending call, issues
// sceMcMkdir and syncs. Success, "already exists" and the no-card/format
// errors end the call; anything else is retried up to five times.
// Returns 1 while busy, otherwise the result.

struct MCD_INFO {
    int r_no;                   // +0x0
    int cmd;                    // +0x4
    int type;                   // +0x8
    char pad0[0x10 - 0xc];
    int result;                 // +0x10
    char pad1[0x18 - 0x14];
    char path[0x64 - 0x18];     // +0x18
    int fd;                     // +0x64
    char pad2[0x74 - 0x68];
};

class classMEMCARD {
public:
    unsigned char mRetry;       // +0x0
    unsigned char mBusy;        // +0x1
    unsigned short mMode;       // +0x2
    char pad0[0x20 - 4];
    char mName[0x220 - 0x20];   // +0x20
    MCD_INFO mMc[2];            // +0x220

    int mcd_sys_open(int port, int slot);
};


extern "C" int sceMcOpen(int port, int slot, const char *name, int mode);
extern "C" char *strcpy(char *, const char *);
extern "C" char *strcat(char *, const char *);
extern char DAT_004bf8c0[];
extern "C" int sceMcSync(int mode, int *cmd, int *result);

int classMEMCARD::mcd_sys_open(int port, int slot)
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
        strcpy(DAT_004bf8c0, pMc->path);
        strcat(DAT_004bf8c0, mName);
        if (sceMcOpen(port, slot, DAT_004bf8c0, mMode) == 0)
            pMc->r_no++;
        break;
    case 2:
        if (sceMcSync(1, &pMc->cmd, &pMc->result) == 1) {
            if (pMc->result >= 0) {
                pMc->r_no = 0;
                mBusy = 0;
                pMc->fd = pMc->result;
                return 0;
            }
            switch (pMc->result) {
            case -4:
                pMc->r_no = 0;
                mBusy = 0;
                return 0;
            case -2:
            case -5:
            case -6:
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
