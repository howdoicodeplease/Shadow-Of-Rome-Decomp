// Recovered from com_damage.cpp: Call_dmg_se at 0x1bbf10, 332 bytes.

#ifndef RECOVERED_CALL_DMG_SE_CPP
#define RECOVERED_CALL_DMG_SE_CPP

class classCHARACTER {
public:
    char pad0[1];
    unsigned char m1;
    unsigned char m2;
    char pad1[0x38 - 3];
    char pad2[0x382 - 0x38];
    short m382;
    char pad3[0x6e8 - 0x384];
    unsigned int m6e8;
    char pad4[0x75e - 0x6ec];
    signed char m75e;
    char pad5[0x77c - 0x75f];
    signed char m77c;
};

extern "C" unsigned char DAT_00551410;
extern "C" void se_call_setid_com__FUiUiUcUcPfUiScUc(
    unsigned int, unsigned int, unsigned char, unsigned char,
    float *, unsigned int, signed char, unsigned char);
int com_damage_die_se_set(classCHARACTER *);

void Call_dmg_se(classCHARACTER *pCom, unsigned int se, unsigned char flag)
{
    if (pCom->m1 == 0) {
        if (pCom->m382 >= 0)
            se_call_setid_com__FUiUiUcUcPfUiScUc(
                se, (unsigned int)pCom, pCom->m1, pCom->m2,
                (float *)((char *)pCom + 0x90), 0, 0, 0);
        else
            com_damage_die_se_set(pCom);
    }
    else if (pCom->m77c == 0) {
        if (pCom->m382 >= 0) {
            if ((flag & 0xff) == 0) {
                if (pCom->m75e != -1)
                    se_call_setid_com__FUiUiUcUcPfUiScUc(
                        0x0d00090d, (unsigned int)pCom, pCom->m1, pCom->m2,
                        (float *)((char *)pCom + 0x90), 0, 0, 0);
                else
                    se_call_setid_com__FUiUiUcUcPfUiScUc(
                        se, (unsigned int)pCom, pCom->m1, pCom->m2,
                        (float *)((char *)pCom + 0x90), 0, 0, 0);
            }
            else
                se_call_setid_com__FUiUiUcUcPfUiScUc(
                    se, (unsigned int)pCom, pCom->m1, pCom->m2,
                    (float *)((char *)pCom + 0x90), 0, 0, 0);
        }
        else if ((pCom->m6e8 & 4) != 0 || DAT_00551410 != 0)
            com_damage_die_se_set(pCom);
    }
}

#endif
