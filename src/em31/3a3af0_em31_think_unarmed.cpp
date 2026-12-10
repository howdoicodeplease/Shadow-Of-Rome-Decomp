// Recovered from em31.cpp: em31_think_unarmed at 0x3a3af0, 900 bytes.
// small clean C

// em31_think_unarmed at 0x3a3af0, 900 bytes.
// em31 without a weapon.  When the partner is busy picking one up it
// either waits, walks up to a target it cannot see, or takes a random
// near, middle or far action; otherwise it goes for a weapon it found or
// picks one up from the ground.  A pending pair attack 7 is then started.

#ifndef RECOVERED_EM31_THINK_UNARMED_CPP
#define RECOVERED_EM31_THINK_UNARMED_CPP

struct EM31_FREE {
    char pad0[14];
    unsigned char m0e;              // +0xe
    char pad1[0x4e - 0xf];
    unsigned char m4e;              // +0x4e
};

class classEMNPC_CORE;

struct GAME_STATE {
    int mRno_save;                  // +0x0
    char pad0[8 - 4];
    unsigned char m8;
    unsigned char m9;
    unsigned char mIn_area;         // +0xa
    unsigned char mTgt_in_area;     // +0xb
    unsigned char m12;
    unsigned char m13;
    unsigned char m0e;
    char pad1[0x10 - 0xf];
    float mTgt_dist;                // +0x10
    char pad2[0x1c - 0x14];
    classEMNPC_CORE *mpPartner;     // +0x1c
    char pad3[0x4a - 0x20];
    unsigned short m4a;             // +0x4a
    char pad4[0x4e - 0x4c];
    unsigned char m4e;              // +0x4e
    unsigned char m4f;              // +0x4f
    unsigned char m50;              // +0x50
};

class classEMNPC_CORE {
public:
    char pad0[0x90];
    float mPos[4];                  // +0x90
    char pad2[0xb2 - 0xa0];
    short mB2;
    char pad5[0x514 - 0xb4];
    classEMNPC_CORE *mpTarget;      // +0x514
    char pad6[0x738 - 0x518];
    int mEmnpc_rno;                 // +0x738
    char pad7[0x9a0 - 0x73c];
    EM31_FREE mFree;                // +0x9a0
};

extern GAME_STATE *DAT_004b1f4c __attribute__((section(".sdata")));
extern unsigned int DAT_004ec270;
extern unsigned char DAT_004832b0[32];
extern unsigned char DAT_004832d0[32];
extern unsigned char DAT_004832f0[32];

#define RAND_STEP() \
    (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" int em31_search_weapon(classEMNPC_CORE *);
extern "C" int Obstruct_check(classEMNPC_CORE *, float *, float *, unsigned int);
extern "C" int em_sight_check(classEMNPC_CORE *, float *, int, float *, float, int, int, int, unsigned char);

void em31_think_unarmed(classEMNPC_CORE *pEm)
{
    EM31_FREE *pBfw = &DAT_004b1f4c->mpPartner->mFree;
    int found = em31_search_weapon(pEm);

    if (DAT_004b1f4c->mpPartner->mFree.m4e) {
        if (DAT_004b1f4c->m4f) {
            DAT_004b1f4c->m9 = 54;
            return;
        }
        if (pEm->mpTarget && !Obstruct_check(pEm, pEm->mpTarget->mPos, pEm->mPos, 7) &&
            !em_sight_check(pEm, pEm->mPos, pEm->mB2, pEm->mpTarget->mPos, 5000.0f, 1024, 1024, 0, 0)) {
            DAT_004b1f4c->m9 = 1;
            pEm->mEmnpc_rno = 0x100;
            return;
        }
        if (DAT_004b1f4c->mTgt_dist < 300.0f) {
            DAT_004b1f4c->m9 = DAT_004832b0[RAND_STEP() & 0x1f];
        } else if (DAT_004b1f4c->mTgt_dist < 600.0f) {
            DAT_004b1f4c->m9 = DAT_004832d0[RAND_STEP() & 0x1f];
        } else {
            DAT_004b1f4c->m9 = DAT_004832f0[RAND_STEP() & 0x1f];
        }
    } else {
        if (found) {
            DAT_004b1f4c->m9 = 55;
            return;
        }
        if (DAT_004b1f4c->m4a != 0 || DAT_004b1f4c->m50 >= 3) {
            if (DAT_004b1f4c->mTgt_dist < 300.0f) {
                DAT_004b1f4c->m9 = DAT_004832b0[RAND_STEP() & 0x1f];
            } else if (DAT_004b1f4c->mTgt_dist < 600.0f) {
                DAT_004b1f4c->m9 = DAT_004832d0[RAND_STEP() & 0x1f];
            } else {
                DAT_004b1f4c->m9 = DAT_004832f0[RAND_STEP() & 0x1f];
            }
        } else {
            DAT_004b1f4c->m4e = 1;
            DAT_004b1f4c->m9 = 53;
            return;
        }
    }
    switch (DAT_004b1f4c->m12) {
    case 7:
        if (DAT_004b1f4c->mIn_area == 1) {
            DAT_004b1f4c->m9 = 52;
            pBfw->m0e = 0;
            DAT_004b1f4c->m0e = 0;
        }
        break;
    case 0:
        DAT_004b1f4c->m13 = 0;
        break;
    }
}

#endif
