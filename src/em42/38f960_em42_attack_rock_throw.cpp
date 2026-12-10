// Recovered from em42.cpp: em42_attack_rock_throw at 0x38f960, 1164 bytes.
// fable2 clean C

// Recovered from em42.cpp: em42_attack_rock_throw at 0x38f960, 1164 bytes.
// The elephant throws the rock it holds at the player: turn first when the
// player is behind or to the side, then throw, straight or with a body turn.

#ifndef RECOVERED_EM42_ATTACK_ROCK_THROW_CPP
#define RECOVERED_EM42_ATTACK_ROCK_THROW_CPP

class classWORK_MAN;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, int attr);
};

class classWEAPON {
public:
    unsigned char _pad_0[0xb2];
    short mRot_y;                       // +0xb2
};

struct PARTS_WORK {
    unsigned char _pad_0[0x30];
    float mPos0[4];                     // +0x30
    unsigned char _pad_40[0x2b0 - 0x40];
    float mPos_body[4];                 // +0x2b0
    unsigned char _pad_2c0[0x830 - 0x2c0];
    float mPos_trunk[4];                // +0x830
};

class classPLAYER {
public:
    unsigned char _pad_0[0xe0];
    PARTS_WORK *mpParts;                // +0xe0
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;           // +0x20
    unsigned char _pad_28[0xb2 - 0x28];
    short mRot_y;                       // +0xb2
    unsigned char _pad_b4[0xe0 - 0xb4];
    PARTS_WORK *mpParts;                // +0xe0
    unsigned char _pad_e4[0x21c - 0xe4];
    classMOTION_SPLINE *mpMotion;       // +0x21c
    unsigned char _pad_220[0x504 - 0x220];
    float mSpd_x_throw;                 // +0x504
    float mSpd_z_throw;                 // +0x508
    unsigned char _pad_50c[0x51c - 0x50c];
    classWEAPON *mpWeapon[2];           // +0x51c
    unsigned char _pad_524[0x71d - 0x524];
    unsigned char mAttack_hit_flag;     // +0x71d
    unsigned char _pad_71e[0x73b - 0x71e];
    unsigned char mEmnpc_rno3;          // +0x73b
};

struct EM42_WORK {
    unsigned char _pad_0[8];
    unsigned char m8;                   // +0x08
    unsigned char _pad_9[0x14 - 9];
    short mDir;                         // +0x14
    unsigned char _pad_16[0x2a - 0x16];
    unsigned char m2a;                  // +0x2a
    unsigned char _pad_2b[0x30 - 0x2b];
    classWEAPON *mpRock;                // +0x30
};

extern EM42_WORK *DAT_004b1f0c __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;

extern "C" classPLAYER *get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" short Dir_get(float, float, float, float);
extern "C" short Dir_ck(short, short, short);
extern "C" void com_wep_ex_motion_set(classEMNPC_CORE *, int, int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" int weapon_throw_spd_set(classEMNPC_CORE *, classPLAYER *, float, float, float, float *, float *, float, float);
extern "C" int throw_param_set(classWEAPON *, int, void *);
extern "C" int Dir_move(short *, short, short);

void em42_attack_rock_throw(classEMNPC_CORE *pEm)
{
    classPLAYER *pPl;
    int dir;
    int result1;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->mEmnpc_rno3) {
    case 0:
        pEm->mEmnpc_rno3++;
        pEm->mAttack_hit_flag = 0;
        DAT_004b1f0c->m8 = 1;
        dir = Dir_get(pEm->mpParts->mPos_trunk[0], pEm->mpParts->mPos_trunk[2],
            pPl->mpParts->mPos0[0], pPl->mpParts->mPos0[2]);
        if (Dir_ck(pEm->mRot_y, dir, 512) == 0) {
            pEm->mEmnpc_rno3 = 3;
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->set(5140, 64);
            frame_add_set(pEm->mpMotion, 208, 0);
        } else {
            result1 = Dir_ck(pEm->mRot_y, dir, 1024);
            if (result1 != 0) {
                pEm->mEmnpc_rno3 = 2;
                com_wep_ex_motion_set(pEm, 0, 0);
                pEm->mpMotion->set(5140, 64);
                frame_add_set(pEm->mpMotion, 208, 0);
            } else {
                pEm->mEmnpc_rno3 = 1;
                com_wep_ex_motion_set(pEm, 0, 0);
                if (result1 < 0) {
                    pEm->mpMotion->set(5126, 64);
                } else {
                    pEm->mpMotion->set(5125, 64);
                }
            }
        }
        break;
    case 1:
        if (pEm->mpMotion->end_check(0)) {
            dir = Dir_get(pEm->mpParts->mPos_trunk[0], pEm->mpParts->mPos_trunk[2],
                pPl->mpParts->mPos0[0], pPl->mpParts->mPos0[2]);
            if (Dir_ck(pEm->mRot_y, dir, 512) == 0) {
                pEm->mEmnpc_rno3 = 3;
                com_wep_ex_motion_set(pEm, 0, 0);
                pEm->mpMotion->set(5140, 64);
                frame_add_set(pEm->mpMotion, 208, 0);
            } else {
                pEm->mEmnpc_rno3 = 2;
                com_wep_ex_motion_set(pEm, 0, 0);
                pEm->mpMotion->set(5140, 64);
                frame_add_set(pEm->mpMotion, 208, 0);
            }
        }
        break;
    case 2:
        pEm->mCondition |= 0x8000000;
        if (seq_get(pEm->mpMotion, 0) & 0x40000) {
            DAT_004b1f0c->mpRock = 0;
            DAT_004b1f0c->m2a = 0;
            weapon_throw_spd_set(pEm, pPl, 36.0f, 0.4f, 0.0f, &pEm->mSpd_x_throw, &pEm->mSpd_z_throw, 0.0f, 0.0f);
            pEm->mpWeapon[0]->mRot_y = pEm->mRot_y;
            throw_param_set(pEm->mpWeapon[0], 6, 0);
        }
        if (pEm->mpMotion->end_check(0)) {
            DAT_004b1f0c->m8 = 0;
        }
        break;
    case 3:
        pEm->mCondition |= 0x8000000;
        if (seq_get(pEm->mpMotion, 0) & 0x800000) {
            Dir_move(&pEm->mRot_y, DAT_004b1f0c->mDir, 2);
        }
        if (seq_get(pEm->mpMotion, 0) & 0x40000) {
            DAT_004b1f0c->mpRock = 0;
            DAT_004b1f0c->m2a = 0;
            weapon_throw_spd_set(pEm, pPl, 36.0f, 0.4f, 0.0f, &pEm->mSpd_x_throw, &pEm->mSpd_z_throw, 0.0f, 0.0f);
            pEm->mpWeapon[0]->mRot_y = Dir_get(pEm->mpParts->mPos_trunk[0], pEm->mpParts->mPos_trunk[2],
                pPl->mpParts->mPos_body[0], pPl->mpParts->mPos_body[2]);
            throw_param_set(pEm->mpWeapon[0], 6, 0);
        }
        if (pEm->mpMotion->end_check(0)) {
            DAT_004b1f0c->m8 = 0;
        }
        break;
    }
}

#endif
