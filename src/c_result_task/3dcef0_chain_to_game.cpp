// Recovered from c_result_task.cpp: chain_to_game at 0x3dcef0, 488 bytes.
// chain_to_game

#ifndef RECOVERED_CHAIN_TO_GAME_CPP
#define RECOVERED_CHAIN_TO_GAME_CPP

// Recovered from result.cpp: classRESULT_TASK::chain_to_game at 0x3dcef0,
// 488 bytes. Leaves the result screen. It clears the sound volumes and
// fades out, and once the fade is done resets the task and picks the next
// mode: after the last mode it goes on to mode 9; otherwise it clears two
// tables of five words and, unless the result flag says to go to mode 10,
// looks the finished stage up in a table of (stage, next stage) pairs,
// ended by -1, going to the story (mode 7) with the next stage, or to mode
// 3 when the stage is not in the table. Then it draws the result image.

class classFADE_TASK;

class classRESULT_TASK {
public:
    unsigned char mRno0;           // +0x00
    unsigned char mRno1;           // +0x01
    unsigned char mRno2;           // +0x02
    unsigned char mRno3;           // +0x03
    unsigned char _pad_4[6];
    short mTimer;                  // +0x0a
    unsigned char _pad_c[0xc8 - 0xc];
    unsigned int mFlag;            // +0xc8
    void chain_to_game(void);
};

extern classFADE_TASK DAT_00503b40;
extern unsigned char DAT_004be2f8;
extern signed char DAT_004be2ff;
extern signed char DAT_004be300;
extern unsigned char DAT_004be318;
extern int DAT_004ea170[5];
extern int DAT_004ea184[5];

extern "C" void sevol_clear(void);
extern "C" int fade_out(classFADE_TASK *, unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
extern "C" unsigned int fade_check(classFADE_TASK *);
extern "C" void result_img_entry(classRESULT_TASK *);

void classRESULT_TASK::chain_to_game(void)
{
    signed char chain_story_task_tbl[25] = {
        14, 12, 15, 13, 28, 14, 6, 15, 33, 16, 8, 17,
        18, 18, 38, 19, 19, 20, 10, 21, 45, 22, 12, 23, -1,
    };
    int cnt;

    switch (mRno2) {
    case 0:
        sevol_clear();
        mRno2 = 1;
        fade_out(&DAT_00503b40, 30, 0, 0, 255, 0xfffffd);
    case 1:
        if (fade_check(&DAT_00503b40)) {
            break;
        }
        mRno0 = 2;
        mRno1 = 0;
        mRno2 = 0;
        mRno3 = 0;
        mTimer = 0;
        if (DAT_004be318 == 6) {
            DAT_004be2f8 = 9;
            break;
        }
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
        if (DAT_004be318 == 6) {
            DAT_004be2f8 = 9;
            break;
        }
        if (!(mFlag & 0x20)) {
            cnt = 0;
            do {
                if (DAT_004be2ff == chain_story_task_tbl[cnt++]) {
                    DAT_004be2f8 = 7;
                    DAT_004be300 = chain_story_task_tbl[cnt];
                    break;
                }
            } while (chain_story_task_tbl[++cnt] >= 0);
            if (chain_story_task_tbl[cnt] < 0) {
                DAT_004be2f8 = 3;
            }
        } else {
            DAT_004be2f8 = 10;
        }
        break;
    }
    result_img_entry(this);
}

#endif
