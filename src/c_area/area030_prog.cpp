extern "C" void FUN_001e6c20(void *, unsigned char, unsigned short, unsigned char, unsigned char);
extern "C" void FUN_002960a0(void *);
extern "C" void FUN_001fca30(void *);
extern unsigned char DAT_0055f830[];
extern unsigned char DAT_004fe920[];

class classAREA;

void area030_prog(classAREA *pArea, int rno)
{
    if (rno == 0) {
        FUN_002960a0((void *)pArea);
        *(char *)0x4be2fb = 0;
        return;
    }
    switch (*((unsigned char *)pArea)) {
    case 0:
        FUN_001fca30((void *)DAT_004fe920);
        if (*(int *)0x552548 & 0x10) {
            *(int *)0x552548 &= ~0x10;
            *((unsigned char *)pArea) = 1;
            *((unsigned char *)pArea + 1) = 0;
        }
        break;
    case 1:
        FUN_001e6c20((void *)pArea, 4, 7, 14, 0xff);
        break;
    }
}
