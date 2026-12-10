// area0ba_prog  0x39a360  (288 bytes)  from area0ba.cpp
// area0ba_prog.  A zero update copies the rodata vector at 0x481a60
// (float[4] = {1535, 20, 1701, 1}) to the stack, fires se_call(0x90c00, 2977,
// pos, 0, ...), fires se_call(0x270c00, 2976, 0, ...), raises 0x100000 in the
// words at +0x304 and +0xc04 of the object pointed to by 0x4c464c, then runs
// the torch 0ba controller.  A non-zero update copies the twin vector at
// 0x481a70, fires the same se_call with argument 4, and when 0x4f573e == 5
// calls area_jump_req_set(&area, 4, 15, 0, 255) and Se_kill(0x90c00, 2977)
// before the torch controller.

class classAREA {
};

struct VEC4 {
    float f[4];
};

extern const VEC4 DAT_00481a60;
extern const VEC4 DAT_00481a70;
extern void *DAT_004c464c;
extern classAREA DAT_004ea0d0;
extern short DAT_004f573e;

extern "C" void se_call__FUiUiPfUiScUc(unsigned int, unsigned int, float *,
                                       unsigned int, signed char,
                                       unsigned char);
extern "C" void area_jump_req_set__9classAREAFUcUsUcUc(
    classAREA *, unsigned char, unsigned short, unsigned char, unsigned char);
extern "C" void Se_kill__FUiUi(unsigned int, unsigned int);
extern "C" void Torch_SE_Controler_0ba__Fi(int);

void area0ba_prog(classAREA *p, int a1)
{
    if (a1 == 0) {
        VEC4 pos = DAT_00481a60;
        se_call__FUiUiPfUiScUc(0x90c00, 2977, pos.f, 0, 0, 0);
        se_call__FUiUiPfUiScUc(0x270c00, 2976, 0, 0, 0, 0);
        void *q = DAT_004c464c;
        *(unsigned int *)((char *)q + 0x304) |= 0x100000;
        *(unsigned int *)((char *)q + 0xc04) |= 0x100000;
        Torch_SE_Controler_0ba__Fi(a1);
        return;
    }
    VEC4 pos = DAT_00481a70;
    se_call__FUiUiPfUiScUc(0x90c00, 2977, pos.f, 4, 0, 0);
    if (DAT_004f573e == 5) {
        area_jump_req_set__9classAREAFUcUsUcUc(&DAT_004ea0d0, 4, 15, 0, 255);
        Se_kill__FUiUi(0x90c00, 2977);
    }
    Torch_SE_Controler_0ba__Fi(a1);
}
