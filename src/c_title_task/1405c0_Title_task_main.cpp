// Title_task_main  0x1405c0  (200 B)  from title_task.cpp
// Clears the four state bytes at 0x4c4570..0x4c4573, clears bit 30 of
// 0x4ea16c, then loops forever dispatching state 0 -> task_init, 1 ->
// task_move, else task_exit (all on 0x4c4570), followed by
// func_12e190(0x4bd720, 1).  Verified byte-exact.

extern unsigned char DAT_004c4570;
extern unsigned char DAT_004c4571;
extern unsigned char DAT_004c4572;
extern unsigned char DAT_004c4573;
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_004bd720;
extern "C" void task_init(void *);
extern "C" void task_move(void *);
extern "C" void task_exit(void *);
extern "C" void func_12e190(void *, int);

void Title_task_main()
{
    DAT_004c4570 = 0;
    DAT_004c4571 = 0;
    DAT_004c4572 = 0;
    DAT_004c4573 = 0;
    DAT_004ea16c &= 0xbfffffff;
    for (;;) {
        switch (DAT_004c4570) {
        case 0:
            task_init((void *)&DAT_004c4570);
            break;
        case 1:
            task_move((void *)&DAT_004c4570);
            break;
        default:
            task_exit((void *)&DAT_004c4570);
            break;
        }
        func_12e190((void *)&DAT_004bd720, 1);
    }
}
