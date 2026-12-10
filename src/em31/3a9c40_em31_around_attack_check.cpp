// Recovered from em31.cpp: em31_around_attack_check at 0x3a9c40, 352 bytes.
// small thread: em31_around_attack_check

#ifndef RECOVERED_EM31_AROUND_ATTACK_CHECK_CPP
#define RECOVERED_EM31_AROUND_ATTACK_CHECK_CPP

// em31_around_attack_check  0x3a9c40  (352 bytes)  from em31.cpp
// em31 watching its target player: within 600 units with a clear line it
// queues think 35 (close attack); out of sight beyond 900 units with the
// line blocked it queues think 38.

class classWORK_MAN;
class classADJ_SCR_MAN;

class classPLAYER {
public:
    unsigned char _pad_0[0x30];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0x90 - 0x38];
    float mPos[4];                  // +0x90
};

class classWORK_MAN {
public:
    classPLAYER *get_pl_work_adr(int no, float (*pos)[4]);
};

struct GAME_STATE {
    unsigned char _pad_0[9];
    unsigned char m9;               // +0x9
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mRot_y;                   // +0xb2
    unsigned char _pad_b4[0x514 - 0xb4];
    classPLAYER *mpTarget;          // +0x514
    unsigned char _pad_518[0x738 - 0x518];
    int mEmnpc_rno;                 // +0x738 (rno0..rno3)
    int em_sight_check(float *pos, int rot, float *tgt, float range, int a, int b, int c, unsigned char d);
};

extern classWORK_MAN DAT_004e69e0;
extern classADJ_SCR_MAN DAT_004c8a60;
extern GAME_STATE *DAT_004b1f4c __attribute__((section(".sdata")));

float Vu0_distance(float *, float *);
int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, float (*)[4], float (*)[4]);

void em31_around_attack_check(classEMNPC_CORE *pEm)
{
    classPLAYER *pPl;
    float dist0;

    pPl = DAT_004e69e0.get_pl_work_adr(0, 0);
    if (pEm->mpTarget == pPl && !(pPl->mCondition2 & 8)) {
        dist0 = Vu0_distance(pEm->mPos, pPl->mPos);
        if (dist0 < 600.0f && (Adj_scr_line_check(&DAT_004c8a60, 1, pEm->mpTarget->mPos, pEm->mPos, 0, 0) & 1)) {
            DAT_004b1f4c->m9 = 35;
            pEm->mEmnpc_rno = 0x301;
            return;
        }
        if (!pEm->em_sight_check(pEm->mPos, pEm->mRot_y, pPl->mPos, 5000.0f, 256, 1024, 0, 0)
            && !(dist0 <= 900.0f)
            && !(Adj_scr_line_check(&DAT_004c8a60, 1, pPl->mPos, pEm->mPos, 0, 0) & 1)) {
            DAT_004b1f4c->m9 = 38;
            pEm->mEmnpc_rno = 0xb01;
            return;
        }
    }
}

#endif
