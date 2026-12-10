// Recovered from em42.cpp: em42_think at 0x38f0c0, 1316 bytes.
// fable2 clean C

// Recovered from em42.cpp: em42_think at 0x38f0c0, 1316 bytes.
// The elephant picks its next action: the calf (kind 1) only roars now and
// then; otherwise turn to the player, fetch a rock when far, throw a held
// rock, or draw an attack from the table for the current distance band.

#ifndef RECOVERED_EM42_THINK_CPP
#define RECOVERED_EM42_THINK_CPP

class classWORK_MAN;

class classPLAYER {
public:
    unsigned char _pad_0[0x30];
    unsigned long mCondition2;          // +0x30
    unsigned char _pad_38[0x90 - 0x38];
    float mPos[4];                      // +0x90
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[2];
    unsigned char mId;                  // +0x02
    unsigned char _pad_3[1];
    unsigned char mKind;                // +0x04
    unsigned char _pad_5[0x90 - 5];
    float mPos[4];                      // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mRot_y;                       // +0xb2
    unsigned char _pad_b4[0x738 - 0xb4];
    unsigned int mEmnpc_rno;            // +0x738
};

struct EM42_WORK {
    unsigned int mRno_old;              // +0x00
    unsigned char _pad_4[4];
    unsigned char m8;                   // +0x08
    unsigned char mThink_no;            // +0x09
    unsigned char _pad_a[0x10 - 0xa];
    float mDist;                        // +0x10
    short mDir;                         // +0x14
    short mDir_diff;                    // +0x16
    unsigned char _pad_18[0x2a - 0x18];
    unsigned char m2a;                  // +0x2a
    unsigned char _pad_2b;
    short mRock_timer;                  // +0x2c
    unsigned char _pad_2e[0x34 - 0x2e];
    short mTimer34;                     // +0x34
};

extern EM42_WORK *DAT_004b1f0c __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;
extern unsigned char DAT_0047e460[32];
extern unsigned char DAT_0047e480[32];
extern unsigned char DAT_0047e4a0[32];
extern unsigned char DAT_0047e4c0[32];

extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 =     ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" classPLAYER *get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" int pos_location_info_calc(classEMNPC_CORE *, float *, float *, short *, short *);
extern "C" int em42_turn_check(classEMNPC_CORE *);
extern "C" int em42_search_rock(classEMNPC_CORE *);
extern "C" short Dir_get(float, float, float, float);
extern "C" short Dir_ck(short, short, short);

void em42_think(classEMNPC_CORE *pEm)
{
    classPLAYER *pPl;
    int dir;
    int result1;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    if (DAT_004b1f0c->mRock_timer) {
        DAT_004b1f0c->mRock_timer--;
    }
    if (DAT_004b1f0c->mTimer34) {
        DAT_004b1f0c->mTimer34--;
    }
    DAT_004b1f0c->mRno_old = pEm->mEmnpc_rno;
    pos_location_info_calc(pEm, pPl->mPos, &DAT_004b1f0c->mDist, &DAT_004b1f0c->mDir, &DAT_004b1f0c->mDir_diff);
    if (DAT_004b1f0c->m8) {
        return;
    }
    if (pEm->mId == 77 && pEm->mKind == 1) {
        switch (RAND_STEP() & 7) {
        case 0:
            DAT_004b1f0c->mThink_no = 50;
            pEm->mEmnpc_rno = 514;
            break;
        default:
            DAT_004b1f0c->mThink_no = 0;
            pEm->mEmnpc_rno = 0;
            break;
        }
        return;
    }
    if (!DAT_004b1f0c->m2a) {
        if (em42_turn_check(pEm)) {
            return;
        }
        if (!(DAT_004b1f0c->mDist < 1000.0f) && !DAT_004b1f0c->mRock_timer && em42_search_rock(pEm)) {
            DAT_004b1f0c->mThink_no = 49;
            pEm->mEmnpc_rno = 258;
            return;
        }
    } else {
        dir = Dir_get(pEm->mPos[0], pEm->mPos[2], pPl->mPos[0], pPl->mPos[2]);
        DAT_004b1f0c->mThink_no = 41;
        result1 = Dir_ck(pEm->mRot_y, dir, 384);
        pEm->mEmnpc_rno = ((result1 < 0 ? 0 : result1 > 0 ? 2 : 1) << 16) + 0x901;
        return;
    }
    if (DAT_004b1f0c->mDist < 500.0f) {
        DAT_004b1f0c->mThink_no = DAT_0047e460[RAND_STEP() & 0x1f];
    } else if (DAT_004b1f0c->mDist < 730.0f) {
        DAT_004b1f0c->mThink_no = DAT_0047e480[RAND_STEP() & 0x1f];
    } else if (DAT_004b1f0c->mDist < 1000.0f) {
        DAT_004b1f0c->mThink_no = DAT_0047e4a0[RAND_STEP() & 0x1f];
    } else {
        DAT_004b1f0c->mThink_no = DAT_0047e4c0[RAND_STEP() & 0x1f];
    }
    if (pEm->mId == 77 && DAT_004b1f0c->mThink_no == 36 && (pPl->mCondition2 & 8)) {
        switch (RAND_STEP() & 3) {
        case 0:
            DAT_004b1f0c->mThink_no = 0;
            break;
        case 1:
            DAT_004b1f0c->mThink_no = 0;
            break;
        case 2:
            DAT_004b1f0c->mThink_no = 16;
            break;
        case 3:
            DAT_004b1f0c->mThink_no = 17;
            break;
        }
    }
    switch (DAT_004b1f0c->mThink_no) {
    case 0:
        pEm->mEmnpc_rno = 0;
        break;
    case 16:
        pEm->mEmnpc_rno = 0x200;
        break;
    case 17:
        pEm->mEmnpc_rno = 0x10200;
        break;
    case 32:
        pEm->mEmnpc_rno = 1;
        break;
    case 33:
        pEm->mEmnpc_rno = 0x101;
        break;
    case 34:
        pEm->mEmnpc_rno = 0x201;
        break;
    case 35:
        pEm->mEmnpc_rno = 0x10201;
        break;
    case 36:
        pEm->mEmnpc_rno = 0x301;
        break;
    case 39:
        pEm->mEmnpc_rno = 0x801;
        break;
    }
}

#endif
