// Recovered from em31.cpp: em31_die at 0x3a2a40, 496 bytes.
// em23_die shape with weapon drop and random death motion

#ifndef RECOVERED_EM31_DIE_CPP
#define RECOVERED_EM31_DIE_CPP

// em31_die  0x3a2a40  (496 bytes)  from em31.cpp
// Same shape as em23_die (0x3d35d0). State 0 either bails to state 1 when
// the condition bit 3 is set or plays SE 0x100090f once and a random one of
// three death motions; both paths drop the held weapon (status 4). State 1
// queues the kill and the dead-blood effect, then falls into state 2, which
// keeps bit 0 of the 0x730 byte set.

class classMOTION {
public:
    virtual void v0();
    virtual int v1(int);
    virtual void v4(int, int);
};

class classWEAPON {
public:
    void status_set(int status);
};

class classEMNPC_EX {
public:
    char pad0[1];
    unsigned char mGroup;
    unsigned char mId;
    char pad1[0x16 - 3];
    unsigned char m16;
    unsigned char m17;
    char pad2[0x30 - 0x18];
    unsigned long mCondition2;
    unsigned long mCondition2_old;
    char pad3[0x21c - 0x40];
    classMOTION *m21c;
    char pad4[0x3a6 - 0x220];
    short m3a6;
    char pad5[0x4cd - 0x3a8];
    signed char m4cd;
    char pad6[0x51c - 0x4ce];
    classWEAPON *mpWeapon;
    char pad7[0x730 - 0x520];
    signed char m730;
};

extern "C" void se_call_setid_com__FUiUiUcUcPfUiScUc(unsigned int, unsigned int,
                                                    unsigned char, unsigned char,
                                                    float *, unsigned int,
                                                    signed char, unsigned char);
extern "C" void kill_set__14classENEMY_MANFP15classEMNPC_CORE(void *, void *);
extern "C" void Set_SOR_Dead_blood__FP14classCHARACTERUc(void *, unsigned char);
extern char DAT_004e7ce0;
extern unsigned int DAT_004ec270;

#define RAND() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

static inline void weapon_drop(classEMNPC_EX *p)
{
    if (p->mpWeapon != 0) {
        p->mpWeapon->status_set(4);
        p->mpWeapon = 0;
    }
}

void em31_die(classEMNPC_EX *p)
{
    p->mCondition2 |= 4UL << 32;
    switch (p->m16) {
    case 0:
        switch (p->m17) {
        case 0:
            if (((p->mCondition2 | p->mCondition2_old) & 8) != 0) {
                p->m16 = p->m16 + 1;
                p->m4cd = -1;
                weapon_drop(p);
                break;
            }
            p->m4cd = -1;
            if ((p->m3a6 & 0x8000) == 0) {
                se_call_setid_com__FUiUiUcUcPfUiScUc(
                    (0x100 << 16) | 0x90f, (unsigned int)p, p->mGroup, p->mId,
                    (float *)((char *)p + 0x90), 0, 0, 0);
                p->m3a6 |= 0x8000;
            }
            p->m21c->v4(((RAND() % 3) << 28) | 0xa76, 0x40040);
            p->m17 = p->m17 + 1;
            weapon_drop(p);
            break;
        case 1:
            if (p->m21c->v1(0) != 0) {
                p->m16 = 1;
            }
            break;
        }
        break;
    case 1:
        p->m16 = 2;
        p->m4cd = -1;
        kill_set__14classENEMY_MANFP15classEMNPC_CORE(&DAT_004e7ce0, p);
        Set_SOR_Dead_blood__FP14classCHARACTERUc(p, 0);
    case 2:
        p->m730 |= 1;
        break;
    }
}

#endif
