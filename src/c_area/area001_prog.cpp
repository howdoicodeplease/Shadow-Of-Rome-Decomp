extern unsigned char DAT_004b1c08[] __attribute__((section(".sdata")));
extern "C" int FUN_00172ae0(void *, int);

extern "C" void area001_prog(void *pArea, int rno)
{
    if (rno == 0) {
        *(short *)((char *)pArea + 8) = 0;
        FUN_00172ae0(DAT_004b1c08, 0);
    }
}
