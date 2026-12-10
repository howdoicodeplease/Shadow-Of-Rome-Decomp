// area075_prog  0x36f140  (264 bytes)  from area075.cpp
// area075_prog.  A zero update sets the area byte at +0x3b to 1, raises bit 0
// of 0x4ea16c, initialises the COLOSSEUM from 0x473190 with mode 1, clears
// 0x55f8f4/0x55f8e7, calls area_escape_disable on the WORLD_ROUTE at 0x526f50
// with -1 and the gp byte array at 0x4b1670, clears the area bytes +0/+1, then
// uses salvo_area_check(0x4fe920, 0x4be2e8, 5): 50*n when 0x551402 == 2, else
// 60*n, stored at the gp int 0x4b1674, and finally sets the gp byte 0x4b1678 to
// 1.  A non-zero update runs area075_main.
//
// gp-relative: 0x4b1670/0x4b1674/0x4b1678 with --gp 0x4b8a70.

class classAREA {
public:
    unsigned char m0;
    unsigned char m1;
    char pad2[0x39];
    unsigned char m3b;
};

extern unsigned char DAT_0055f830[];
extern unsigned char DAT_00473190[];
extern unsigned short DAT_0055f8f4;
extern unsigned char DAT_0055f8e7;
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_00526f50[];
extern unsigned char DAT_004b1670[] __attribute__((section(".sdata")));
extern int DAT_004b1674 __attribute__((section(".sdata")));
extern unsigned char DAT_004b1678 __attribute__((section(".sdata")));
extern unsigned char DAT_00551402;
extern unsigned char DAT_004fe920[];
extern unsigned short DAT_004be2e8;

extern "C" void area075_main__FP9classAREA(classAREA *);
extern "C" void area_init__14classCOLOSSEUMFP14COLOSSEUM_INFOi(
    void *, void *, int);
extern "C" void area_escape_disable__16classWORLD_ROUTEFiPUc(void *, int,
                                                             unsigned char *);
extern "C" int salvo_area_check__13classAUDIENCEFUsUc(void *,
                                                      unsigned short,
                                                      unsigned char);

void area075_prog(classAREA *p, int a1)
{
    if (a1 == 0) {
        p->m3b = 1;
        DAT_004ea16c |= 0x0001;
        area_init__14classCOLOSSEUMFP14COLOSSEUM_INFOi(
            DAT_0055f830, DAT_00473190, 1);
        DAT_0055f8f4 = 0;
        DAT_0055f8e7 = 0;
        area_escape_disable__16classWORLD_ROUTEFiPUc(
            DAT_00526f50, -1, DAT_004b1670);
        p->m0 = 0;
        p->m1 = 0;
        if (DAT_00551402 == 2) {
            DAT_004b1674 = salvo_area_check__13classAUDIENCEFUsUc(
                              DAT_004fe920, DAT_004be2e8, 5) *
                          50;
        } else {
            DAT_004b1674 = salvo_area_check__13classAUDIENCEFUsUc(
                              DAT_004fe920, DAT_004be2e8, 5) *
                          60;
        }
        DAT_004b1678 = 1;
    } else {
        area075_main__FP9classAREA(p);
    }
}
