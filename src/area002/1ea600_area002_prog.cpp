// area002_prog  0x1ea600  (340 bytes)  from area002.cpp
// area002_prog.  A zero argument clears the gp-relative weapon relation and the
// snow and returns.  Otherwise it maps the player work's float at +0x94 through
// a descending piecewise-linear ladder into the float at 0x4e74ac:
//   v > 590          -> 3560
//   v > 290          -> 3000 + 1.86666667 * (v - 300)
//   v > 90           -> 1600 + 7 * (v - 200)
//   else             -> 950 + 6.5 * (v - 100)
// The 1.86666667 factor is the retail bit pattern 0x3feeeeef.

class classAREA {
};

extern unsigned char DAT_004b1c08 __attribute__((section(".sdata")));
extern unsigned char DAT_004e69e0[];
extern float DAT_004e74ac;

extern "C" void relation_weapon_type_set__12classHIT_MANFi(void *, int);
extern "C" void Set_snow__FUi(unsigned int);
extern "C" void *get_pl_work_adr__13classWORK_MANFiPA4_f(void *, int, void *);

void area002_prog(classAREA *p, int a1)
{
    if (a1 == 0) {
        relation_weapon_type_set__12classHIT_MANFi(&DAT_004b1c08, 0);
        Set_snow__FUi(0);
        return;
    }
    float v = *(float *)((char *)get_pl_work_adr__13classWORK_MANFiPA4_f(
                             DAT_004e69e0, 0, 0) +
                         0x94);
    if (v > 590.0f) {
        DAT_004e74ac = 3560.0f;
    } else if (v > 290.0f) {
        DAT_004e74ac = 3000.0f + 1.86666667f * (v - 300.0f);
    } else if (v > 90.0f) {
        DAT_004e74ac = 1600.0f + 7.0f * (v - 200.0f);
    } else {
        DAT_004e74ac = 950.0f + 6.5f * (v - 100.0f);
    }
}
