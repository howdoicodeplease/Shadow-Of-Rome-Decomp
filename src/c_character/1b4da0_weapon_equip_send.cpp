// Recovered from c_character.cpp: weapon_equip_send at 0x1b4da0, 188 bytes.
// inline_miner clean C

#ifndef RECOVERED_WEAPON_EQUIP_SEND_CPP
#define RECOVERED_WEAPON_EQUIP_SEND_CPP

// classCHARACTER::weapon_equip_send (0x1b4da0)

class classOBJ_MODEL;
class classCHARACTER;

class classWEAPON {
public:
    unsigned char _pad_0[0x384];
    classCHARACTER *mpChar;         // +0x384
    unsigned char _pad_388[0x396 - 0x388];
    signed char mHand;              // +0x396
    unsigned char _pad_397[0x4e8 - 0x397];
    unsigned long mAtr;             // +0x4e8
    void release_set(classOBJ_MODEL *pObj, unsigned char flag);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x51c];
    classWEAPON *mpWep[46];         // +0x51c
    unsigned char _pad_5d4[2];
    signed char m5d6;               // +0x5d6
    int weapon_equip_send(classCHARACTER *pChar, int parts);
};

int classCHARACTER::weapon_equip_send(classCHARACTER *pChar, int parts)
{
    classWEAPON *pWep;

    if (pChar->mpWep[parts]) {
        return 0;
    }
    pWep = mpWep[parts];
    if (!pWep) {
        return 0;
    }
    pWep->release_set((classOBJ_MODEL *)this, 0);
    pWep->mpChar = pChar;
    pChar->mpWep[parts] = pWep;
    pWep->mHand = -1;
    if (pWep->mAtr & 0x200000000000UL) {
        pChar->m5d6 = m5d6;
    }
    return 1;
}

#endif
