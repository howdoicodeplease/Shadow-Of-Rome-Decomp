// Recovered from area022.cpp: area022_dart_hit_check at 0x3e09e0, 324 bytes.
// small thread: area022_dart_hit_check

#ifndef RECOVERED_AREA022_DART_HIT_CHECK_CPP
#define RECOVERED_AREA022_DART_HIT_CHECK_CPP

// area022_dart_hit_check  0x3e09e0  (324 bytes)  from area022.cpp
// While the player owns item item_id, look for a thrown dart (weapon 183
// or 201 in flight state 8) standing on sound attribute snd_id that is
// not the dart already recorded; return it, or 0.

class classSCENARIO {
public:
    unsigned char item_check(unsigned char lv, unsigned int no);
};

class classSND_ATR {
public:
    int get_sndatr_id(unsigned char (*pAtr)[4], float *pPos, float range);
};

class classWEAPON {
public:
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1;
    unsigned char mId;              // +0x2
    unsigned char _pad_3[0x90 - 3];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x399 - 0xa0];
    signed char mThrow_status;      // +0x399
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *pNext;           // +0x0
    classWEAPON *pWork;             // +0x4
};

struct A022_FREE {
    signed char mWear_no;           // +0x0
    unsigned char _pad_1[3];
    classWEAPON *pWep;              // +0x4
    int mTimer;                     // +0x8
};

class classAREA {
public:
    unsigned char _pad_0[16];
    signed char mFree[12];          // +0x10 (A022_FREE)
};

extern classSCENARIO DAT_00551c00;
extern classSND_ATR DAT_004b1f54 __attribute__((section(".sdata")));
extern WORK_MAN_LIST *DAT_004e69f0;
extern unsigned short DAT_004be338;

// The player character kind is bits 4..7 of the save word.
static inline bool pl_kind_is_main(void)
{
    return ((DAT_004be338 >> 4) & 0xf) == 0 || ((DAT_004be338 >> 4) & 0xf) == 3;
}

// The item level is 0 for the two main characters, 1 for kind 1 and 2 otherwise.
static inline unsigned char pl_item_lv(void)
{
    return pl_kind_is_main() ? (unsigned char)0
                             : (((DAT_004be338 >> 4) & 0xf) == 1 ? (unsigned char)1
                                                                 : (unsigned char)2);
}

classWEAPON *area022_dart_hit_check(classAREA *pArea, unsigned int item_id, unsigned char snd_id)
{
    A022_FREE *pAf;
    classWEAPON *pWep;
    WORK_MAN_LIST *pList;
    unsigned char sndatr[4] __attribute__((aligned(16))); // retail keeps it at sp+0x50

    pAf = (A022_FREE *)pArea->mFree;
    if (DAT_00551c00.item_check(pl_item_lv(), item_id)) {
        for (pList = DAT_004e69f0; pList; pList = pList->pNext) {
            pWep = pList->pWork;
            if (pWep->mFlag && (pWep->mId == 183 || pWep->mId == 201) && pWep->mThrow_status == 8) {
                DAT_004b1f54.get_sndatr_id(&sndatr, pWep->mPos, 1.0f);
                if (sndatr[0] == snd_id && pAf->pWep != pWep)
                    return pWep;
            }
        }
    }
    return 0;
}

#endif
