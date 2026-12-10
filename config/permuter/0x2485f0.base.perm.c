struct classADJ_SCR_MAN;

extern float DAT_00458fb0[];
extern int DAT_004c8a60;

extern void Vu0_make_matrix_Y(float (*m)[4], short rot);
extern void sceVu0ApplyMatrix(float *v0, float (*m)[4], float *v1);
extern void sceVu0AddVector(float *v0, float *v1, float *v2);
extern int Adj_scr_line_check(struct classADJ_SCR_MAN *, unsigned int, float *,
                              float *, void *, void *);

int around_wall_pos_get_main(void *self, float *pos, int jnt, int dir, float rad,
                             int get_dir)
{
    float null_pos[4] __attribute__((aligned(16)));
    float ckvec[4] __attribute__((aligned(16)));
    float is_pos[4] __attribute__((aligned(16)));
    float m[4][4] __attribute__((aligned(16)));
    int rep = 0;
    int result;

    {
        unsigned char *src = (unsigned char *)&DAT_00458fb0[0];
        unsigned char *dst = (unsigned char *)&ckvec[0];
        __int128 t;
        asm volatile(
            "lq %0,0(%2)\n sq %0,0(%1)"
            : "=&r"(t), "+r"(dst) : "r"(src) : "memory");
    }

    if (get_dir & 0x80000000) {
        get_dir &= 0x7fffffff;
        rep = 8;
    }

    if (jnt == -1) {
        unsigned char *s = (unsigned char *)self + 0x90;
        unsigned char *dst = (unsigned char *)&null_pos[0];
        __int128 t;
        asm volatile(
            "lq %0,0(%2)\n sq %0,0(%1)"
            : "=&r"(t), "+r"(dst) : "r"(s) : "memory");
    } else {
        unsigned char *s = (unsigned char *)
            (*(unsigned int *)((char *)self + 0xe0) + (jnt << 6) + 0x30);
        unsigned char *dst = (unsigned char *)&null_pos[0];
        __int128 t;
        asm volatile(
            "lq %0,0(%2)\n sq %0,0(%1)"
            : "=&r"(t), "+r"(dst) : "r"(s) : "memory");
    }

    ckvec[2] = rad;

    Vu0_make_matrix_Y(m, (short)(dir + get_dir * 0x200));
    sceVu0ApplyMatrix(ckvec, m, ckvec);
    sceVu0AddVector(ckvec, null_pos, ckvec);

    result = Adj_scr_line_check((struct classADJ_SCR_MAN *)&DAT_004c8a60,
                                (unsigned int)(rep | 0x101), ckvec, null_pos,
                                is_pos, 0);
    if (result != 0) {
        unsigned char *s = (unsigned char *)&is_pos[0];
        unsigned char *dst = (unsigned char *)pos;
        __int128 t;
        asm volatile(
            "lq %0,0(%2)\n sq %0,0(%1)"
            : "=&r"(t), "+r"(dst) : "r"(s) : "memory");
    }

    return result;
}
