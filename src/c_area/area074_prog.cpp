extern "C" void FUN_0036e950(void *, void *, int);
extern "C" void FUN_001d6cc0(void *, int);
extern "C" void FUN_0036eca0(void *);
extern unsigned char DAT_0055f830[];
extern unsigned char DAT_00473160[];
extern unsigned char DAT_004e7ce0[];
class classAREA;

void area074_prog(classAREA *pArea, int rno)
{
    if (rno == 0) {
        FUN_0036e950((void *)DAT_0055f830, (void *)DAT_00473160, 1);
        *(short *)0x55f8f4 = 0;
        *(char *)0x55f8e7 = 0;
        if (*(unsigned char *)0x551410 == 0 &&
            (*(unsigned char *)0x551403 & 0x5e) != 0x5e) {
            FUN_001d6cc0((void *)DAT_004e7ce0, 2);
        }
        *(unsigned char *)pArea = 0;
        *((unsigned char *)pArea + 1) = 0;
    } else {
        FUN_0036eca0((void *)pArea);
    }
}
