// Recovered from emfa.cpp: emfa_damage_com_damage at 0x4006e0, 412 bytes.
// group1 clean C

#ifndef RECOVERED_EMFA_DAMAGE_COM_DAMAGE_CPP
#define RECOVERED_EMFA_DAMAGE_COM_DAMAGE_CPP

// Recovered from emfa.cpp: emfa_damage_com_damage at 0x4006e0, 412 bytes.
// Common damage for emfa. Step 0 marks the pending reaction (+0x66c bit 7)
// and, while emfa still has life and is in stance 0 or 1, may guard: the
// chance comes from a table indexed by its guard level (free +0x20). Then
// the damage motion runs; when it ends emfa recovers, and a type 2 reaction
// sends it straight to action 0x18.

class classMOTION_SPLINE {
public:
    void frame_add_set(int frame, unsigned int blend);
};

struct EMFA_FREE {
    unsigned char _pad_0[0x20];
    unsigned char mGuard_lv;            // +0x20
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x17];
    unsigned char mRno3;                // +0x17
    unsigned char _pad_18[0x21c - 0x18];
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
    unsigned char mAct_rno0;            // +0x738
    unsigned char mAct_rno1;            // +0x739
    unsigned char mAct_rno2;            // +0x73a
    unsigned char mAct_rno3;            // +0x73b
    unsigned char _pad_73c[0x9a0 - 0x73c];
    EMFA_FREE mFree;                    // +0x9a0
};

extern unsigned int DAT_004ec270;
extern unsigned char DAT_004b1b2c[] __attribute__((section(".sdata")));
extern "C" int guard_flag_get(classEMNPC_EX *);
extern "C" int com_damage_move(classEMNPC_EX *);
extern "C" void damage_quit(classEMNPC_EX *, int);

#define RAND_STEP() \
    (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

void emfa_damage_com_damage(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree = &pEm->mFree;

    switch (pEm->mRno3) {
    case 0:
        if (pEm->mReaction) {
            pEm->mReaction |= 0x80;
        }
        if (pFree->mGuard_lv && pEm->mLife > 0) {
            switch (pEm->mStance) {
            case 0:
            case 1:
                if (RAND_STEP() % 100 < DAT_004b1b2c[pFree->mGuard_lv]) {
                    pEm->mGuard_flag = guard_flag_get(pEm);
                }
                break;
            }
        }
        pEm->mRno3++;
    case 1:
        if (com_damage_move(pEm)) {
            pEm->mpMotion->frame_add_set(0, 0);
            pEm->mMuteki = 1;
            pEm->mGuard_flag = 0;
            pFree->mGuard_lv = 0;
            if (pEm->mLife >= 0) {
                damage_quit(pEm, 0);
                if (pEm->mReaction == 2) {
                    *((unsigned char *)pEm + 0x9b6) = 0;
                    pEm->mAct_rno0 = 0x18;
                    pEm->mAct_rno1 = 0;
                    pEm->mAct_rno2 = 0;
                    pEm->mAct_rno3 = 0;
                }
            } else {
                damage_quit(pEm, 0);
                return;
            }
        }
        break;
    case 2:
        break;
    }
}

#endif
