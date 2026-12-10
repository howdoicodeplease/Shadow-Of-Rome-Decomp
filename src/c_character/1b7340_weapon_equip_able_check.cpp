// Recovered from c_character.cpp: classCHARACTER::weapon_equip_able_check
// at 0x1b7340, 200 bytes. Frontier function: Ghidra draft + repair.
// The ability table is indexed at DAT_00434d70 (lui/addiu), the two mask
// loads are 64-bit, and the global gate accepts 0 or 3.

#ifndef RECOVERED_WEAPON_EQUIP_ABLE_CHECK_CPP
#define RECOVERED_WEAPON_EQUIP_ABLE_CHECK_CPP

class classWEAPON;
extern unsigned char DAT_00434d70[];
class classCHARACTER {
public:
    int weapon_equip_able_check(classWEAPON* pWep);
};

int classCHARACTER::weapon_equip_able_check(classWEAPON* pWep)
{
    unsigned char* self = (unsigned char*)this;
    unsigned char* wep = (unsigned char*)pWep;
    unsigned long long v1;
    unsigned int v0;
    unsigned long long uVar2;
    
    if ((*(unsigned char*)0x551403 & 8) == 0) goto LAB_001b7378;
    v1 = *(unsigned long long*)(wep + 0x4e8);
    if ((v1 & 0x400000000000000ULL) == 0) goto LAB_001b7378;
    v0 = 0;
    goto LAB_001b7400;
    
LAB_001b7378:
    if (*(unsigned char*)0x551401 != 1) goto LAB_001b73d8;
    if (*(unsigned char*)0x4be304 == 3 || *(unsigned char*)0x4be304 == 0) {
        v0 = *(unsigned char*)(self + 1);
        if (v0 == 0) goto LAB_001b73d8;
        v1 = *(unsigned long long*)(wep + 0x4e8);
        if ((v1 & 0x80000000000000ULL) == 0) goto LAB_001b73d8;
        v0 = 0;
        goto LAB_001b7400;
    }
    
LAB_001b73d8:
    uVar2 = ((unsigned int *)DAT_00434d70)[*(unsigned char *)(wep + 2)];
    v0 = (unsigned int)(*(unsigned long long*)(self + 0x448) & uVar2);
    
LAB_001b7400:
    return v0;
}

#endif
