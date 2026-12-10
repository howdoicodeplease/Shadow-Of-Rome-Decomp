// Recovered from c_battle_select_task.cpp: main_loop at 0x3f70f0, 292 bytes.
// big10 clean C

#ifndef RECOVERED_MAIN_LOOP_CPP
#define RECOVERED_MAIN_LOOP_CPP

class classTASK {
public:
    void chain(void *func);
};

class classBATTLE_SELECT_TASK {
public:
    unsigned char mMode;            // +0x0
    unsigned char mStep;            // +0x1
    unsigned char mRno2;            // +0x2
    unsigned char mRno3;            // +0x3
    void main_loop(void);
    void task_init(void);
    void task_move(void);
};

extern unsigned int DAT_004ea170[5];
extern unsigned int DAT_004ea184[5];
extern unsigned char DAT_00551413;
extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be304;
extern classTASK DAT_004bd720;

void Title_task_main(void);
void Game_main(void);

void classBATTLE_SELECT_TASK::main_loop(void)
{
    int i;

    switch (mMode) {
    case 0:
        task_init();
        break;
    case 1:
        task_move();
        break;
    default:
        mMode = 0;
        mStep = 0;
        mRno2 = 0;
        mRno3 = 0;
        for (i = 0; i < 5; i++) {
            DAT_004ea184[i] = 0;
            DAT_004ea170[i] = 0;
        }
        DAT_00551413 |= 0x2e;
        switch (DAT_004be2f8) {
        case 0:
            DAT_004bd720.chain((void *)Title_task_main);
            break;
        case 3:
        default:
            DAT_004bd720.chain((void *)Game_main);
            break;
        }
        break;
    }
}

#endif
