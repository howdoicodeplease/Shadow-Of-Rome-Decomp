extern unsigned char DAT_004b1c08[] __attribute__((section(".sdata")));
extern "C" int FUN_00172ae0(void *, int);
extern "C" int FUN_001ea830(void *);

extern "C" void area005_prog(void *pArea, int rno)
{
    if (rno == 0) {
        FUN_00172ae0(DAT_004b1c08, 1);
    } else {
        FUN_001ea830(pArea);
    }
}
