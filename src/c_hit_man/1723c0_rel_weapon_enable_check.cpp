// Recovered from c_hit_man.cpp: rel_weapon_enable_check at 0x1723c0, 400 bytes.
// tools thread clean C

#ifndef RECOVERED_REL_WEAPON_ENABLE_CHECK_CPP
#define RECOVERED_REL_WEAPON_ENABLE_CHECK_CPP

// rel_weapon_enable_check at 0x1723c0

class classCHARACTER {
public:
    unsigned char mBe_flag;         // +0x0
    unsigned char mGroup;           // +0x1
    unsigned char _pad_2[0x382];
    classCHARACTER *mpOwner;        // +0x384
    unsigned char _pad_388[0xc8];
    unsigned char mChar_group;      // +0x450
    unsigned char mHit_enable_char_group; // +0x451
};

class classWEAPON : public classCHARACTER {
};

struct HIT_WORK {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1;
    unsigned char mGroup;           // +0x2
    unsigned char mStatus;          // +0x3
    classCHARACTER *pParent;        // +0x4
};

class classHIT_MAN {
public:
    signed char mQue_entry_num;     // +0x0

    int rel_weapon_enable_check(HIT_WORK *pHit_m, HIT_WORK *pHit_s);
};

int classHIT_MAN::rel_weapon_enable_check(HIT_WORK *pHit_m, HIT_WORK *pHit_s)
{
    classWEAPON *pWep;
    classCHARACTER *pChar_m;
    classCHARACTER *pChar_s;

    pChar_m = pHit_m->pParent;
    if (!pChar_m) {
        return -1;
    }
    pChar_s = pHit_s->pParent;
    if (!pChar_s) {
        return -1;
    }
    switch (pHit_s->mGroup) {
    case 5:
    case 6:
    case 9:
        return -1;
    }
    switch (pChar_m->mGroup) {
    case 0:
    case 1:
    case 2:
        if (!pChar_m) {
            return -1;
        }
        break;
    case 4:
        pWep = (classWEAPON *)pChar_m;
        pChar_m = pWep->mpOwner;
        if (!pChar_m) {
            return -1;
        }
        if (pWep == pChar_m) {
            return -1;
        }
        break;
    default:
        return -1;
    }
    switch (pChar_s->mGroup) {
    case 0:
    case 1:
    case 2:
        if (!pChar_s) {
            return -1;
        }
        break;
    case 4:
        pWep = (classWEAPON *)pChar_s;
        pChar_s = pWep->mpOwner;
        if (!pChar_s) {
            return -1;
        }
        if (pWep == pChar_s) {
            return -1;
        }
        break;
    default:
        return -1;
    }
    if (pChar_m->mHit_enable_char_group & (1 << pChar_s->mChar_group)) {
        return 1;
    }
    return 0;
}

#endif
