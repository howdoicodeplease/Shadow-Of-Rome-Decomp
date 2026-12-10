// Recovered from em31.cpp: em31_damage_com_damage at 0x3a2fc0, 544 bytes.
// big10 clean C

// em31_damage_com_damage at 0x3a2fc0, 544 bytes.
// Common damage for em31. Step 0, when not already guarding, with life
// left and a guard level set, may guard in stance 0 or 1 (guard 33 while
// holding a weapon, else 16): always from guard level 4 up, otherwise by
// the chance in the guard table. Step 1 marks the pending reaction and runs
// the damage motion. When it ends em31 recovers; a type 2 reaction sends it
// to action 2/8, otherwise an unarmed em31 with a guard level goes to
// action 2/0 with a short invincibility. With no life left it stays
// invincible.

#ifndef RECOVERED_EM31_DAMAGE_COM_DAMAGE_CPP
#define RECOVERED_EM31_DAMAGE_COM_DAMAGE_CPP

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    unsigned char m9;
    char pad1[0x4c - 10];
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
    unsigned char _pad_384[0x4c8 - 0x384];
    signed char mGuard_now;             // +0x4c8
    signed char mGuard_flag;            // +0x4c9
    unsigned char _pad_4ca[0x4cd - 0x4ca];
    signed char mMuteki;                // +0x4cd
    unsigned char _pad_4ce[0x51c - 0x4ce];
    void *mpWeapon;                     // +0x51c
    unsigned char _pad_520[0x664 - 0x520];
    signed char mStance;                // +0x664
    unsigned char _pad_665[0x66c - 0x665];
    signed char mReaction;              // +0x66c
    unsigned char _pad_66d[0x738 - 0x66d];
    unsigned char mAct_rno[4];          // +0x738
    void damage_quit(int);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

extern GAME_STATE *DAT_004b1f4c __attribute__((section(".sdata")));
extern unsigned int DAT_004ec270;
extern unsigned char DAT_004b1818[] __attribute__((section(".sdata")));

#define RAND_STEP() \
    (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

void em31_damage_com_damage(classEMNPC_EX *pEm)
{
    unsigned char lv;

    switch (pEm->mAct_rno[1]) {
    case 0:
        pEm->mAct_rno[1]++;
        if (pEm->mGuard_now == 0) {
            lv = DAT_004b1f4c->mGuard_lv;
            if (lv && pEm->mLife >= 0) {
                if (RAND_STEP() % 100 < DAT_004b1818[lv] || lv > 3) {
                    switch (pEm->mStance) {
                    case 0:
                    case 1:
                        if (pEm->mpWeapon) {
                            pEm->mGuard_flag = 33;
                        } else {
                            pEm->mGuard_flag = 16;
                        }
                        break;
                    }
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
                    DAT_004b1f4c->m9 = 56;
                    *(int *)pEm->mAct_rno = 0x802;
                    DAT_004b1f4c->m8 = 1;
                    return;
                }
                if (pEm->mpWeapon == 0 && DAT_004b1f4c->mGuard_lv) {
                    switch (pEm->mStance) {
                    case 0:
                    case 1:
                        DAT_004b1f4c->m9 = 48;
                        *(int *)pEm->mAct_rno = 2;
                        pEm->mMuteki = 20;
                        break;
                    }
                }
            } else {
                pEm->damage_quit(0);
            }
        }
        if (pEm->mLife < 0) {
            pEm->mMuteki = -1;
        }
        break;
    }
}

#endif
