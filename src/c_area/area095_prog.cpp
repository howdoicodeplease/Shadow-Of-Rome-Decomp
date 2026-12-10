extern "C" void FUN_0022ba60(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
class classAREA;

void area095_prog(classAREA *pArea, int rno)
{
    if (rno == 0) {
        FUN_0022ba60(0x260c00, 0x950, 0, 0, 0, 0);
        *(int *)(*(int *)0x4c464c + 0x1804) |= 0x00100000;
        *(int *)(*(int *)0x4c464c + 0x1b04) |= 0x00100000;
    }
}
