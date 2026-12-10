// Recovered from c_efc18.cpp: Set_stick_blood at 0x2f3b40, 192 bytes.

#ifndef RECOVERED_SET_STICK_BLOOD_CPP
#define RECOVERED_SET_STICK_BLOOD_CPP

// Sibling clone of Set_SOR_Dead_blood (0x3ef1f0) onto Set_stick_blood (0x2f3b40) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

#ifndef RECOVERED_C_EFC23_SET_SOR_DEAD_BLOOD_CPP
#define RECOVERED_C_EFC23_SET_SOR_DEAD_BLOOD_CPP

// Set_stick_blood at 0x2f3b40, 192 bytes (template: Set_SOR_Dead_blood 0x3ef1f0).
// Returns 0 when Configdata.mAge_limit bit 0 is set, when DAT_004e483c has
// 0x100 set, or (never, but retail tests it) when (flags & 0x20 | 0x40) is 0:
// precedence makes that `(flags & 0x20) | 0x40`, an andi + ori + bne in retail.
// Otherwise allocates EFC request 0x400006180001 and runs
// classEFC18::efc1806_blood_stick_init(pos, norm, radius) on it, returning 1.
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
extern unsigned int DAT_004e483c;
extern "C" void efc1806_blood_stick_init__10classEFC18FPfPfUs(
    void *, float *, float *, unsigned short);

unsigned int Set_stick_blood(float *pos, float *norm, unsigned short radius)
{
    void *pEfc;
    if ((Configdata.mAge_limit & 1) != 0)
        return 0;
    if ((DAT_004e483c & 0x100) || !(DAT_004e483c & 0x20 | 0x40))
        return 0;
    pEfc = call__19classEFC_SYS_COMMONFUl(DAT_004e7490, 0x400006180001UL);
    if (pEfc != 0) {
        efc1806_blood_stick_init__10classEFC18FPfPfUs(pEfc, pos, norm, radius);
        return 1;
    }
    return 0;
}

#endif

#endif
