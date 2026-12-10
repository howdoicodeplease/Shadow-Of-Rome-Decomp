// Omake_task_main  0x3fc430  (76 bytes)  from c_omake_task.cpp
// Task entry for the Omake screen: clears the first four bytes of the task
// object at 0x00569330, then runs the object's main_loop and classTASK::sleep(1)
// in an endless loop.  Each zeroed byte is written through the exported address
// (MWCC rematerialises `lui at` for every store, which is retail's shape); the
// main_loop and sleep calls take the object and the global classTASK.
//
// `lui 0x57 / addiu -0x6cd0` for the base resolves to 0x00569330 because the
// immediate is sign-extended.

extern unsigned char DAT_00569330;
extern unsigned char DAT_004bd720;
extern "C" void main_loop__15classOMAKE_TASKFv(void *);
extern "C" void sleep__9classTASKFUc(void *, unsigned char);

void Omake_task_main()
{
    *(unsigned char *)(&DAT_00569330 + 0) = 0;
    *(unsigned char *)(&DAT_00569330 + 1) = 0;
    *(unsigned char *)(&DAT_00569330 + 2) = 0;
    *(unsigned char *)(&DAT_00569330 + 3) = 0;
    while (1) {
        main_loop__15classOMAKE_TASKFv(&DAT_00569330);
        sleep__9classTASKFUc(&DAT_004bd720, 1);
    }
}
