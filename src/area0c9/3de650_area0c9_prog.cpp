// area0c9_prog  0x3de650  (192 bytes)  from area0c9.cpp
// area0c9_prog.  A zero update runs area0c9_init.  Otherwise, for the short at
// 0x4be2e0 == 1, it compares scene_set_num_get(0x4e7ce0, 1) with
// scene_kill_cnt_get(0x4e7ce0, 1): equal raises 0x8000 of 0x4ea16c after
// secall_clear(1), unequal updates the torch 0c9/49 controller; either way it
// ends with area0c9_ship_main.
//
// Note the set-count call comes first (retail's s0) and the kill-count call
// second (v0).

class classAREA {
};

extern unsigned char DAT_004e7ce0[];
extern short DAT_004be2e0;
extern unsigned int DAT_004ea16c;

extern "C" void area0c9_init__FP9classAREAi(classAREA *, int);
extern "C" int scene_set_num_get__14classENEMY_MANFi(void *, int);
extern "C" int scene_kill_cnt_get__14classENEMY_MANFi(void *, int);
extern "C" void secall_clear__FUc(unsigned char);
extern "C" void Torch_SE_Controler_0c9_49__Fi(int);
extern "C" void area0c9_ship_main__FP9classAREA(classAREA *);

void area0c9_prog(classAREA *p, int a1)
{
    if (a1 == 0) {
        area0c9_init__FP9classAREAi(p, a1);
        return;
    }
    switch (DAT_004be2e0) {
    case 1:
        if (scene_set_num_get__14classENEMY_MANFi(DAT_004e7ce0, 1) ==
            scene_kill_cnt_get__14classENEMY_MANFi(DAT_004e7ce0, 1)) {
            secall_clear__FUc(1);
            DAT_004ea16c |= 0x8000;
        } else {
            Torch_SE_Controler_0c9_49__Fi(a1);
        }
        area0c9_ship_main__FP9classAREA(p);
        break;
    }
}
