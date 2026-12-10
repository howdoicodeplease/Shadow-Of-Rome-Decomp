extern "C" void FUN_00176750(void *, int);
extern "C" void FUN_0022ba60(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void FUN_001e6c20(void *, unsigned char, unsigned short, unsigned char, unsigned char);
extern unsigned char DAT_004e7080[];
extern unsigned char DAT_004ea0d0[];

class classAREA;

void area0d0_prog(classAREA *pArea, int rno)
{
    if (rno == 0) {
        FUN_00176750((void *)DAT_004e7080, 0);
        FUN_0022ba60(0x240c00, 0xd00, 0, 0, 0, 0);
    } else {
        switch (*(short *)0x4be2e0) { case 0:
        if (*(short *)0x4f573e == 5) {
        FUN_001e6c20((void *)DAT_004ea0d0, 4, 0x0f, 0, 0xff);
        }
        break; }
    }
}

