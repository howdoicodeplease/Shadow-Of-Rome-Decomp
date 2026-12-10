#ifndef RECOVERED_C_MEMCD_MCD_SYS_CHECK_CPP
#define RECOVERED_C_MEMCD_MCD_SYS_CHECK_CPP

// Recovered from c_memcd.cpp: classMEMCARD::mcd_sys_check at 0x138a30, 160 B.
// Per-port MCD_INFO (116-byte stride at +0x220).  When polling_busy is clear it
// issues sceMcGetInfo(port, slot, &type, 0, 0) and marks busy; then sceMcSync
// (mode 1) either returns 1 (ret 0) or clears busy and returns result.
//
// The sync test must be the positive `== 0 return 1` form so MWCC branches
// with bnez to the clear/result arm like retail.

struct MCD_INFO {
    int r_no;
    int cmd;
    int type;
    char pad0[0x10 - 0xc];
    int result;
    char pad1[0x70 - 0x14];
    signed char polling_busy;
};

class classMEMCARD {
public:
    char pad0[0x220];
    MCD_INFO mMc[2];

    int mcd_sys_check(int port, int slot);
};

extern "C" int sceMcGetInfo(int port, int slot, int *type, int *free_block,
                            int *format);
extern "C" int sceMcSync(int mode, int *cmd, int *result);

int classMEMCARD::mcd_sys_check(int port, int slot)
{
    MCD_INFO *pMc = &mMc[port];

    if (pMc->polling_busy == 0) {
        if (sceMcGetInfo(port, slot, &pMc->type, 0, 0) != 0)
            return 1;
        pMc->polling_busy = 1;
    }
    if (sceMcSync(1, &pMc->cmd, &pMc->result) == 0)
        return 1;
    pMc->polling_busy = 0;
    return pMc->result;
}

#endif
