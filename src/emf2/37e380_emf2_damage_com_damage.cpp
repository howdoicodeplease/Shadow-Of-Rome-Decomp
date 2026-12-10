// Recovered from emf2.cpp: emf2_damage_com_damage at 0x37e380, 392 bytes.
// big10 clean C

// emf2_damage_com_damage at 0x37e380, 392 bytes.
// Common damage for emf2. Step 0, while it still has life and a guard
// level is set, may enter guard 49 in stance 0 or 1: always from guard
// level 4 up, otherwise by the chance in the guard table. Step 1 marks the
// pending reaction (bit 7) and runs the damage motion; when it ends emf2
// recovers, and a type 2 reaction sends it to action 2/5.

#ifndef RECOVERED_EMF2_DAMAGE_COM_DAMAGE_CPP
#define RECOVERED_EMF2_DAMAGE_COM_DAMAGE_CPP

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    unsigned char m9;
    char pad1[0x1c - 10];
    unsigned char mGuard_lv;
};

class classMOTION_SPLINE {
public:
    void frame_add_set(int frame, unsigned int blend);
};

class classCHARACTER {
public:
    int com_damage_move(void);
};

class classEMNPC_CORE : public classCHARACTER {
public:
    unsigned char _pad_0[0x21c];
    classMOTION_SPLINE *mpMotion;       // +0x21c
    unsigned char _pad_220[0x382 - 0x220];
    short mLife;                        // +0x382
    unsigned char _pad_384[0x4c9 - 0x384];
    signed char mGuard_flag;            // +0x4c9
    unsigned char _pad_4ca[0x4cd - 0x4ca];
    signed char mMuteki;                // +0x4cd
    unsigned char _pad_4ce[0x664 - 0x4ce];
    signed char mStance;                // +0x664
    unsigned char _pad_665[0x66c - 0x665];
    signed char mReaction;              // +0x66c
    unsigned char _pad_66d[0x738 - 0x66d];
    unsigned char mAct_rno[4];          // +0x738
    void damage_quit(int);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

extern GAME_STATE *DAT_004b1ee8 __attribute__((section(".sdata")));
extern unsigned int DAT_004ec270;
extern unsigned char DAT_004b16a8[] __attribute__((section(".sdata")));

#define RAND_STEP() \
    (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

void emf2_damage_com_damage(classEMNPC_EX *pEm)
{
    unsigned char lv;

    switch (pEm->mAct_rno[1]) {
    case 0:
        pEm->mAct_rno[1]++;
        lv = DAT_004b1ee8->mGuard_lv;
        if (lv && pEm->mLife >= 0) {
            if (RAND_STEP() % 100 < DAT_004b16a8[lv] || lv >= 4) {
                switch (pEm->mStance) {
                case 0:
                case 1:
                    pEm->mGuard_flag = 49;
                    break;
                }
            }
        }
    case 1:
        if (pEm->mReaction) {
            pEm->mReaction |= 0x80;
        }
        if (pEm->com_damage_move()) {
            pEm->mpMotion->frame_add_set(0, 0);
            pEm->mMuteki = 1;
            pEm->mGuard_flag = 0;
            if (pEm->mLife >= 0) {
                pEm->damage_quit(0);
                if (pEm->mReaction == 2) {
                    DAT_004b1ee8->m9 = 49;
                    *(int *)pEm->mAct_rno = 0x502;
                    DAT_004b1ee8->m8 = 1;
                }
            } else {
                pEm->damage_quit(0);
            }
        }
        break;
    }
}

#endif
