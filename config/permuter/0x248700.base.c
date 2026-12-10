struct classADJ_SCR_MAN;

extern float DAT_00458fa0[];
extern int DAT_004c8a60;

extern void Vu0_make_matrix_Y(float (*m)[4], short rot);
extern void sceVu0ApplyMatrix(float *v0, float (*m)[4], float *v1);
extern void sceVu0AddVector(float *v0, float *v1, float *v2);
extern int Adj_scr_line_check(struct classADJ_SCR_MAN *, unsigned int, float *,
                              float *, void *, void *);

int around_wall_check_main(void *self, float *null_pos, int dir, float rad,
                           int ck_dir)
{
    float ckvec[4] __attribute__((aligned(16)));
    float tvec[4] __attribute__((aligned(16)));
    float m[4][4] __attribute__((aligned(16)));
    int rep = 0;
    int clear_off;
    int i;

    {
        unsigned char *dst = (unsigned char *)&ckvec[0];
        __int128 t;
        PERM_IGNORE(asm volatile("lq %0,0(%2)\n sq %0,0(%1)"
                                 : "=&r"(t), "+r"(dst)
                                 : "r"(&DAT_00458fa0[0])
                                 : "memory");)
    }

    clear_off = 0;
    if (ck_dir & 0x80000000) {
        ck_dir &= 0x7fffffff;
        clear_off = 8;
    }

    ckvec[2] = rad;

    Vu0_make_matrix_Y(m, (short)dir);
    sceVu0ApplyMatrix(ckvec, m, ckvec);
    Vu0_make_matrix_Y(m, 512);
    clear_off |= 1;

    i = 0;
    do {
        if (ck_dir & 1) {
            sceVu0AddVector(tvec, null_pos, ckvec);
            if (Adj_scr_line_check((struct classADJ_SCR_MAN *)&DAT_004c8a60,
                                   (unsigned int)clear_off, tvec, null_pos,
                                   0, 0)) {
                rep |= 1 << i;
            }
        }
        sceVu0ApplyMatrix(ckvec, m, ckvec);
        i++;
        ck_dir >>= 1;
    } while (i < 8);

    return rep;
}
