// Recovered from c_complete_demo_task.cpp: chain_to_game at 0x310fe0, 440 bytes.
// chain_to_game

#ifndef RECOVERED_CHAIN_TO_GAME_CPP
#define RECOVERED_CHAIN_TO_GAME_CPP

// Recovered from complete_demo.cpp: classCOMPLETE_DEMO_TASK::chain_to_game
// at 0x310fe0, 440 bytes. Leaves the ending demo. It fades out and clears
// the sound volumes, and once the fade is done resets the task and two
// tables of five words. After the last stage it returns to the title;
// otherwise it looks the finished stage up in a table of (stage, next
// stage) pairs, ended by -1, chaining the story task with the next stage,
// and chains the game.

class classFADE_TASK;
class classTASK;

class classCOMPLETE_DEMO_TASK {
public:
    unsigned char mRno0;           // +0x00
    unsigned char mRno1;           // +0x01
    unsigned char mRno2;           // +0x02
    unsigned char mRno3;           // +0x03
    unsigned char _pad_4[6];
    short mTimer;                  // +0x0a
    void chain_to_game(void);
};

extern classFADE_TASK DAT_00503b40;
extern classTASK DAT_004bd720;
extern signed char DAT_004be2ff;
extern signed char DAT_004be300;
extern int DAT_004ea170[5];
extern int DAT_004ea184[5];

extern "C" int fade_out(classFADE_TASK *, unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
extern "C" void sevol_clear(void);
extern "C" unsigned int fade_check(classFADE_TASK *);
extern "C" void chain(classTASK *, void *);
extern "C" void Story_task_main(void);
extern "C" void Game_main(void);
extern "C" void Title_task_main(void);

void classCOMPLETE_DEMO_TASK::chain_to_game(void)
{
    signed char chain_story_task_tbl[23] = {
        14, 12, 15, 13, 28, 14, 6, 15, 33, 16, 8, 17,
        18, 18, 38, 19, 19, 20, 10, 21, 12, 23, -1,
    };
    int cnt;

    switch (mRno2) {
    case 0:
        mRno2 = 1;
        fade_out(&DAT_00503b40, 30, 0, 0, 255, 0xfffffd);
        sevol_clear();
    case 1:
        if (fade_check(&DAT_00503b40)) {
            break;
        }
        mRno0 = 0;
        mRno1 = 0;
        mRno2 = 0;
        mRno3 = 0;
        mTimer = 0;
        DAT_004ea184[0] = 0;
        DAT_004ea170[0] = 0;
        DAT_004ea184[1] = 0;
        DAT_004ea170[1] = 0;
        DAT_004ea184[2] = 0;
        DAT_004ea170[2] = 0;
        DAT_004ea184[3] = 0;
        DAT_004ea170[3] = 0;
        DAT_004ea184[4] = 0;
        DAT_004ea170[4] = 0;
        if (DAT_004be2ff != 13) {
            cnt = 0;
            do {
                if (DAT_004be2ff == chain_story_task_tbl[cnt++]) {
                    DAT_004be300 = chain_story_task_tbl[cnt];
                    chain(&DAT_004bd720, (void *)Story_task_main);
                }
                cnt++;
            } while (chain_story_task_tbl[cnt] >= 0);
            chain(&DAT_004bd720, (void *)Game_main);
        } else {
            chain(&DAT_004bd720, (void *)Title_task_main);
        }
        break;
    }
}

#endif
