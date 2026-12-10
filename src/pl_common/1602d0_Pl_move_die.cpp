// Recovered from pl_common.cpp: Pl_move_die at 0x1602d0, 1216 bytes.
// fable2 clean C

// Recovered from pl_common.cpp: Pl_move_die at 0x1602d0, 1216 bytes.
// Death of the player: pick the death motion, drop the carried weapon, wait,
// then request the scene change that fits the game mode (ranking screen for
// the bonus game, retry or game over otherwise).

#ifndef RECOVERED_PL_MOVE_DIE_CPP
#define RECOVERED_PL_MOVE_DIE_CPP

class classWEAPON;
class classAUDIENCE;

class classMOTION_BASE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

class classPLAYER {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;                   // +0x016
    unsigned char mRno3;                   // +0x017
    unsigned char _pad_18[8];
    unsigned long mCondition;              // +0x020
    unsigned char _pad_28[8];
    unsigned long m30;                     // +0x030
    unsigned char _pad_38[0x90 - 0x38];
    float mPos[4];                         // +0x090
    unsigned char _pad_a0[0x21c - 0xa0];
    classMOTION_BASE * mpMotion;           // +0x21c
    unsigned char _pad_220[0x270 - 0x220];
    short mTimer0;                         // +0x270
    unsigned char _pad_272[0x3a6 - 0x272];
    short m3a6;                            // +0x3a6
    unsigned char _pad_3a8[0x448 - 0x3a8];
    unsigned long mDamage_flag;            // +0x448
    unsigned char _pad_450[0x4ca - 0x450];
    signed char mCarry_flag;               // +0x4ca
    unsigned char _pad_4cb[2];
    signed char mMuteki_flag;              // +0x4cd
    unsigned char _pad_4ce[0x51c - 0x4ce];
    classWEAPON * mpWeapon[2];             // +0x51c
    unsigned char _pad_524[0x665 - 0x524];
    signed char m665;                      // +0x665
};

extern unsigned int DAT_005233a4;
extern int DAT_004ea16c;
extern unsigned char DAT_004be318;
extern unsigned short DAT_004be2e8;
extern int DAT_004be31c;
extern classAUDIENCE DAT_004fe920;
extern unsigned char DAT_00552656;
extern unsigned char DAT_004ea135;
extern unsigned char DAT_004ea136;
extern unsigned char DAT_004ea137;
extern short DAT_004ea138;
extern int DAT_00552660;
extern int DAT_00552664;
extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be2f9;
extern unsigned char DAT_004be2fa;
extern unsigned short DAT_004be338;

extern "C" void se_call(unsigned int, classPLAYER *, float *, unsigned int, signed char, unsigned char);
extern "C" void frame_add_set(classMOTION_BASE *, int, int);
extern "C" void throw_param_set(classWEAPON *, int, int);
extern "C" unsigned char omake_rank_check(classAUDIENCE *, unsigned short, int);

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

static inline void pl_die_voice(classPLAYER *pPl)
{
    if (!(pPl->m3a6 & 0x8000)) {
        se_call(0x100050f, pPl, pPl->mPos, 0, 0, 0);
        pPl->m3a6 |= 0x8000;
    }
}

unsigned int Pl_move_die(classPLAYER *pPl)
{
    DAT_005233a4 = 0;
    switch (pPl->mRno2) {
    case 0:
        switch (pPl->mRno3) {
        case 0:
            pPl->mpMotion->set(2678, 0x40040);
            pl_die_voice(pPl);
            pPl->mTimer0 = 30;
            pPl->mRno2++;
            break;
        case 1:
            if (!(pPl->mCondition & 0x20000000000UL)) {
                pPl->mpMotion->set(2678, 0x40040);
            }
            else {
                pPl->mpMotion->set(2698, 0x40040);
            }
            pl_die_voice(pPl);
            pPl->mTimer0 = 30;
            pPl->mRno2++;
            break;
        case 2:
            if (!(pPl->mCondition & 0x20000000000UL)) {
                frame_add_set(pPl->mpMotion, 0, 0);
            }
            else if (pPl->m665 == 0) {
                pPl->mpMotion->set(0xfff0383, 0x40000);
            }
            else {
                pPl->mpMotion->set(0xfff0386, 0x40000);
            }
            pl_die_voice(pPl);
            if (!(pPl->mDamage_flag & 0xc0)) {
                pPl->mTimer0 = 90;
            }
            else {
                pPl->mTimer0 = 45;
            }
            pPl->mRno2 += 2;
            break;
        }
        if (pPl->mCarry_flag && pPl->mpWeapon[0]) {
            throw_param_set(pPl->mpWeapon[0], 3, 0);
        }
        pPl->mMuteki_flag = -1;
        break;
    case 1:
        if (pPl->mpMotion->end_check(0)) {
            pPl->mRno2++;
        }
        break;
    case 2:
        if (--pPl->mTimer0 == 0) {
            DAT_004ea16c |= 0x800;
            if (DAT_004be318 == 1) {
                DAT_00552656 = omake_rank_check(&DAT_004fe920, DAT_004be2e8, DAT_004be31c);
                DAT_004ea135 = 4;
                DAT_004ea138 = 7;
                DAT_004ea136 = 34;
                DAT_004ea137 = 255;
                DAT_00552660 = 0;
                DAT_00552664 = 0;
            }
            else if (DAT_004be318 == 2) {
                DAT_004be2fa = 1;
                DAT_004be2f8 = 13;
                DAT_004be2f9 = 3;
                DAT_004ea16c |= 0x800;
            }
            else if (DAT_004be318 == 4) {
                DAT_004be2fa = 1;
                DAT_004be2f8 = 13;
                DAT_004be2f9 = 5;
                DAT_004ea16c |= 0x800;
            }
            else {
                DAT_004be2f8 = 2;
                if (pl_item_lv() == 1) {
                    DAT_004be2f9 = 3;
                }
                else {
                    DAT_004be2f9 = 0;
                }
                DAT_004be2fa = 3;
            }
        }
        break;
    }
    pPl->m30 |= 0x400000000UL;
    return 0;
}

#endif
