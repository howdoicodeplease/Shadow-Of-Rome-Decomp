// Subtitle_task_main  0x3641e0  (76 bytes)  from c_subtitle_task.cpp
// Task entry for the Subtitle screen: clears the first four bytes of the task
// object at 0x0055f810, then runs the object's main_loop and classTASK::sleep(1)
// in an endless loop.  Each zeroed byte is written through the exported address
// (MWCC rematerialises `lui at` for every store, which is retail's shape); the
// main_loop and sleep calls take the object and the global classTASK.
//
// `lui 0x56 / addiu -0x7f0` for the base resolves to 0x0055f810 because the
// immediate is sign-extended.

extern unsigned char DAT_0055f810;
extern unsigned char DAT_004bd720;
extern "C" void main_loop__18classSUBTITLE_TASKFv(void *);
extern "C" void sleep__9classTASKFUc(void *, unsigned char);

void Subtitle_task_main()
{
    *(unsigned char *)(&DAT_0055f810 + 0) = 0;
    *(unsigned char *)(&DAT_0055f810 + 1) = 0;
    *(unsigned char *)(&DAT_0055f810 + 2) = 0;
    *(unsigned char *)(&DAT_0055f810 + 3) = 0;
    while (1) {
        main_loop__18classSUBTITLE_TASKFv(&DAT_0055f810);
        sleep__9classTASKFUc(&DAT_004bd720, 1);
    }
}
