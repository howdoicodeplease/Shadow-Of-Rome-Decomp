// Recovered from em43.cpp: em43_move at 0x369f30, 404 bytes.
// em43 per-frame: think/move tables, stabilizer, random effect 49

#ifndef RECOVERED_EM43_MOVE_CPP
#define RECOVERED_EM43_MOVE_CPP

// Recovered from em43.cpp: em43_move at 0x369f30, 404 bytes.
// Per-frame update of the em43 enemy: runs the think routine for its
// battle mode and the move routine for its routine number, keeps it at
// its hover height, and now and then sprays effect 49 from two joints
// while the motion's 0x1000 sequence bit is set.

class classEFFECT;
class classMOTION_SPLINE {
public:
    unsigned int seq_get(unsigned int work_attr);
};

struct EM43_FREE {
    unsigned char _pad_0[4];
    float height;            // +0x04
    unsigned char _pad_8[0x1c - 8];
    float spd_y_max;         // +0x1c
    unsigned char _pad_20[0x28 - 0x20];
    float floor_height;      // +0x28
    unsigned char _pad_2c[0x40 - 0x2c];
    unsigned char adj_flag;  // +0x40
    unsigned char _pad_41[0x48 - 0x41];
    unsigned char think_no;  // +0x48
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0xe0];
    float (*mpMtx)[4][4];                  // +0x0e0
    unsigned char _pad_e4[0x21c - 0xe4];
    classMOTION_SPLINE * mpMotion_spline;  // +0x21c
    unsigned char _pad_220[0x4c8 - 0x220];
    signed char mJump_flag;                // +0x4c8
    unsigned char _pad_4c9[0x738 - 0x4c9];
    unsigned char mEmnpc_rno0;             // +0x738
    unsigned char _pad_739[0x9a0 - 0x739];
    EM43_FREE mFree;                       // +0x9a0
};

// Shared pseudo-random seed.
inline unsigned int em_rand(void)
{
    unsigned int seed = *(unsigned int *)0x4ec270;
    seed = ((seed << 1) + (seed >> 31) + 1) ^ 0x873ca9e5u;
    *(unsigned int *)0x4ec270 = seed;
    return seed;
}

void em43_init(classEMNPC_EX * pEm);
void em43_battle_defensive(classEMNPC_EX * pEm);
void em43_battle_offensive(classEMNPC_EX * pEm);
void em43_battle_support(classEMNPC_EX * pEm);
void em43_battle_alone(classEMNPC_EX * pEm);
void em43_move_normal(classEMNPC_EX * pEm);
void em43_move_attack(classEMNPC_EX * pEm);
void em43_move_special(classEMNPC_EX * pEm);
void em43_battle_prepare(classEMNPC_EX * pEm);
signed char em43_stabilizer(classEMNPC_EX * pEm, float height, float floor_height, float spd_y_max, unsigned char div, unsigned char adj_flag);
classEFFECT * Set_tbl_efc_pos(unsigned short id, unsigned short type, unsigned int attr, float * pos);

void em43_move(classEMNPC_EX * pEm)
{
    void (*em43_think_tbl[5])(classEMNPC_EX *) = {
        em43_init,
        em43_battle_defensive,
        em43_battle_offensive,
        em43_battle_support,
        em43_battle_alone,
    };
    void (*em43_move_tbl[3])(classEMNPC_EX *) = {
        em43_move_normal,
        em43_move_attack,
        em43_move_special,
    };
    EM43_FREE * pFree = &pEm->mFree;
    unsigned char move_no;

    em43_battle_prepare(pEm);
    em43_think_tbl[pFree->think_no](pEm);
    if (pEm->mEmnpc_rno0 < 4) {
        move_no = 0;
    } else if (pEm->mEmnpc_rno0 < 13) {
        move_no = 1;
    } else {
        move_no = 2;
    }
    em43_move_tbl[move_no](pEm);
    em43_stabilizer(pEm, pFree->height, pFree->floor_height, pFree->spd_y_max, 10, pFree->adj_flag);
    if (pEm->mpMotion_spline->seq_get(0) & 0x1000) {
        if (em_rand() % 3 == 0) {
            Set_tbl_efc_pos(49, 0, 0x40800, pEm->mpMtx[10][3]);
            Set_tbl_efc_pos(49, 0, 0x40800, pEm->mpMtx[13][3]);
        }
    }
    if (pEm->mJump_flag <= 0) {
        pEm->mJump_flag = 1;
    }
}

#endif
