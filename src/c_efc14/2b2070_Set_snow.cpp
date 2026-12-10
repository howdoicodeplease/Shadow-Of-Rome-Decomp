#ifndef RECOVERED_C_EFC14_SET_SNOW_CPP
#define RECOVERED_C_EFC14_SET_SNOW_CPP

// Recovered from c_efc14.cpp: Set_snow at 0x2b2070, 136 bytes.
// Allocates an EFC object through classEFC_SYS_COMMON::call with request
// 0x100140003, then fills it: +0x90 = flag, +0x10 |= 0x21, +0x20 =
// 0x5f4f4f4f, and clears bytes +0x12/+0x13/+0x2c and word +0x24.  Returns 1,
// or 0 when the allocation fails.
//
// The positive `if (pEfc != 0) { ...; return 1; } return 0;` form is required:
// an early `if (pEfc == 0) return 0;` moves the failure inline and bnez-es
// around the body (128 B / 21 words).  The request is a 64-bit constant
// (li 1 + dsll32, lui/ori 0x140003, or), and DAT_004e7490 must be a symbol for
// the lui/addiu pair.

extern "C" void *call__19classEFC_SYS_COMMONFUl(void *, unsigned long);
extern unsigned char DAT_004e7490[];

unsigned int Set_snow(unsigned int flag)
{
    void *pEfc = call__19classEFC_SYS_COMMONFUl(DAT_004e7490,
                                                0x100140003UL);
    if (pEfc != 0) {
        *(unsigned int *)((char *)pEfc + 0x90) = flag;
        *(unsigned short *)((char *)pEfc + 0x10) |= 0x21;
        *(unsigned int *)((char *)pEfc + 0x20) = 0x5f4f4f4f;
        *(unsigned char *)((char *)pEfc + 0x13) = 0;
        *(unsigned int *)((char *)pEfc + 0x24) = 0;
        *(unsigned char *)((char *)pEfc + 0x2c) = 0;
        *(unsigned char *)((char *)pEfc + 0x12) = 0;
        return 1;
    }
    return 0;
}

#endif
