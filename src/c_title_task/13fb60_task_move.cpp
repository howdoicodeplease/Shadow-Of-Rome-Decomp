// Recovered from c_title_task.cpp: task_move at 0x13fb60, 196 bytes.
// OpenCode recovery, verified and registered by group 1

// Recovered from c_title_task.cpp: task_move at 0x13fb60, 196 bytes.
// Title-task state dispatch on m1.
// Verified byte-exact (0 words, 196/196 bytes) 2026-12-05. Not registered.
// Build: --rodata 0x498e10; defsyms for the seven move_* helpers.

#ifndef RECOVERED_TASK_MOVE_CPP
#define RECOVERED_TASK_MOVE_CPP

class classTITLE_TASK {
public:
    unsigned char m0;               // +0x0
    unsigned char m1;               // +0x1
    void task_move(void);
};

extern "C" void move_init(classTITLE_TASK *);
extern "C" void move_main(classTITLE_TASK *);
extern "C" void move_opmovie(classTITLE_TASK *);
extern "C" void move_to_continue(classTITLE_TASK *);
extern "C" void move_cap_logo(classTITLE_TASK *);
extern "C" void move_to_game(classTITLE_TASK *);
extern "C" void move_to_subselect(classTITLE_TASK *, unsigned char);

void classTITLE_TASK::task_move(void)
{
    switch (m1) {
    case 0:
        move_init(this);
        break;
    case 1:
        move_main(this);
        break;
    case 2:
        move_opmovie(this);
        break;
    case 3:
        break;
    case 4:
        move_to_continue(this);
        break;
    case 5:
        move_cap_logo(this);
        break;
    case 6:
        move_to_game(this);
        break;
    case 7:
        move_to_subselect(this, 12);
        break;
    case 8:
        move_to_subselect(this, 9);
        break;
    case 9:
        move_to_subselect(this, 11);
        break;
    }
}

#endif
