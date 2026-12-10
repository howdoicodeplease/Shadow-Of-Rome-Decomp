extern "C" void FUN_002e83a0(void *, void *, void *);
extern "C" void FUN_002e8280(void *);
extern "C" void FUN_0022ba60(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern unsigned char DAT_004b1470[] __attribute__((section(".sdata")));
extern int DAT_004c67e0;
extern unsigned char DAT_00550100[];
class classAREA;

void area0b1_prog(classAREA *pArea, int rno)
{
    if (rno == 0) {
        *((unsigned char *)pArea + 0x3b) = 1;
        FUN_002e83a0((void *)DAT_00550100, (void *)DAT_004c67e0, DAT_004b1470);
        FUN_0022ba60(0x200c00, 0xb10, 0, 0, 0, 0);
    } else {
        FUN_002e8280((void *)DAT_00550100);
    }
}
