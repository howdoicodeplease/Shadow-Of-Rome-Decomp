// Recovered from c_character.cpp: weapon_equip_check at 0x1b7150, 492 bytes.
// big10 clean C

#ifndef RECOVERED_WEAPON_EQUIP_CHECK_CPP
#define RECOVERED_WEAPON_EQUIP_CHECK_CPP

// classCHARACTER::weapon_equip_check  0x1b7150  (492 bytes)
// from c_character.cpp.  Checks whether this character may pick up pWep
// (game-mode and weapon-type limits), and if so equips it in the hand the
// weapon attribute asks for.  Returns 1 when equipped.

class classCHARACTER;

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mType;            // +0x2
    unsigned char _pad_3[0x381];
    classCHARACTER *mpOwner;        // +0x384
    unsigned char _pad_388[0xd];
    unsigned char mHand;            // +0x395
    signed char mHold;              // +0x396
    signed char mLock;              // +0x397
    unsigned char _pad_398[0x150];
    unsigned long mAttr;            // +0x4e8
    void status_set(int p0);
};

class classCHARACTER {
public:
    unsigned char _pad_0[1];
    unsigned char m1;               // +0x1
    unsigned char _pad_2[0x446];
    unsigned long mWep_able;        // +0x448
    unsigned char _pad_450[0x100];
    classWEAPON *mpWep_get;         // +0x550
    int weapon_equip_check(classWEAPON *pWep);
};

extern unsigned char DAT_00551401;
extern unsigned char DAT_00551403;
extern unsigned char DAT_004be304;
extern unsigned int DAT_00434d70[];

static inline int able_check(classCHARACTER *pChr, classWEAPON *pWep)
{
    if ((DAT_00551403 & 8) && (pWep->mAttr & 0x0400000000000000UL))
        return 0;
    if (DAT_00551401 == 1 && (DAT_004be304 == 3 || DAT_004be304 == 0) && pChr->m1 && (pWep->mAttr & 0x0080000000000000UL))
        return 0;
    return pChr->mWep_able & DAT_00434d70[pWep->mType];
}

int classCHARACTER::weapon_equip_check(classWEAPON *pWep)
{
    unsigned long attr;
    unsigned long hand;

    if (!able_check(this, pWep))
        return 0;
    if (pWep->mLock == 0) {
        attr = pWep->mAttr;
        hand = attr & 3;
        if (hand) {
            if (hand && (attr & 0x41000000)) {
                mpWep_get = pWep;
                mpWep_get->mpOwner = this;
                mpWep_get->mHold = -1;
                mpWep_get->status_set(3);
                switch (hand) {
                case 1:
                case 3:
                    mpWep_get->mHand = 0;
                    break;
                case 2:
                    mpWep_get->mHand = 1;
                    break;
                }
                return 1;
            }
        } else if (attr & 0x40) {
            mpWep_get = pWep;
            mpWep_get->mpOwner = this;
            mpWep_get->mHold = -1;
            mpWep_get->status_set(3);
            mpWep_get->mHand = 10;
            return 1;
        }
    }
    return 0;
}

#endif
