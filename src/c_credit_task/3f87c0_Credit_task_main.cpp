// Credit_task_main  0x3f87c0  (76 bytes)  from c_credit_task.cpp
// Task entry for the Credit screen: clears the first four bytes of the task
// object at 0x00569090, then runs the object's main_loop and classTASK::sleep(1)
// in an endless loop.  Each zeroed byte is written through the exported address
// (MWCC rematerialises `lui at` for every store, which is retail's shape); the
// main_loop and sleep calls take the object and the global classTASK.
//
// `lui 0x57 / addiu -0x6f70` for the base resolves to 0x00569090 because the
// immediate is sign-extended.

extern unsigned char DAT_00569090;
extern unsigned char DAT_004bd720;
extern "C" void main_loop__16classCREDIT_TASKFv(void *);
extern "C" void sleep__9classTASKFUc(void *, unsigned char);

void Credit_task_main()
{
    *(unsigned char *)(&DAT_00569090 + 0) = 0;
    *(unsigned char *)(&DAT_00569090 + 1) = 0;
    *(unsigned char *)(&DAT_00569090 + 2) = 0;
    *(unsigned char *)(&DAT_00569090 + 3) = 0;
    while (1) {
        main_loop__16classCREDIT_TASKFv(&DAT_00569090);
        sleep__9classTASKFUc(&DAT_004bd720, 1);
    }
}
