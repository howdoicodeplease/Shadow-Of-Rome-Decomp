// Recovered from c_enemy_man.cpp: world_init at 0x1d7010, 468 bytes.
// group2: classENEMY_MAN::world_init (flag_off inline, block temp no = i + 64)

// classENEMY_MAN::world_init at 0x1d7010, 468 bytes.

#ifndef RECOVERED_WORLD_INIT_CPP
#define RECOVERED_WORLD_INIT_CPP

class classWORLD_UNIT_MAN {
public:
    void unit_clear(int no);
};

class classENEMY_MAN {
public:
    unsigned char _pad_0[44];
    unsigned int mWorld_enemy_set_flag[16]; // +0x2c
    unsigned char _pad_6c[0x21c - 0x6c];
    unsigned int mEnemy_flag[8];        // +0x21c
    unsigned int mEnemy_flag_old[1];    // +0x23c
    void world_init(void);
};

extern classWORLD_UNIT_MAN DAT_00526aa0;

static inline void flag_off(unsigned int *tbl, unsigned int no)
{
    tbl[no >> 5] = tbl[no >> 5] & ~(1 << (no & 31));
}

void classENEMY_MAN::world_init(void)
{
    int i;

    DAT_00526aa0.unit_clear(65);
    DAT_00526aa0.unit_clear(66);
    for (i = 0; i < 16; i++)
        mWorld_enemy_set_flag[i] = 0;
    mEnemy_flag_old[0] = 0;
    for (i = 0; i < 192; i++) {
        unsigned int no = i + 64;
        flag_off(mEnemy_flag, no);
    }
}

#endif
