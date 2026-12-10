extern "C" void FUN_0022ba60(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
class classAREA;

void area065_prog(classAREA *pArea, int rno)
{
    if (rno == 0) {
        *(char *)0x4be2fb = 0;
        FUN_0022ba60(0x200c00, 0x650, 0, 0, 0, 0);
    }
}
