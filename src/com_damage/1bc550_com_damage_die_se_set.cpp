// Recovered from com_damage.cpp: com_damage_die_se_set at 0x1bc550, 248 bytes.

#ifndef RECOVERED_COM_DAMAGE_DIE_SE_SET_CPP
#define RECOVERED_COM_DAMAGE_DIE_SE_SET_CPP

class classCHARACTER {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    char pad0[0x38 - 3];
    unsigned long long m38;
    char pad1[0x382 - 0x40];
    short m382;
    char pad2[0x3a6 - 0x384];
    short m3a6;
};

extern "C" void se_call_setid_com__FUiUiUcUcPfUiScUc(
    unsigned int, unsigned int, unsigned char, unsigned char,
    float *, unsigned int, signed char, unsigned char);

int com_damage_die_se_set(classCHARACTER *pCom)
{
    if ((pCom->m3a6 & 0x8000) == 0 && pCom->m382 < 0) {
        unsigned int se;
        switch (pCom->m1) {
        case 0:
            se = 0x100050f;
            break;
        case 1:
            se = 0x1010a0f;
            break;
        case 2:
            if ((pCom->m38 & 0x200000000ULL) != 0)
                se = 0x300090c;
            else
                se = 0x100090f;
            break;
        }
        if ((pCom->m3a6 & 0x8000) == 0) {
            se_call_setid_com__FUiUiUcUcPfUiScUc(
                se, (unsigned int)pCom, pCom->m1, pCom->m2,
                (float *)((char *)pCom + 0x90), 0, 0, 0);
            pCom->m3a6 |= 0x8000;
        }
        return 0;
    }
    return 1;
}

#endif
