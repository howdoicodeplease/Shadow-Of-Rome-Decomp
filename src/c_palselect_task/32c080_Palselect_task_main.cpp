// Palselect_task_main  0x32c080  (96 bytes)  from c_palselect_task.cpp
// Palselect_task_main.  Clears the four byte members of the PAL select task
// object at 0x558460, then loops: raise bit 12 of the global flag word at
// 0x4ea168, run the task's main_loop over the object, and sleep one tick.
//
// The object is at 0x558460, not 0x568460: retail's `lui a0,0x56` is followed by
// `addiu a0,a0,-31648` (0x56<<16 - 0x7ba0).  Likewise the flag word is 0x4ea168
// (`lui at,0x4f` + `-24216`), not 0x4fa168.  The four byte clears are separate
// unsigned char globals so MWCC emits one `lui at`/`sb` pair each, as retail does.

extern "C" void main_loop__19classPALSELECT_TASKFv(void *);
extern "C" void sleep__9classTASKFUc(void *, unsigned char);

extern unsigned char DAT_00558460;
extern unsigned char DAT_00558461;
extern unsigned char DAT_00558462;
extern unsigned char DAT_00558463;
extern int DAT_004ea168;
extern unsigned char DAT_004bd720[];

void Palselect_task_main()
{
    DAT_00558460 = 0;
    DAT_00558461 = 0;
    DAT_00558462 = 0;
    DAT_00558463 = 0;
    while (1) {
        DAT_004ea168 |= 0x1000;
        main_loop__19classPALSELECT_TASKFv(&DAT_00558460);
        sleep__9classTASKFUc(DAT_004bd720, 1);
    }
}
