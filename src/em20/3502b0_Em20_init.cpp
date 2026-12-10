// Recovered from em20.cpp: Em20_init at 0x3502b0, 320 bytes.
// small thread: Em20_init

#ifndef RECOVERED_EM20_INIT_CPP
#define RECOVERED_EM20_INIT_CPP

// Em20_init  0x3502b0  (320 bytes)  from em20.cpp
// Enemy 20 setup on top of the em00 base: roll its life from one of two
// 16-entry tables (table 2 in battle mode 3), install its damage and
// death handlers, and show the HP bar.

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x666];
    short mAttack_interval; // +0x666
};

class classEMNPC_EX;

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x10];
    unsigned char mLife_set_flag;       // +0x10
    unsigned char _pad_11[0x380 - 0x11];
    short mLife_max;                    // +0x380
    short mLife;                        // +0x382
    unsigned char _pad_384[0x6a0 - 0x384];
    void (*mpDie_func_adr)(classEMNPC_EX *); // +0x6a0
    unsigned char _pad_6a4[0x6c8 - 0x6a4];
    void (*mpDamage_set_func_adr)(classEMNPC_EX *, int); // +0x6c8
    unsigned char _pad_6cc[0x710 - 0x6cc];
    unsigned int mCtrl_attr;            // +0x710
    unsigned int mCtrl_attr2;           // +0x714
    unsigned char _pad_718[0x72d - 0x718];
    signed char mCounter_guard_trg_count; // +0x72d
    unsigned char _pad_72e[0x75e - 0x72e];
    signed char m75e;                   // +0x75e
    unsigned char _pad_75f[0xa00 - 0x75f];
    classEM_CONTROLLER *mpCtrl;         // +0xa00
};

class classEMNPC_EX : public classEMNPC_CORE {
};

extern short DAT_0043b140[16];
extern short DAT_0043b120[16];
extern unsigned char DAT_004be304;
extern int DAT_004ec270;

void Em00_init(classEMNPC_CORE *);
void Hp_bar_init(unsigned char);
void em20_damage_set(classEMNPC_EX *, int);
void em20_die(classEMNPC_EX *);

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

void Em20_init(classEMNPC_CORE *pEm)
{
    classEMNPC_EX *pEm20;
    classEM_CONTROLLER *pCtrl;

    Em00_init(pEm);
    pEm20 = (classEMNPC_EX *)pEm;
    if (pEm20->mLife_set_flag) {
        if (DAT_004be304 == 3)
            pEm20->mLife_max = pEm20->mLife = DAT_0043b140[RAND_STEP() & 15];
        else
            pEm20->mLife_max = pEm20->mLife = DAT_0043b120[RAND_STEP() & 15];
    }
    pEm20->mCounter_guard_trg_count = 4;
    pEm20->mpDamage_set_func_adr = em20_damage_set;
    pEm20->mpDie_func_adr = em20_die;
    pEm20->mCtrl_attr &= 0xffe7ffff;
    pEm20->mCtrl_attr2 |= 1;
    pCtrl = pEm20->mpCtrl;
    if (pCtrl)
        pCtrl->mAttack_interval = 64;
    pEm20->m75e = -1;
    Hp_bar_init(1);
}

#endif
