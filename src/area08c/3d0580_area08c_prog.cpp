// area08c_prog  0x3d0580  (216 bytes)  from area08c.cpp
// area08c_prog.  A zero update runs area08c_init.  Otherwise, while the short
// at 0x4be2e0 is zero, it moves the audience at 0x4fe920, requires the scene
// set count and kill count (both index 1) to match, then when the player work
// byte at +0x6c3 is zero grants career 17/1, clears the byte at 0x4c8a58,
// raises 0x8000 of 0x4ea16c and calls secall_clear(1).
//
// The 0x4be2e0 guard is a single-case switch so retail's `beqz body; b end`
// layout is reproduced.

class classAREA {
};

class classSAVEDATA {
};

extern unsigned char DAT_004fe920[];
extern unsigned char DAT_004e7ce0[];
extern unsigned char DAT_004e69e0[];
extern unsigned char DAT_004c8a58;
extern unsigned int DAT_004ea16c;
extern short DAT_004be2e0;
extern classSAVEDATA DAT_00551c00;

extern "C" void area08c_init__FP9classAREA(classAREA *);
extern "C" void move__13classAUDIENCEFv(void *);
extern "C" int scene_set_num_get__14classENEMY_MANFi(void *, int);
extern "C" int scene_kill_cnt_get__14classENEMY_MANFi(void *, int);
extern "C" void *get_pl_work_adr__13classWORK_MANFiPA4_f(void *, int, void *);
extern "C" void gain_career__13classSAVEDATAFii(classSAVEDATA *, int, int);
extern "C" void secall_clear__FUc(unsigned char);

void area08c_prog(classAREA *p, int a1)
{
    if (a1 == 0) {
        area08c_init__FP9classAREA(p);
        return;
    }
    switch (DAT_004be2e0) {
    case 0:
        move__13classAUDIENCEFv(DAT_004fe920);
        if (scene_set_num_get__14classENEMY_MANFi(DAT_004e7ce0, 1) !=
            scene_kill_cnt_get__14classENEMY_MANFi(DAT_004e7ce0, 1)) {
            break;
        }
        if (((unsigned char *)get_pl_work_adr__13classWORK_MANFiPA4_f(
                 DAT_004e69e0, 0, 0))[0x6c3] == 0) {
            gain_career__13classSAVEDATAFii(&DAT_00551c00, 17, 1);
        }
        DAT_004c8a58 = 0;
        DAT_004ea16c |= 0x8000;
        secall_clear__FUc(1);
        break;
    }
}
