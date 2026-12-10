// Recovered from c_pl_change.cpp: exit at 0x30ff40, 268 bytes.
// small thread: classPL_CHANGE::exit (pl_item_lv inline as in area022_init)

#ifndef RECOVERED_EXIT_CPP
#define RECOVERED_EXIT_CPP

// classPL_CHANGE::exit  0x30ff40  (268 bytes)  from c_pl_change.cpp
// Leaves the character-change screen: starts (or reuses) the 30-frame
// cross fade, sets the main-character flag when the main character is
// the active one, and clears the change-mode flags.

enum SCREFC_ID { SCREFC_CROSS_FADE_ID = 20 };

struct SCREFC_HDR;

struct SCREFC_CROSS_FADE {
    unsigned char _pad_0[0x10];
    int mTime;    // +0x10
    unsigned char _pad_14[0x1c - 0x14];
    int mMode;    // +0x1c
};

class classSCREFC {
public:
    SCREFC_CROSS_FADE *get_effect(SCREFC_ID id, SCREFC_HDR *pHdr);
    SCREFC_CROSS_FADE *create(SCREFC_ID id, bool flag);
};

class classPL_CHANGE {
public:
    void exit(void);
};

extern classSCREFC DAT_00547280;
extern unsigned short DAT_004be338;
extern unsigned char DAT_005528c1;
extern unsigned char DAT_004ea14b;
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_00552240;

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

void classPL_CHANGE::exit(void)
{
    SCREFC_CROSS_FADE *pEfc;

    pEfc = DAT_00547280.get_effect(SCREFC_CROSS_FADE_ID, 0);
    if (!pEfc)
        pEfc = DAT_00547280.create(SCREFC_CROSS_FADE_ID, 1);
    if (pEfc) {
        pEfc->mTime = 30;
        pEfc->mMode = 1;
    }
    if (pl_item_lv() == 0) {
        if (DAT_004be338 == 6)
            DAT_005528c1 = 1;
        else
            DAT_005528c1 = 0;
    }
    DAT_004ea14b = 0;
    DAT_004ea16c &= ~0x100;
    DAT_00552240 |= 0x40000000;
}

#endif
