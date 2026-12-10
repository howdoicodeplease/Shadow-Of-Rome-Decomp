extern unsigned char DAT_0055140f;
extern unsigned char DAT_00551404;
extern int *table[];
extern "C" int FUN_0013b370(void *, int *, int, int);

extern "C" int title_data_load(void *a0)
{
    unsigned int index = 0;
    if (DAT_0055140f == 0) {
        index = DAT_00551404 & 0xff;
    }
    return FUN_0013b370(a0, table[index], 2, 0);
}
