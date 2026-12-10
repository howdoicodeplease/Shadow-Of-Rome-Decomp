#ifndef RECOVERED_C_EFC09_SET_HALBERT_SANDSMOKE_CPP
#define RECOVERED_C_EFC09_SET_HALBERT_SANDSMOKE_CPP

// Recovered from c_efc09.cpp: Set_halbert_sandsmoke at 0x1ce5c0, 140 bytes.
// Bails out for a null weapon; otherwise allocates an EFC09 through
// classEFC_SYS_COMMON::call with request 0x40001090002, stores the weapon at
// +0x44, the rgba at +0x20 and the (zero-extended) frame at +0x90, then runs
// efc0901_halbert_init(ofs) on it.
//
// The allocation must use the assignment-in-condition form: `pEfc = call(...)`
// followed by a separate `if (pEfc != 0)` moves the result into a0 before the
// test and leaves a nop in the delay slot.

class classWEAPON;

class classEFC09 {
public:
    char pad0[0x20];
    unsigned int m20;
    char pad1[0x44 - 0x24];
    classWEAPON *m44;
    char pad2[0x90 - 0x48];
    unsigned int m90;

    void efc0901_halbert_init(float *ofs);
};

extern unsigned char DAT_004e7490[];
extern "C" void *call__19classEFC_SYS_COMMONFUl(void *, unsigned long);

void Set_halbert_sandsmoke(classWEAPON *pWep, float *ofs,
                           unsigned short frame, unsigned int rgba)
{
    classEFC09 *pEfc;

    if (pWep == 0)
        return;
    if ((pEfc = (classEFC09 *)call__19classEFC_SYS_COMMONFUl(
             DAT_004e7490, 0x40001090002UL)) != 0) {
        pEfc->m44 = pWep;
        pEfc->m20 = rgba;
        pEfc->m90 = frame;
        pEfc->efc0901_halbert_init(ofs);
    }
}

#endif
