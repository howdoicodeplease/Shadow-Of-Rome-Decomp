// Recovered from em22.cpp: em22_damage_com_damage at 0x354f70, 564 bytes.
// em22 damage com damage: random guard on hit, damage move, quit

#ifndef RECOVERED_EM22_DAMAGE_COM_DAMAGE_CPP
#define RECOVERED_EM22_DAMAGE_COM_DAMAGE_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int motion, unsigned int attr);
    void frame_add_set(int, unsigned int);
};

class classOBJ_MODEL;

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x02
    void throw_param_set(int, classOBJ_MODEL *);
};

struct EM22_FREE {
    unsigned char _pad_0[0xc];
    float mDist;                    // +0x0c
    unsigned char _pad_10[0x19 - 0x10];
    unsigned char m19;              // +0x19
    unsigned char _pad_1a[0x23 - 0x1a];
    unsigned char m23;              // +0x23
    unsigned char _pad_24[0x29 - 0x24];
    unsigned char m29;              // +0x29
    unsigned char _pad_2a[0x2c - 0x2a];
    unsigned char m2c;              // +0x2c
    unsigned char _pad_2d[0x35 - 0x2d];
    unsigned char m35;              // +0x35
    unsigned char m36;              // +0x36
    unsigned char m37;              // +0x37
    unsigned char m38;              // +0x38
    unsigned char m39;              // +0x39
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x382 - 0x220];
    short mLife;                    // +0x382
    unsigned char _pad_384[0x4c9 - 0x384];
    signed char mGuard_flag;        // +0x4c9
    unsigned char _pad_4ca[3];
    signed char mMuteki_flag;       // +0x4cd
    unsigned char _pad_4ce[0x514 - 0x4ce];
    classCHARACTER *mpTarget;       // +0x514
    unsigned char _pad_518[4];
    classWEAPON *mpWeapon[2];       // +0x51c
    unsigned char _pad_524[0x664 - 0x524];
    signed char m664;               // +0x664
    unsigned char _pad_665[0x66c - 0x665];
    signed char m66c;               // +0x66c
    unsigned char _pad_66d[0x739 - 0x66d];
    unsigned char mEmnpc_rno1;      // +0x739
    unsigned char _pad_73a[0x9a0 - 0x73a];
    EM22_FREE mFree;                // +0x9a0
    int com_damage_move();
};

class classEMNPC_CORE : public classCHARACTER {
public:
    void damage_quit(int);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

static inline void em22_battle_mode_set(classEMNPC_EX * pEm, int no, int flag = 0)
{
    EM22_FREE * pFree = &pEm->mFree;

    pEm->mRno2 = no;
    pEm->mRno3 = 0;
    pEm->mEmnpc_rno1 = 0;
    pEm->mGuard_flag = 0;
    pFree->m2c = 0;
    pFree->m35 = flag;
    if (pEm->mMuteki_flag < 0) {
        pEm->mMuteki_flag = 1;
    }
    if (pFree->m38) {
        pFree->m38--;
    }
    if (pFree->m39) {
        pFree->m39--;
    }
}

extern unsigned int DAT_004ec270;
extern unsigned char DAT_004b1610[] __attribute__((section(".sdata")));
extern "C" unsigned char em22_event_ck(classEMNPC_EX *);

#define RAND() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

void em22_damage_com_damage(classEMNPC_EX *pEm)
{
    EM22_FREE *pFree;
    classWEAPON *pWep;

    pFree = &pEm->mFree;
    switch (pEm->mRno3) {
    case 0:
        if (pEm->m66c) {
            pEm->m66c |= 0x80;
        }
        if (pFree->m29 && pEm->mLife > 0) {
            switch (pEm->m664) {
            case 0:
            case 1:
                if (RAND() % 100 < DAT_004b1610[pFree->m29]) {
                    pWep = pEm->mpWeapon[0];
                    if (pWep && pWep->mId != 188) {
                        pEm->mGuard_flag = 1;
                    } else if (pEm->mpWeapon[1]) {
                        pEm->mGuard_flag = 2;
                    } else {
                        pEm->mGuard_flag = 0;
                    }
                }
                break;
            }
        }
        pEm->mRno3++;
    case 1:
        if (pEm->com_damage_move()) {
            pEm->mpMotion->frame_add_set(0, 0);
            pEm->mMuteki_flag = 1;
            pEm->mGuard_flag = 0;
            pFree->m29 = 0;
            if (pEm->mLife > 0) {
                em22_event_ck(pEm);
                pEm->damage_quit(0);
                if (pEm->m66c == 2) {
                    em22_battle_mode_set(pEm, 23);
                    return;
                }
            } else {
                pEm->damage_quit(0);
                return;
            }
        }
        break;
    case 2:
        break;
    }
}

#endif
