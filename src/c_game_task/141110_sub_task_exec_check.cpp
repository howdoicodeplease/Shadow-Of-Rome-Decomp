// Recovered from c_game_task.cpp: sub_task_exec_check at 0x141110, 476 bytes.
// inline_miner clean C

#ifndef RECOVERED_SUB_TASK_EXEC_CHECK_CPP
#define RECOVERED_SUB_TASK_EXEC_CHECK_CPP

// classGAME_TASK::sub_task_exec_check (0x141110): opens a sub task (menu)
// when the game asks for one. After an area event (flag 0x800 with jump
// kind 5) the event's sub kind picks the menu and the flag is cleared;
// otherwise flags 0x2000/0x100 or the pad triggers 0x40000000/0x40 do.

class classSUB_TASK {
public:
    void exec(int no);
};

class classGAME_TASK {
public:
    static void sub_task_exec_check(void);
};

extern classSUB_TASK DAT_00550140;
extern unsigned int DAT_004bd318;
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be2f9;

void classGAME_TASK::sub_task_exec_check(void)
{
    unsigned int trg = DAT_004bd318;

    if (DAT_004ea16c & 0x800) {
        if (DAT_004be2f8 == 5) {
            switch (DAT_004be2f9) {
            case 1:
                DAT_004ea16c &= ~0x800;
                DAT_00550140.exec(6);
                break;
            case 5:
                DAT_004ea16c &= ~0x800;
                DAT_00550140.exec(9);
                break;
            case 6:
                DAT_004ea16c &= ~0x800;
                DAT_00550140.exec(1);
                break;
            case 7:
                DAT_004ea16c &= ~0x800;
                DAT_00550140.exec(10);
                break;
            case 9:
                DAT_004ea16c &= ~0x800;
                DAT_00550140.exec(4);
                break;
            }
        }
    } else if (DAT_004ea16c & 0x2000) {
        DAT_00550140.exec(7);
    } else if (DAT_004ea16c & 0x100) {
        DAT_00550140.exec(5);
    } else if (trg & 0x40000000) {
        DAT_00550140.exec(3);
    } else if (trg & 0x40) {
        DAT_00550140.exec(7);
    }
}

#endif
