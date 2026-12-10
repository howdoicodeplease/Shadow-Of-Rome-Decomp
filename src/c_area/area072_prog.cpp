extern "C" void FUN_0036e950(void *, void *, int);
extern "C" void FUN_0036f6c0(void *);
extern unsigned char DAT_0055f830[];
extern unsigned char DAT_00473250[];
class classAREA;

void area072_prog(classAREA *pArea, int rno)
{
    if (rno == 0) {
        FUN_0036e950((void *)DAT_0055f830, (void *)DAT_00473250, 1);
        *(short *)0x55f8f4 = 0;
        *(char *)0x55f8e7 = 0;
        *(unsigned char *)pArea = 0;
        *((unsigned char *)pArea + 1) = 0;
    } else {
        FUN_0036f6c0((void *)pArea);
    }
}
