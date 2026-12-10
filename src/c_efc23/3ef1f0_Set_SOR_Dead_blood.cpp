#ifndef RECOVERED_C_EFC23_SET_SOR_DEAD_BLOOD_CPP
#define RECOVERED_C_EFC23_SET_SOR_DEAD_BLOOD_CPP

// Recovered from c_efc23.cpp: Set_SOR_Dead_blood at 0x3ef1f0, 140 bytes.
// Configdata.mAge_limit (0x551400 + 3) bit 0 suppresses the blood effect;
// otherwise allocates an EFC object through classEFC_SYS_COMMON::call with
// request 0x400003230001 and runs efc2303_dead_blood_init on it, returning 1
// on success and 0 when the age limit is set or the allocation fails.
//
// Configdata must be a plain extern (absolute lui/lbu), not .sdata.

class classCHARACTER;

struct classCONFIGDATA {
    char pad0[3];
    unsigned char mAge_limit;
};

extern classCONFIGDATA Configdata;
extern unsigned char DAT_004e7490[];
extern "C" void *call__19classEFC_SYS_COMMONFUl(void *, unsigned long);
extern "C" void efc2303_dead_blood_init__10classEFC23FP14classCHARACTERUc(
    void *, classCHARACTER *, unsigned char);

unsigned int Set_SOR_Dead_blood(classCHARACTER *pChar, unsigned char size)
{
    void *pEfc;
    if ((Configdata.mAge_limit & 1) != 0)
        return 0;
    pEfc = call__19classEFC_SYS_COMMONFUl(DAT_004e7490, 0x400003230001UL);
    if (pEfc != 0) {
        efc2303_dead_blood_init__10classEFC23FP14classCHARACTERUc(
            pEfc, pChar, size);
        return 1;
    }
    return 0;
}

#endif
