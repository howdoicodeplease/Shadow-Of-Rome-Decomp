// Briefing_task_main  0x336a90  (76 bytes)  from c_briefing_task.cpp
// Task entry for the Briefing screen: clears the first four bytes of the task
// object at 0x00558550, then runs the object's main_loop and classTASK::sleep(1)
// in an endless loop.  Each zeroed byte is written through the exported address
// (MWCC rematerialises `lui at` for every store, which is retail's shape); the
// main_loop and sleep calls take the object and the global classTASK.
//
// `lui 0x56 / addiu -0x7ab0` for the base resolves to 0x00558550 because the
// immediate is sign-extended.

extern unsigned char DAT_00558550;
extern unsigned char DAT_004bd720;
extern "C" void main_loop__18classBRIEFING_TASKFv(void *);
extern "C" void sleep__9classTASKFUc(void *, unsigned char);

void Briefing_task_main()
{
    *(unsigned char *)(&DAT_00558550 + 0) = 0;
    *(unsigned char *)(&DAT_00558550 + 1) = 0;
    *(unsigned char *)(&DAT_00558550 + 2) = 0;
    *(unsigned char *)(&DAT_00558550 + 3) = 0;
    while (1) {
        main_loop__18classBRIEFING_TASKFv(&DAT_00558550);
        sleep__9classTASKFUc(&DAT_004bd720, 1);
    }
}
