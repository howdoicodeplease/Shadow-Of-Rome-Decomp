// Mission_demo_task_main  0x2ed3c0  (76 bytes)  from c_mission_demo_task.cpp
// Task entry for the Mission screen: clears the first four bytes of the task
// object at 0x00550120, then runs the object's main_loop and classTASK::sleep(1)
// in an endless loop.  Each zeroed byte is written through the exported address
// (MWCC rematerialises `lui at` for every store, which is retail's shape); the
// main_loop and sleep calls take the object and the global classTASK.
//
// `lui 0x55 / addiu 0x120` for the base resolves to 0x00550120 because the
// immediate is sign-extended.

extern unsigned char DAT_00550120;
extern unsigned char DAT_004bd720;
extern "C" void main_loop__22classMISSION_DEMO_TASKFv(void *);
extern "C" void sleep__9classTASKFUc(void *, unsigned char);

void Mission_demo_task_main()
{
    *(unsigned char *)(&DAT_00550120 + 0) = 0;
    *(unsigned char *)(&DAT_00550120 + 1) = 0;
    *(unsigned char *)(&DAT_00550120 + 2) = 0;
    *(unsigned char *)(&DAT_00550120 + 3) = 0;
    while (1) {
        main_loop__22classMISSION_DEMO_TASKFv(&DAT_00550120);
        sleep__9classTASKFUc(&DAT_004bd720, 1);
    }
}
