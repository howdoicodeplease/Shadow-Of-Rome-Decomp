// Recovered from c_enemy_man.cpp: atck_disable_entry at 0x1d3e20, 272 bytes.
// atck_disable_entry

#ifndef RECOVERED_ATCK_DISABLE_ENTRY_CPP
#define RECOVERED_ATCK_DISABLE_ENTRY_CPP

// classENEMY_MAN::atck_disable_entry at 0x1d3e20 (272 bytes, c_enemy_man.cpp).

class classEMNPC_CORE {
public:
    unsigned char _pad_0[1300];
    void * mpTarget;           // +0x514
};

struct EM_ATTACK_PERMIT_TIME_SEQ_TBL {
    unsigned int mNum;         // +0x0
    short ** mppSeq;           // +0x4
};

class classENEMY_MAN {
public:
    unsigned char _pad_0[436];
    signed char mAttack_permit_frame_num;   // +0x1b4
    signed char mAttack_disable_entry_flag; // +0x1b5
    signed char mAttack_permit_seq_req;     // +0x1b6
    unsigned char _pad_1b7[1];
    short mAttack_disable_base_time;        // +0x1b8
    unsigned char _pad_1ba[2];
    short mAttack_disable_next_timer;       // +0x1bc
    unsigned char _pad_1be[6];
    short * mpAttack_permit_seq;            // +0x1c4
    int atck_disable_entry(classEMNPC_CORE * pEm, int type, int base_time);
};

extern void * DAT_004e6e60;
extern EM_ATTACK_PERMIT_TIME_SEQ_TBL DAT_0043bda0[];
extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

int classENEMY_MAN::atck_disable_entry(classEMNPC_CORE * pEm, int type, int base_time)
{
    EM_ATTACK_PERMIT_TIME_SEQ_TBL * pSeq_tbl;

    if (pEm->mpTarget != DAT_004e6e60)
        return 0;
    if (!mAttack_permit_frame_num)
        return 0;
    mAttack_permit_frame_num--;
    if (mAttack_disable_entry_flag)
        return 0;
    mAttack_disable_entry_flag = 1;
    mAttack_permit_seq_req = 1;
    mAttack_disable_base_time = base_time;
    if (mAttack_disable_next_timer > 0 && mpAttack_permit_seq) {
        mpAttack_permit_seq += 2;
        if (*mpAttack_permit_seq > 0)
            return 2;
    }
    pSeq_tbl = &DAT_0043bda0[type];
    mpAttack_permit_seq = pSeq_tbl->mppSeq[RAND_STEP() % pSeq_tbl->mNum];
    return 1;
}

#endif
