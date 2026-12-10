extern "C" void FUN_00218760(void *, short, unsigned char, unsigned int);
extern unsigned short DAT_0053e320;
extern unsigned char DAT_0055140f;
extern unsigned char DAT_004f0830[];
class classAREA;

void area05d_prog(classAREA *pArea, int rno)
{
    if (DAT_0053e320 == 0x78) {
        FUN_00218760((void *)DAT_004f0830, 0, DAT_0055140f ? 7 : 6, 0);
    }
}
