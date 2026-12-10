// Recovered from em23.cpp: em23_special_guard_wait at 0x3d6800, 396 bytes.
// big10 clean C

// em23_special_guard_wait at 0x3d6800, 396 bytes.
// State 0 enters the guard wait (attack state on, guard 49, motion 2780).
// State 1 turns toward the target; if an avoid is possible while the player
// attacks, it switches to the avoid step state. Otherwise it drops the
// guard when the motion ends or when the player stops attacking. The
// guard-wait bit of the condition word is kept set.

#ifndef RECOVERED_EM23_SPECIAL_GUARD_WAIT_CPP
#define RECOVERED_EM23_SPECIAL_GUARD_WAIT_CPP

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    unsigned char m9;
    char pad1[0x14 - 10];
    short m14;
    char pad2[0x24 - 0x16];
    unsigned char m24;
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_set(int frame, int blend);
    void frame_add_set(int frame, unsigned int add);
};

class classWORK {
public:
    char pad0[0x20];
    unsigned long mCondition;
};

class classEMNPC_CORE {
public:
    char pad0[0x20];
    unsigned long mCondition;
    char pad1[0xb2 - 0x28];
    short mB2;
    char pad2[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad3[0x4c9 - 0x220];
    unsigned char mGuard_flag;
    char pad4[0x738 - 0x4ca];
    unsigned char mRno[4];
};

class classWORK_MAN {
public:
    classWORK *get_pl_work_adr(int no, void *p);
};

extern GAME_STATE *DAT_004b1fe4 __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void Dir_move(short *, short, short);
int em23_avoid_check(classEMNPC_CORE *pEm);

void em23_special_guard_wait(classEMNPC_CORE *pEm)
{
    classWORK *pPl;

    pPl = DAT_004e69e0.get_pl_work_adr(0, 0);
    switch (pEm->mRno[3]) {
    case 0:
        pEm->mRno[3]++;
        DAT_004b1fe4->m8 = 1;
        pEm->mGuard_flag = 49;
        com_wep_ex_motion_set(pEm, 4, 189);
        pEm->mpMotion->frame_set(2780, 64);
        pEm->mpMotion->frame_add_set(DAT_004b1fe4->m24 ? 384 : 256, 0);
        break;
    case 1:
        Dir_move(&pEm->mB2, DAT_004b1fe4->m14, 48);
        if (em23_avoid_check(pEm) && (pPl->mCondition & 0x400000000)) {
            DAT_004b1fe4->m9 = 51;
            *(int *)pEm->mRno = 0x10302;
            pEm->mGuard_flag = 0;
            return;
        }
        if (pEm->mpMotion->v1(0) != 0) {
            DAT_004b1fe4->m8 = 0;
            pEm->mGuard_flag = 0;
        }
        if (!(pPl->mCondition & 0x80000000) && !(pPl->mCondition & 0x40000000)) {
            DAT_004b1fe4->m8 = 0;
            pEm->mGuard_flag = 0;
        }
        break;
    }
    pEm->mCondition |= 0x20000000;
}

#endif
