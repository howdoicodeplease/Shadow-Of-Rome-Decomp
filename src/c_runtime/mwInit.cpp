extern unsigned char DAT_004b0930;
extern unsigned char DAT_004b093c;
extern unsigned char DAT_004b0a10;
extern unsigned char DAT_004b0a10b;
extern "C" int FUN_00100330(void *, void *, void *, void *);

extern "C" int mwInit()
{
    return FUN_00100330(&DAT_004b0930, &DAT_004b093c,
                        &DAT_004b0a10, &DAT_004b0a10b);
}
