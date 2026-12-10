// area045_prog  0x3179f0  (640 bytes)  from area045.cpp
// area045_prog.  A zero update resets the lock-on check model and the kill
// floor, then dispatches on the short at 0x4be2e0: case 0 maps the scene
// number at 0x552505 into the six-bit field 20..25 of 0x552234 (clearing it when
// the scene moves below 22, or clearing bit 25 when a fresh 22 is entered);
// case 1 fires se_call(0x230c00, 1104, ...), sets the COLOSSEUM battle mode 6
// and writes 2 to 0x4e7e9f/0x4e7ea0.  A non-zero update only handles case 1: it
// runs battle_ctrl and, when the scene kill count equals the set count, raises
// 0x8000 of 0x4ea16c and calls Se_kill(0x230c00, 1104).
//
// Both switches must be the last statement of an if/else arm so every break
// lands directly on the epilogue.  The scene mask is six separate statements
// over a volatile flag (MWCC would otherwise fold them into one mask), and the
// second scene read is a local reused by the else-if.  COLOSSEUM lives at
// 0x55f830; the kill-floor float tables are at 0x46a650/0x46a660.

class classAREA {
};

extern unsigned char DAT_004e7080[];
extern unsigned char DAT_0046a650[];
extern unsigned char DAT_0046a660[];
extern unsigned char DAT_0055f830[];
extern unsigned char DAT_004e7ce0[];
extern unsigned char DAT_004e7e9f;
extern unsigned char DAT_004e7ea0;
extern unsigned char DAT_00552504;
extern volatile unsigned char DAT_00552505;
extern volatile unsigned int DAT_00552234;
extern short DAT_004be2e0;
extern unsigned int DAT_004ea16c;

extern "C" void pl_check_model_set__15classLOCKON_MANFi(void *, int);
extern "C" void Kill_floor_set__FPfPfi(float *, float *, int);
extern "C" void se_call__FUiUiPfUiScUc(unsigned int, unsigned int, float *,
                                       unsigned int, signed char,
                                       unsigned char);
extern "C" void battle_ctrl_set__14classCOLOSSEUMFi(void *, int);
extern "C" void battle_ctrl__14classCOLOSSEUMFv(void *);
extern "C" int scene_kill_cnt_get__14classENEMY_MANFi(void *, int);
extern "C" int scene_set_num_get__14classENEMY_MANFi(void *, int);
extern "C" void Se_kill__FUiUi(unsigned int, unsigned int);

void area045_prog(classAREA *p, int a1)
{
    if (a1 == 0) {
        pl_check_model_set__15classLOCKON_MANFi(DAT_004e7080, 0);
        Kill_floor_set__FPfPfi((float *)DAT_0046a650,
                               (float *)DAT_0046a660, 0);
        switch (DAT_004be2e0) {
        case 0:
            if (DAT_00552505 == 22) {
                DAT_00552234 |= 0x00100000;
            }
            unsigned char scene = DAT_00552505;
            if (scene < 22) {
                DAT_00552505 = 22;
                DAT_00552504 = 1;
                DAT_00552234 &= ~0x00100000;
                DAT_00552234 &= ~0x00200000;
                DAT_00552234 &= ~0x00400000;
                DAT_00552234 &= ~0x00800000;
                DAT_00552234 &= ~0x01000000;
                DAT_00552234 &= ~0x02000000;
            } else if (scene == 22 && DAT_00552504 <= 0) {
                DAT_00552504 = 1;
                DAT_00552234 &= ~0x02000000;
            }
            break;
        case 1:
            se_call__FUiUiPfUiScUc(0x230c00, 1104, 0, 0, 0, 0);
            battle_ctrl_set__14classCOLOSSEUMFi(DAT_0055f830, 6);
            DAT_004e7e9f = 2;
            DAT_004e7ea0 = 2;
            break;
        }
    } else {
        switch (DAT_004be2e0) {
        case 0:
            break;
        case 1:
            battle_ctrl__14classCOLOSSEUMFv(DAT_0055f830);
            if (scene_kill_cnt_get__14classENEMY_MANFi(DAT_004e7ce0, 1) ==
                scene_set_num_get__14classENEMY_MANFi(DAT_004e7ce0, 1)) {
                DAT_004ea16c |= 0x8000;
                Se_kill__FUiUi(0x230c00, 1104);
            }
            break;
        }
    }
}
