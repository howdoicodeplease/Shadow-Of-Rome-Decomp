extern "C" void FUN_002f3b40(void *, void *, unsigned short);
extern "C" void FUN_003e8da0(unsigned short, unsigned int, void *);

class classWEAPON {
public:
    unsigned char pad0[0x90];
    unsigned char m90;
    unsigned char pad1[0x397 - 0x91];
    signed char m397;
    signed char m398;
    unsigned char pad2[0x4bc - 0x399];
    int m4bc;
    unsigned char m4c0;
};

void Wp39_prog(classWEAPON* w)
{
    if (w->m397 == 6) {
        if (w->m4bc != 0) {
            FUN_002f3b40(&w->m90, &w->m4c0, 0x200);
        }
    }
    if (w->m397 == 9 && w->m398 != 9 &&
        (*(unsigned char *)0x551403 & 1) == 0) {
        FUN_003e8da0(0x23, 0x400, &w->m90);
    }
}
