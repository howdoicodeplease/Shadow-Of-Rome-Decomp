// Recovered from emf2.cpp: emf2_special_get_up at 0x37f880, 1420 bytes.
// fable2 clean C

// Recovered from emf2.cpp: emf2_special_get_up at 0x37f880, 1420 bytes.
// emf2 get-up after a special damage: picks the get-up motion by damage
// type and player state, turns to the player and chains into an avoid,
// counter or guard state.

#ifndef RECOVERED_EMF2_SPECIAL_GET_UP_CPP
#define RECOVERED_EMF2_SPECIAL_GET_UP_CPP

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    unsigned char m9;
    char padA[0xc - 0xa];
    unsigned char mC;
    char padD[0x10 - 0xd];
    float m10;
    short m14;
    short m16;
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(int frame, int blend);
    void frame_add_set(int, unsigned int);
    unsigned int frame_no_get(unsigned int);
};

struct PL_WORK {
    char pad0[0x20];
    unsigned long mCondition;
};

class classEMNPC_CORE {
public:
    char pad0[0x20];
    unsigned long mCondition;
    char pad28[0xb2 - 0x28];
    short mB2;
    char pad1[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad2[0x4cd - 0x220];
    signed char mMuteki_flag;
    char pad3[0x665 - 0x4ce];
    signed char mCom_damage_type;
    char pad4[0x738 - 0x666];
    unsigned char m738;
    unsigned char m739;
    unsigned char m73a;
    unsigned char m73b;
};

extern GAME_STATE *DAT_004b1ee8 __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern unsigned int DAT_004ec270;

#define RAND_STEP() \
    (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)
#define RNO_SET(p, v) (*(unsigned int *)&(p)->m738 = (v))

extern "C" PL_WORK *get_pl_work_adr(void *, int, void *);
extern "C" int Dir_move(short *, short, short);
extern "C" short Dir_ck(short, short, short);
int emf2_avoid_check(classEMNPC_CORE *);

static inline void emf2_avoid_set(classEMNPC_CORE *pEm, PL_WORK *pPl)
{
    if (pPl->mCondition & 0x400000000UL) {
        if (DAT_004b1ee8->mC == 0) {
            DAT_004b1ee8->m9 = 40;
            RNO_SET(pEm, 0x1001);
        }
        else {
            DAT_004b1ee8->m9 = 41;
            RNO_SET(pEm, 0x1101);
        }
    }
    else {
        DAT_004b1ee8->m9 = 52;
        RNO_SET(pEm, 0x402);
    }
}

void emf2_special_get_up(classEMNPC_CORE *pEm)
{
    PL_WORK *pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);

    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        pEm->mMuteki_flag = 70;
        if (pEm->mCom_damage_type == 0) {
            if (pPl->mCondition & 0x200000000UL) {
                pEm->m73b = 2;
                if (RAND_STEP() & 1) {
                    pEm->mpMotion->set(2683, 64);
                }
                else {
                    pEm->mpMotion->set(2684, 64);
                }
                pEm->mpMotion->frame_add_set(320, 0);
            }
            else {
                pEm->mpMotion->set(2682, 64);
            }
        }
        else {
            if (pPl->mCondition & 0x200000000UL) {
                pEm->m73b = 2;
                if (RAND_STEP() & 1) {
                    pEm->mpMotion->set(2681, 64);
                }
                else {
                    pEm->mpMotion->set(2680, 64);
                }
                pEm->mpMotion->frame_add_set(320, 0);
            }
            else {
                pEm->mpMotion->set(2679, 64);
            }
        }
        break;
    case 1:
        if (pEm->mpMotion->frame_no_get(0) > 25) {
            Dir_move(&pEm->mB2, DAT_004b1ee8->m14, 64);
        }
        if (pEm->mpMotion->end_check(0)) {
            if (pEm->mCom_damage_type == 0) {
                if (DAT_004b1ee8->m10 < 500.0f
                    && (pPl->mCondition & 0x40000000)
                    && !(pPl->mCondition & 0x200000000UL)) {
                    DAT_004b1ee8->m9 = 45;
                    RNO_SET(pEm, 0x102);
                    break;
                }
                pEm->m73b = 3;
                pEm->mMuteki_flag = 1;
                pEm->mpMotion->set(2685, 64);
                if (emf2_avoid_check(pEm)) {
                    emf2_avoid_set(pEm, pPl);
                    return;
                }
            }
            else {
                if (Dir_ck((pEm->mB2 + 2048) & 0xfff, DAT_004b1ee8->m14, 1024)) {
                    DAT_004b1ee8->m9 = 52;
                    RNO_SET(pEm, 0x402);
                }
                else {
                    DAT_004b1ee8->m9 = 44;
                    RNO_SET(pEm, 0x1401);
                }
            }
        }
        break;
    case 2:
        pEm->mMuteki_flag = 1;
        if (pEm->mpMotion->frame_no_get(0) > 50) {
            Dir_move(&pEm->mB2, DAT_004b1ee8->m14, 64);
        }
        if (pEm->mpMotion->end_check(0)) {
            pEm->m73b++;
            pEm->mMuteki_flag = 1;
            pEm->mpMotion->set(2685, 64);
            if (emf2_avoid_check(pEm)) {
                emf2_avoid_set(pEm, pPl);
                return;
            }
        }
        break;
    case 3:
        Dir_move(&pEm->mB2, DAT_004b1ee8->m14, 64);
        if (emf2_avoid_check(pEm)) {
            emf2_avoid_set(pEm, pPl);
            return;
        }
        if (pEm->mpMotion->end_check(0)) {
            DAT_004b1ee8->m8 = 0;
        }
        break;
    }
}

#endif
