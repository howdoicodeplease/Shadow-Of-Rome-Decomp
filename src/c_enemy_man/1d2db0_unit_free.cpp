#ifndef RECOVERED_C_ENEMY_MAN_UNIT_FREE_CPP
#define RECOVERED_C_ENEMY_MAN_UNIT_FREE_CPP

// Recovered from c_enemy_man.cpp: classENEMY_MAN::unit_free at 0x1d2db0,
// 160 bytes.  area -1 selects the global area word at 0x4be2e8; walks the
// world unit list and quits every unit whose be flag lacks bit 3, whose +0x44
// matches the area and whose group bit (from the byte at +0x84) is in
// char_grp_bit.
//
// The loop must advance pList right after reading pUnit at the top: a for-loop
// increment puts the pNext load in the bottom branch delay and grows the
// function to 168 bytes.

class classEMNPC_UNIT {
public:
    unsigned char mBe_flag;
    char pad0[0x44 - 1];
    int m44;
    char pad1[0x84 - 0x48];
    unsigned char m84;

    void emnpc_unit_quit();
};

struct WORLD_UNIT_LIST {
    WORLD_UNIT_LIST *pNext;
    classEMNPC_UNIT *pUnit;
};

extern unsigned short DAT_004be2e8;
extern WORLD_UNIT_LIST *DAT_00526aa8;

class classENEMY_MAN {
public:
    void unit_free(int char_grp_bit, int area);
};

void classENEMY_MAN::unit_free(int char_grp_bit, int area)
{
    WORLD_UNIT_LIST *pList;
    classEMNPC_UNIT *pUnit;

    if (area == -1)
        area = DAT_004be2e8;
    pList = DAT_00526aa8;
    while (pList != 0) {
        pUnit = pList->pUnit;
        pList = pList->pNext;
        if ((pUnit->mBe_flag & 8) != 0)
            continue;
        if (pUnit->m44 != area)
            continue;
        if ((char_grp_bit & (1 << pUnit->m84)) == 0)
            continue;
        pUnit->emnpc_unit_quit();
    }
}

#endif
