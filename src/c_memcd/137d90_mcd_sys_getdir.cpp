// Recovered from c_memcd.cpp: mcd_sys_getdir at 0x137d90, 412 bytes.
// memcard getdir state machine

// classMEMCARD::mcd_sys_getdir at 0x137d90, 412 bytes.
// chgdir from c_memcd.cpp: mcd_sys_mkdir at 0x137a60, 404 bytes.
// classMEMCARD::mcd_sys_mkdir: mcd_sys_close template

#ifndef RECOVERED_MCD_SYS_GETDIR_CPP
#define RECOVERED_MCD_SYS_GETDIR_CPP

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
    char path[0x58 - 0x18];     // +0x18
    void *mpTable;              // +0x58
    int mDir_num;               // +0x5c
    char pad_60[4];
    int fd;                     // +0x64
    char pad2[0x74 - 0x68];
};

class classMEMCARD {
public:
    unsigned char mRetry;       // +0x0
    unsigned char mBusy;        // +0x1
    char pad0[0x220 - 2];
    MCD_INFO mMc[2];            // +0x220

    int mcd_sys_getdir(int port, int slot);
};


extern "C" int sceMcGetDir(int port, int slot, const char *name, unsigned int mode, int maxent, void *table);
extern "C" char *strcpy(char *, const char *);
extern "C" char *strcat(char *, const char *);
extern char DAT_00498be0[];
extern "C" int sceMcSync(int mode, int *cmd, int *result);

int classMEMCARD::mcd_sys_getdir(int port, int slot)
{
    MCD_INFO *pMc = &mMc[port];
    char name[256];

    switch (pMc->r_no) {
    case 0:
        if (sceMcSync(1, &pMc->cmd, &pMc->result) == 0)
            return 1;
        pMc->r_no++;
        mBusy = 1;
        mRetry = 5;
    case 1:
        strcpy(name, pMc->path);
        strcat(name, DAT_00498be0);
        if (sceMcGetDir(port, slot, name, 0, 32, pMc->mpTable) == 0)
            pMc->r_no++;
        break;
    case 2:
        if (sceMcSync(1, &pMc->cmd, &pMc->result) == 1) {
            if (pMc->result >= -6) {
                pMc->r_no = 0;
                pMc->mDir_num = pMc->result;
                mBusy = 0;
                return 0;
            }
            if (mRetry) {
                pMc->r_no = 1;
                mRetry--;
            } else {
                pMc->r_no = 0;
                mBusy = 0;
                return 0;
            }
            pMc->mDir_num = -1;
        }
        break;
    }
    return 1;
}

#endif
