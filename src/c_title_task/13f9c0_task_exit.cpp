// Recovered from c_title_task.cpp: task_exit at 0x13f9c0, 408 bytes.
// classTITLE_TASK::task_exit: switch 2/9/11/12/3+default, mode store before chain, real task symbols

// Recovered from c_title_task.cpp: task_exit at 0x13f9c0, 408 bytes.
// Clears the state bytes, frees the four title buffers, then chains the title
// task for the current exit mode.

#ifndef RECOVERED_TASK_EXIT_CPP
#define RECOVERED_TASK_EXIT_CPP

class classHEAP;
class classTASK;

class classTITLE_TASK {
public:
    unsigned char m0;               // +0x0
    unsigned char m1;               // +0x1
    unsigned char m2;               // +0x2
    unsigned char m3;               // +0x3
    unsigned char _pad_4[4];
    void *m8;                       // +0x8
    void *mc;                       // +0xc
    unsigned char _pad_10[4];
    void *m14;                      // +0x14
    void *m18;                      // +0x18
    void task_exit(void);
};

extern int DAT_004bd6c0;
extern int DAT_004bd720;
extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be318;

extern "C" void free(classHEAP *, void *);
extern "C" void chain(classTASK *, void *);
void Gameover_task_main(void);
void Battle_select_task_main(void);
void Omake_task_main(void);
void Credit_task_main(void);
void Game_main(void);


void classTITLE_TASK::task_exit(void)
{
    m0 = 0;
    m1 = 0;
    m2 = 0;
    m3 = 0;

    if (m14 != 0) {
        free((classHEAP *)&DAT_004bd6c0, m14);
    }
    if (m18 != 0) {
        free((classHEAP *)&DAT_004bd6c0, m18);
    }
    if (m8 != 0) {
        free((classHEAP *)&DAT_004bd6c0, m8);
    }
    if (mc != 0) {
        free((classHEAP *)&DAT_004bd6c0, mc);
    }

    switch (DAT_004be2f8) {
    case 2:
        DAT_004be318 = 0;
        chain((classTASK *)&DAT_004bd720, (void *)Gameover_task_main);
        break;
    case 9:
        DAT_004be318 = 6;
        chain((classTASK *)&DAT_004bd720, (void *)Battle_select_task_main);
        break;
    case 11:
        DAT_004be318 = 0;
        chain((classTASK *)&DAT_004bd720, (void *)Omake_task_main);
        break;
    case 12:
        DAT_004be318 = 0;
        chain((classTASK *)&DAT_004bd720, (void *)Credit_task_main);
        break;
    case 3:
    default:
        DAT_004be318 = 0;
        chain((classTASK *)&DAT_004bd720, (void *)Game_main);
        break;
    }
}

#endif
