// Recovered from pl_common.cpp: Pl_move_lockon at 0x164600, 252 bytes.
// Lock-on: writes 16 to 0x5233a4; state 0 gets the motion frame from com_wep_ex_motion_calc(pPl,1), selects frame 195 or 48 by m4ca, plays it with blend 64/80 from the m4e0/m4e1 mismatch and calls func_23e230(256); tail ORs 0x4000001, returns 0.

#ifndef RECOVERED_PL_MOVE_LOCKON_CPP
#define RECOVERED_PL_MOVE_LOCKON_CPP

class classPLAYER;
class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
extern unsigned int DAT_005233a4 __attribute__((section(".data")));
extern "C" int com_wep_ex_motion_calc(void *, int);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);

unsigned int Pl_move_lockon(classPLAYER *pPl)
{
    unsigned char *p = (unsigned char *)pPl;
    DAT_005233a4 = 16;
    switch (p[0x16]) {
    case 0: {
        int fr = (*(signed char *)(p + 0x4ca) != 0) ? 195 : 48;
        int f = com_wep_ex_motion_calc(pPl, 1);
        com_wep_ex_motion_set(pPl, f, 0);
        if (p[0x4e1] != p[0x4e0])
            (*(classMOTION_SPLINE **)(p + 0x21c))->frame_add_set(fr | 0xa00, 64);
        else
            (*(classMOTION_SPLINE **)(p + 0x21c))->frame_add_set(fr | 0xa00, 80);
        func_23e230(*(classMOTION_SPLINE **)(p + 0x21c), 256, 0);
        p[0x16]++;
        break;
    }
    case 1:
        break;
    }
    *(unsigned long long *)(p + 0x20) |= 0x4000001ULL;
    return 0;
}

#endif
