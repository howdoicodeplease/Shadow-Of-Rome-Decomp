// Recovered from c_memcd.cpp: mcd_sys_init at 0x138ad0, 464 bytes.
// classMEMCARD::mcd_sys_init: exact with 3.0b50

#ifndef RECOVERED_MCD_SYS_INIT_CPP
#define RECOVERED_MCD_SYS_INIT_CPP

// classMEMCARD::mcd_sys_init (0x138ad0): initialises the memory card
// library (retrying up to five times), clears both card slots and sets
// their save directory path and work buffer.

extern "C" int sceMcInit(void);
extern "C" int printf(const char *, ...);
extern "C" char *strcpy(char *, const char *);
extern "C" char *strcat(char *, const char *);

struct MCD_SLOT {
    unsigned char _pad_0[0x18];
    char mPath[0x40];                   // +0x18
    unsigned char *mpBuff;              // +0x58
    int mFile_no;                       // +0x5c
    unsigned char _pad_60[0x74 - 0x60];
};

class classMEMCARD {
public:
    unsigned char _pad_0[0x220];
    MCD_SLOT mSlot[2];                  // +0x220

    void mcd_sys_init();
};

extern char DAT_00498bf0[];
extern char DAT_00498c10[];
extern char DAT_00498c30[];
extern char DAT_00498c50[];
extern char DAT_00498bd0[];
extern unsigned char DAT_004be8c0[];
extern unsigned char DAT_004bf0c0[];

void classMEMCARD::mcd_sys_init()
{
    int i;

    int ret = sceMcInit();
    if (ret) switch (ret) {
    case -101: {
        int i;
        for (i = 0; i < 5; i++) {
            if (!sceMcInit()) {
                break;
            }
            printf(DAT_00498bf0, i);
        }
        break;
    }
    case -120:
        printf(DAT_00498c10);
        break;
    case -121:
        printf(DAT_00498c30);
        break;
    }
    for (i = 0; i < 2; i++) {
        unsigned char *p = (unsigned char *)&mSlot[i];
        int j;
        for (j = 0; j < sizeof(MCD_SLOT); j++) {
            *p++ = 0;
        }
    }
    strcpy(mSlot[0].mPath, DAT_00498c50);
    strcat(mSlot[0].mPath, DAT_00498bd0);
    strcat(mSlot[0].mPath, DAT_00498c50);
    strcpy(mSlot[1].mPath, DAT_00498c50);
    strcat(mSlot[1].mPath, DAT_00498bd0);
    strcat(mSlot[1].mPath, DAT_00498c50);
    mSlot[0].mpBuff = DAT_004be8c0;
    mSlot[1].mpBuff = DAT_004bf0c0;
    mSlot[0].mFile_no = -1;
    mSlot[1].mFile_no = -1;
}

#endif
