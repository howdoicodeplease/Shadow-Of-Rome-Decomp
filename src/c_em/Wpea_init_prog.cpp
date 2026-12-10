extern unsigned char DAT_004595a0;
extern "C" int FUN_0021c410(void *, void *, int, int, int, int, int, int, float);

extern "C" int Wpea_init_prog(void *self)
{
    return FUN_0021c410(&DAT_004595a0, self, 1, 2, 7, -15, 4096, 0, 0.0f);
}
