// Recovered from c_enemy_man.cpp: em_flag_area_init at 0x1d35a0, 368 bytes.
// group2: flag_off inline over 32 bits, mwcc unrolls by 8

#ifndef RECOVERED_EM_FLAG_AREA_INIT_CPP
#define RECOVERED_EM_FLAG_AREA_INIT_CPP

class classENEMY_MAN {
public:
    char pad0[0x21c];
    unsigned int mEm_flag[8];
    unsigned int mEm_flag_area;

    void em_flag_area_init();
};

static inline void flag_off(unsigned int *f, unsigned int n)
{
    f[n >> 5] &= ~(1 << (n & 31));
}

void classENEMY_MAN::em_flag_area_init()
{
    int i;

    mEm_flag_area = 0;
    for (i = 0; i < 32; i++) {
        flag_off(mEm_flag, i + 32);
    }
}

#endif
