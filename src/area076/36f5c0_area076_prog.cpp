// area076_prog  0x36f5c0  (256 bytes)  from area076.cpp
// area076_prog.  A zero update initialises the COLOSSEUM from the info block at
// 0x4731c0 with mode 1, clears 0x55f8f4/0x55f8e7, clears bit 26 of 0x552234,
// calls area_escape_disable on the WORLD_ROUTE at 0x526f50 with -1 and the
// gp-relative byte array at 0x4b167c, then calls area_rect_suspend_set three
// times (mode 1, -1, float pairs 0x4731f0/0x473200, 0x473210/0x473220,
// 0x473230/0x473240) and clears the area bytes +0/+1.  A non-zero update runs
// area076_main.
//
// gp-relative: the escape table at 0x4b167c needs --gp 0x4b8a70.  Both zero
// stores precede area_init's successor calls in source order as in retail.

class classAREA {
public:
    unsigned char m0;
    unsigned char m1;
};

extern unsigned char DAT_0055f830[];
extern unsigned char DAT_004731c0[];
extern unsigned short DAT_0055f8f4;
extern unsigned char DAT_0055f8e7;
extern unsigned int DAT_00552234;
extern unsigned char DAT_00526f50[];
extern unsigned char DAT_004b167c[] __attribute__((section(".sdata")));
extern unsigned char DAT_004731f0[];
extern unsigned char DAT_00473200[];
extern unsigned char DAT_00473210[];
extern unsigned char DAT_00473220[];
extern unsigned char DAT_00473230[];
extern unsigned char DAT_00473240[];

extern "C" void area076_main__FP9classAREA(classAREA *);
extern "C" void area_init__14classCOLOSSEUMFP14COLOSSEUM_INFOi(
    void *, void *, int);
extern "C" void area_escape_disable__16classWORLD_ROUTEFiPUc(void *, int,
                                                             unsigned char *);
extern "C" void area_rect_suspend_set__16classWORLD_ROUTEFiiPfPf(
    void *, int, int, float *, float *);

void area076_prog(classAREA *p, int a1)
{
    if (a1 == 0) {
        area_init__14classCOLOSSEUMFP14COLOSSEUM_INFOi(
            DAT_0055f830, DAT_004731c0, 1);
        DAT_0055f8f4 = 0;
        DAT_0055f8e7 = 0;
        DAT_00552234 &= ~0x04000000;
        area_escape_disable__16classWORLD_ROUTEFiPUc(
            DAT_00526f50, -1, DAT_004b167c);
        area_rect_suspend_set__16classWORLD_ROUTEFiiPfPf(
            DAT_00526f50, 1, -1, (float *)DAT_004731f0,
            (float *)DAT_00473200);
        area_rect_suspend_set__16classWORLD_ROUTEFiiPfPf(
            DAT_00526f50, 1, -1, (float *)DAT_00473210,
            (float *)DAT_00473220);
        area_rect_suspend_set__16classWORLD_ROUTEFiiPfPf(
            DAT_00526f50, 1, -1, (float *)DAT_00473230,
            (float *)DAT_00473240);
        p->m0 = 0;
        p->m1 = 0;
    } else {
        area076_main__FP9classAREA(p);
    }
}
