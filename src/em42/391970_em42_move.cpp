// Recovered from em42.cpp: em42_move at 0x391970, 372 bytes.
// jump table call, hit part loop

// em42_move at 0x391970, 372 bytes.

#ifndef RECOVERED_EM42_MOVE_CPP
#define RECOVERED_EM42_MOVE_CPP

class HIT_WORK {
public:
    unsigned char mFlag;                // +0x0
    unsigned char _pad_1[0x6f];
    unsigned long mAttr;                // +0x70
    unsigned char _pad_78[0xb0 - 0x78];
    unsigned long mAttr2;               // +0xb0
};

class classHIT {
public:
    unsigned char _pad_0[0xc];
    HIT_WORK *get_hit_work_adr(int);
};

class classLOCKON {
public:
    unsigned char _pad_0[0xc];
};

class classLOCKON_MAN {
public:
    void lockon_entry(classLOCKON *, unsigned char);
};

struct EM42_FREE {
    unsigned char _pad_0[0x22];
    unsigned char mHit_timer[5];        // +0x22
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x430];
    classHIT mHit;                      // +0x430
    classLOCKON mLockon;                // +0x43c
    unsigned char _pad_448[0x4cd - 0x448];
    signed char m4cd;                   // +0x4cd
    unsigned char _pad_4ce[0x51c - 0x4ce];
    void *m51c[16];                     // +0x51c
    unsigned char _pad_55c[0x638 - 0x55c];
    int m638;                           // +0x638
    unsigned char _pad_63c[0x738 - 0x63c];
    unsigned char m738;                 // +0x738
    unsigned char _pad_739[0x9a0 - 0x739];
    EM42_FREE mFree;                    // +0x9a0
    unsigned long guard_attr_get();
};

class classEMNPC_CORE : public classCHARACTER {
};

extern EM42_FREE *DAT_004b1f0c __attribute__((section(".sdata")));
extern unsigned char DAT_004b1780[5] __attribute__((section(".sdata")));
extern classLOCKON_MAN DAT_004e7080;
extern void (*em42_main_jmp_tbl[])(classEMNPC_CORE *);

void em42_think(classEMNPC_CORE *pEm);
void em42_lock_on_priolity_set(classEMNPC_CORE *pEm);

void em42_move(classEMNPC_CORE *pEm)
{
    int i;

    DAT_004b1f0c = &pEm->mFree;
    em42_think(pEm);
    em42_main_jmp_tbl[pEm->m738](pEm);
    em42_lock_on_priolity_set(pEm);
    DAT_004e7080.lockon_entry(&pEm->mLockon, 0);
    for (i = 0; i < 5; i++) {
        if (pEm->m638) {
            if (pEm->m4cd == 0) {
                pEm->mHit.get_hit_work_adr(i)->mFlag = 1;
                if (pEm->m51c[DAT_004b1780[i]]) {
                    pEm->mHit.get_hit_work_adr(i)->mAttr = pEm->guard_attr_get() | ((unsigned long)0xc200000 << 32);
                    pEm->mHit.get_hit_work_adr(i)->mAttr2 = (unsigned long)1 << 32;
                } else {
                    pEm->mHit.get_hit_work_adr(i)->mAttr = pEm->guard_attr_get() | ((unsigned long)0xc100000 << 32);
                    pEm->mHit.get_hit_work_adr(i)->mAttr2 = (unsigned long)3 << 32;
                }
            } else {
                DAT_004b1f0c->mHit_timer[i]--;
            }
        }
    }
}

#endif
