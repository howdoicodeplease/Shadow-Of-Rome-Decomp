extern "C" void FUN_001e6c20(void*, unsigned char, unsigned short, unsigned char, unsigned char);
extern unsigned char DAT_004ea0d0[];

class classAREA;

void area044_prog(classAREA *pArea, int rno)
{
    if (rno == 0) {
        switch (*(short *)0x4be2e0) { case 0:
        *(char *)0x4be2f6 = 0;
        *(short *)0x4be2e6 = 0;
        *(short *)0x4be2ec = 0x40;
        FUN_001e6c20((void *)DAT_004ea0d0, 1, 0x4a, 0, 0xff);
        break; }
    }
}

