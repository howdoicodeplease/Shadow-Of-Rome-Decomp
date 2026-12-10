extern "C" void FUN_0022ba60(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void FUN_001e6c20(void *, unsigned char, unsigned short, unsigned char, unsigned char);
extern unsigned char DAT_004ea0d0[];

class classAREA;

void area0a6_prog(classAREA *pArea, int rno)
{
    if (rno == 0) {
        FUN_0022ba60(0x0c0c00, 0xa60, 0, 0, 0, 0);
    } else {
        if (*(short *)0x4f573e == 5) {
            FUN_001e6c20((void *)DAT_004ea0d0, 4, 0x0f, 0, 0xff);
        }
        switch (*(short *)0x4be2e0) { case 0:
        if (*(unsigned short *)0x552b30 < 381) {
            if (*(unsigned char *)0x55251c != 0) {
                *(short *)0x552b30 = 381;
            }
        }
        break; }
    }

}

