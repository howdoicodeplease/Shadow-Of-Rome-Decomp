// Recovered from c_enemy_man.cpp: unit_call at 0x1d2e50, 244 bytes.
// unit_call

#ifndef RECOVERED_UNIT_CALL_CPP
#define RECOVERED_UNIT_CALL_CPP

// classENEMY_MAN::unit_call at 0x1d2e50 (244 bytes, c_enemy_man.cpp).

class classEMNPC_EX;

class classEMNPC_UNIT {
public:
    unsigned char mFlag;           // +0x0
    unsigned char _pad_1[0x42 - 1];
    short m42;                     // +0x42
    int mArea;                     // +0x44
    unsigned char _pad_48[0x84 - 0x48];
    unsigned char mChar_grp;       // +0x84
};

struct UNIT_LIST {
    UNIT_LIST * pNext;             // +0x0
    classEMNPC_UNIT * pUnit;       // +0x4
};

class classENEMY_MAN {
public:
    void unit_call(int char_grp_bit, int area, int ap_grp);
};

extern unsigned int DAT_004ea16c;
extern unsigned short DAT_004be2e8;
extern UNIT_LIST * DAT_00526aa8;

extern "C" int area_jump(classEMNPC_UNIT *, int, int);
extern "C" classEMNPC_EX * unit_change_model(classENEMY_MAN *, classEMNPC_UNIT *);

void classENEMY_MAN::unit_call(int char_grp_bit, int area, int ap_grp)
{
    UNIT_LIST * pList;
    classEMNPC_UNIT * pUnit;

    if (DAT_004ea16c & 0x40000000)
        return;
    if (area == DAT_004be2e8)
        return;
    pList = DAT_00526aa8;
    while (pList) {
        pUnit = pList->pUnit;
        pList = pList->pNext;
        if (!(pUnit->mFlag & 8) && pUnit->mArea == area && (char_grp_bit & (1 << pUnit->mChar_grp)) && pUnit->m42 >= 0) {
            if (area_jump(pUnit, DAT_004be2e8, ap_grp))
                unit_change_model(this, pUnit);
        }
    }
}

#endif
