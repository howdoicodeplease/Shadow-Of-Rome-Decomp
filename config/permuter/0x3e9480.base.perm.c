struct classCTRL;

struct classEFC22 {
    unsigned char _pad_0[0x10];
    unsigned short m10;
    unsigned char m12;
    unsigned char m13;
    unsigned char _pad_14[4];
    unsigned int m18;
    unsigned int m1c;
    unsigned int m20;
    unsigned int m24;
    short m28;
    unsigned char m2a;
    unsigned char _pad_2b[1];
    unsigned char m2c;
    unsigned char _pad_2d[0x48 - 0x2d];
    unsigned short m48;
    unsigned short m4a;
    unsigned short m4c;
    unsigned char m4e;
    unsigned char _pad_4f[1];
    float m50[4];
    float m60[4];
    unsigned char _pad_70[0x90 - 0x70];
    struct classCTRL *m90;
    unsigned int m94;
    unsigned short m98;
};

extern int DAT_004ec270;
extern unsigned int Calc_vector_direction(float *);

void efc2200_hot_plate_init(struct classEFC22 *self, struct classCTRL *pCtrl)
{
    int seed;
    int doubled;

    self->m10 |= 0x147;
    self->m20 = 0x737f7f7f;
    self->m13 = 0;

    seed = DAT_004ec270;
    doubled = seed * 2;
    seed = doubled + ((unsigned int)seed >> 31) + 1;
    seed ^= 0x873ca9e5;
    DAT_004ec270 = seed;
    self->m24 = (unsigned int)seed & 0x0fff0000;

    self->m2c = 0;
    self->m12 = 0;
    self->m4e = 22;
    self->m28 = -2;

    self->m1c = self->m18 + *(unsigned int *)(self->m18 + 8) * 4;
    self->m2a = *(unsigned char *)(self->m1c + 2);

    *(unsigned int *)((char *)self + 0x48) =
        Calc_vector_direction((float *)((char *)self + 0x80));

    self->m4c = *(unsigned short *)((char *)self + 0x26);
    self->m94 = 0;
    self->m90 = pCtrl;
    self->m98 = 0;

    {
        __int128 t;
        asm volatile("lq %0,0(%2)\n sq %0,0(%1)"
                                 : "=&r"(t)
                                 : "r"(&self->m50[0]), "r"((char *)pCtrl + 0x90)
                                 : "memory");
    }
    {
        __int128 t;
        asm volatile("lq %0,0(%2)\n sq %0,0(%1)"
                                 : "=&r"(t)
                                 : "r"(&self->m60[0]), "r"((char *)pCtrl + 0x90)
                                 : "memory");
    }

    self->m48 = 0x400;
    self->m4a = 0;
    self->m4c = *(unsigned short *)((char *)self + 0x26);
}
