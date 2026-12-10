// Recovered from c_efc09.cpp: Set_sandsmoke at 0x1ce650, 180 bytes.
// index the table directly; CW hoists &tbl[type].id

// Recovered from c_efc09.cpp: Set_sandsmoke at 0x1ce650, 180 bytes.
// Spawns the type's count of EFC09 sand smokes from the table at 0x437ce0
// (0x28 bytes per type: count at +0, request id at +4).

#ifndef RECOVERED_SET_SANDSMOKE_CPP
#define RECOVERED_SET_SANDSMOKE_CPP

struct SANDSMOKE_TBL {
    unsigned char num;
    char pad1[3];
    unsigned char id;
    char pad5[0x28 - 5];
};

class classEFC09 {
public:
    char pad0[0xb4];
    SANDSMOKE_TBL *mpTbl;

    void efc0900_sandsmoke_init(float *pos);
};

extern SANDSMOKE_TBL DAT_00437ce0[];
extern unsigned char DAT_004e7490[];
extern "C" void *call__19classEFC_SYS_COMMONFUl(void *, unsigned long);

void Set_sandsmoke(float *pos, unsigned int type)
{
    classEFC09 *pEfc;
    unsigned char i;

    for (i = 0; i < DAT_00437ce0[type].num; i++) {
        if ((pEfc = (classEFC09 *)call__19classEFC_SYS_COMMONFUl(
                 DAT_004e7490, (unsigned long)DAT_00437ce0[type].id | 0x40000090000UL)) != 0) {
            pEfc->mpTbl = &DAT_00437ce0[type];
            pEfc->efc0900_sandsmoke_init(pos);
        }
    }
}

#endif
