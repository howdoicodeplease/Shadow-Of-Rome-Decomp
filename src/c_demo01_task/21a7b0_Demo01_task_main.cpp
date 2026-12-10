// Demo01_task_main  0x21a7b0  (76 bytes)  from c_demo01_task.cpp
// Task entry for the Demo01 screen: clears the first four bytes of the task
// object at 0x00503b10, then runs the object's main_loop and classTASK::sleep(1)
// in an endless loop.  Each zeroed byte is written through the exported address
// (MWCC rematerialises `lui at` for every store, which is retail's shape); the
// main_loop and sleep calls take the object and the global classTASK.
//
// `lui 0x50 / addiu 0x3b10` for the base resolves to 0x00503b10 because the
// immediate is sign-extended.

extern unsigned char DAT_00503b10;
extern unsigned char DAT_004bd720;
extern "C" void main_loop__16classDEMO01_TASKFv(void *);
extern "C" void sleep__9classTASKFUc(void *, unsigned char);

void Demo01_task_main()
{
    *(unsigned char *)(&DAT_00503b10 + 0) = 0;
    *(unsigned char *)(&DAT_00503b10 + 1) = 0;
    *(unsigned char *)(&DAT_00503b10 + 2) = 0;
    *(unsigned char *)(&DAT_00503b10 + 3) = 0;
    while (1) {
        main_loop__16classDEMO01_TASKFv(&DAT_00503b10);
        sleep__9classTASKFUc(&DAT_004bd720, 1);
    }
}
