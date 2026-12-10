// Recovered from pl_common.cpp: pl_damage_career_set at 0x15a200, 204 bytes.
// pl_damage_career_set matched (group2)

#ifndef RECOVERED_PL_DAMAGE_CAREER_SET_CPP
#define RECOVERED_PL_DAMAGE_CAREER_SET_CPP

// pl_damage_career_set at 0x15a200 (pl_common.cpp).

class classSAVEDATA;

class classOBJ_MODEL {
public:
    unsigned char m0;
    unsigned char mType;           // +0x1
    unsigned char _pad_2[0x384 - 2];
    classOBJ_MODEL * mpOwner;      // +0x384
    classOBJ_MODEL * mpHolder;     // +0x388
};
typedef classOBJ_MODEL classWEAPON;

struct HIT_WORK {
    unsigned char _pad_0[0x88];
    classOBJ_MODEL * mpObj;        // +0x88
};

class classPLAYER {
public:
    unsigned char _pad_0[0x448];
    unsigned long mCondition;      // +0x448
};

extern classSAVEDATA DAT_00551c00;
extern "C" int gain_career(classSAVEDATA *, int, int);

void pl_damage_career_set(classPLAYER * pPl, HIT_WORK * pHit, int type)
{
    classOBJ_MODEL * pObj;
    classWEAPON * pWep;

    if (pPl->mCondition & 0xc0) {
        return;
    }
    pObj = pHit->mpObj;
    if (pObj->mType == 2) {
        gain_career(&DAT_00551c00, type, 1);
    } else if (pObj->mType == 4) {
        pWep = pObj->mpOwner;
        if (pWep && pWep != pObj) {
            if (pWep->mType == 2) {
                gain_career(&DAT_00551c00, type, 1);
            }
        } else {
            pWep = pObj->mpHolder;
            if (pWep && pWep->mType == 2) {
                gain_career(&DAT_00551c00, type, 1);
            }
        }
    }
}

#endif
