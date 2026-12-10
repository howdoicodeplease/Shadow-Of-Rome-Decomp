struct classEFC07_LIGHT {
    unsigned char _pad_0[0x10];
    unsigned short m10;
    unsigned char _pad_12[6];
    unsigned int m18;
    unsigned int m1c;
    unsigned char _pad_20[6];
    unsigned short m26;
    short m28;
    unsigned char m2a;
    unsigned char _pad_2b[1];
    unsigned char m2c;
    unsigned char _pad_2d[0x4e - 0x2d];
    unsigned char m4e;
    unsigned char _pad_4f[1];
    float m50[4];
    unsigned char _pad_60[0xa0 - 0x60];
    unsigned int m0a0;
    unsigned char _pad_a4[2];
    unsigned short m0a6;
};

extern int DAT_004ec270;

void efc0709_whip_light_core(struct classEFC07_LIGHT *self)
{
    unsigned int p = self->m0a0;

    if (p != 0 && *(unsigned int *)(p + 0x38) == 0) {
        self->m10 |= 0x8000;
        return;
    }

    if (self->m2c == 0) {
        int seed;
        int doubled;

        self->m10 = 1;
        self->m1c = self->m18 + *(unsigned int *)(self->m18 + 0x1c) * 4;
        self->m2a = *(unsigned char *)(self->m1c + 2);

        seed = DAT_004ec270;
        doubled = seed * 2;
        seed = doubled + ((unsigned int)seed >> 31) + 1;
        seed ^= 0x873ca9e5;
        DAT_004ec270 = seed;
        self->m26 = seed & 0xfff;

        self->m28 = -20;
        self->m4e = 1;
        self->m2c = 1;
    }

    {
        unsigned short idx = self->m0a6;
        unsigned int off = (unsigned int)(idx >> 5) << 2;
        unsigned int bit = 1u << (idx & 0x1f);

        if ((bit & *(unsigned int *)(off + p + 0x90)) != 0) {
            self->m10 |= 1;
            {
                __int128 t;
                asm volatile(
                    "lq %0,0(%2)\n sq %0,0(%1)"
                    : "=&r"(t)
                    : "r"(&self->m50[0]),
                      "r"((char *)*(unsigned int *)(p + 0x38) +
                          (self->m0a6 << 4))
                    : "memory");
            }
        } else {
            self->m10 &= 0xfffe;
        }
    }
}
