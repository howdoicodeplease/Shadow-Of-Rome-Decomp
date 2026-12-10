// Recovered from c_memcd.cpp: mcd_sys_format at 0x138720, 372 bytes.
// classMEMCARD::mcd_sys_format: format state machine with retry

#ifndef RECOVERED_MCD_SYS_FORMAT_CPP
#define RECOVERED_MCD_SYS_FORMAT_CPP

struct MCD_INFO {
    int mStep;                  // +0x0
    int mCmd;                   // +0x4
    unsigned char _pad_8[8];
    int mResult;                // +0x10
    unsigned char _pad_14[0x74 - 0x14];
};

class classMEMCARD {
public:
    unsigned char mRetry;       // +0x0
    unsigned char mBusy;        // +0x1
    unsigned char _pad_2[0x220 - 2];
    MCD_INFO mInfo[2];          // +0x220
    int mcd_sys_format(int port, int slot);
};

extern "C" int sceMcSync(int mode, int *cmd, int *result);
extern "C" int sceMcFormat(int port, int slot);

int classMEMCARD::mcd_sys_format(int port, int slot)
{
    MCD_INFO *pMc;

    pMc = &mInfo[port];
    switch (pMc->mStep) {
    case 0:
        if (!sceMcSync(1, &pMc->mCmd, &pMc->mResult)) {
            return 1;
        }
        pMc->mStep++;
        mBusy = 1;
        mRetry = 10;
    case 1:
        if (sceMcFormat(port, slot) == 0) {
            pMc->mStep++;
        }
        break;
    case 2:
        if (sceMcSync(1, &pMc->mCmd, &pMc->mResult) == 1) {
            switch (pMc->mResult) {
            case 0:
                pMc->mStep = 0;
                mBusy = 0;
                return pMc->mResult;
            case -5:
            default:
                if (mRetry) {
                    pMc->mStep = 1;
                    mRetry--;
                } else {
                    pMc->mStep = 0;
                    mBusy = 0;
                    return pMc->mResult;
                }
                break;
            }
        }
        break;
    }
    return 1;
}

#endif
