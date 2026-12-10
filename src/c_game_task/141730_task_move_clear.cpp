// Recovered from c_game_task.cpp: task_move_clear at 0x141730, 1088 bytes.
// group3 clean C

#ifndef RECOVERED_TASK_MOVE_CLEAR_CPP
#define RECOVERED_TASK_MOVE_CLEAR_CPP

// classGAME_TASK::task_move_clear at 0x141730, 1088 bytes (c_game_task.cpp).
// Leaves the current area. Mode 2 (area exit): fades out, waits for the
// music and fade, stores the world and saves, then plays the movie. Other
// modes (game over or area clear): fades the message and sound out, waits
// for background loading and the music, reloads the next area's resources
// (queueing its file for streaming) and, once everything is idle, restarts
// the game task and saves.

class classAUDIENCE {
public:
    void blur_reset();
};
class classFADE_TASK {
public:
    void fade_out(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
    unsigned int fade_check();
};
class classBGM_TASK {
public:
    int bgm_play_ck_all();
    int bgm_fade_ck_all();
};
class classENEMY_MAN {
public:
    void unit_unlink_model_check(int flag);
};
class classWEAPON_MAN {
public:
    void store_world(void);
};
class classSAVEDATA {
public:
    void Save_SaveData(void);
};
class classMODEL_BASE {
public:
    void parts_disp_auto();
};
class classMESSAGE {
public:
    void queue_update(short, unsigned char);
};
class classFREE_MAN {
public:
    int background_load_main();
};
class classRESOURCE {
public:
    void init(unsigned char);
};

class classGAME_TASK {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char m3;
    unsigned char _pad_4[0xc];
    classMODEL_BASE *mpModel0;      // +0x10
    unsigned char _pad_14[0x2230 - 0x14];
    classMODEL_BASE *mpModel1;      // +0x2230
    void task_move_clear();
    void bgm_clear_sub();
    void movie_play_wait();
    void game_over_fade_set(int);
};

extern classAUDIENCE DAT_004fe920;
extern classFADE_TASK DAT_00503b40;
extern classBGM_TASK DAT_00555680;
extern classENEMY_MAN DAT_004e7ce0;
extern classWEAPON_MAN DAT_005558d0;
extern classSAVEDATA DAT_00551c00;
extern classMESSAGE DAT_004f0830;
extern classFREE_MAN DAT_00551140;
extern classRESOURCE DAT_004bf9c0;
extern unsigned int DAT_004be2d0;
extern short DAT_004be2de;
extern unsigned short DAT_004be2e8;
extern unsigned short DAT_004be2ea;
extern unsigned char DAT_004be2f9;
extern unsigned char DAT_004be305;
extern unsigned char DAT_004ea14b;
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004ea184;
extern unsigned int DAT_004ea188;
extern unsigned int DAT_004ea18c;
extern unsigned int DAT_004ea190;
extern unsigned int DAT_004ea194;
struct BG_LOAD_QUEUE {
    unsigned short mNum;            // +0x0
    unsigned char mFlag[16];        // +0x2
    unsigned short mId[16];         // +0x12
};

extern BG_LOAD_QUEUE DAT_0055134c;

// The original keeps these as statics of the function.
extern signed char DAT_004b1bb0 __attribute__((section(".sdata")));
extern unsigned int DAT_004b1bac __attribute__((section(".sdata")));

unsigned int Get_area_fileid(unsigned short);
void secall_clear(unsigned char);

void classGAME_TASK::task_move_clear()
{
    unsigned short id;

    if (!DAT_004b1bb0) {
        DAT_004b1bac = DAT_004be2d0;
        DAT_004b1bb0 = 1;
    }
    if (m2 == 2) {
        switch (m3) {
        case 0:
            m3++;
            DAT_004be305 = 0;
            DAT_004be2ea = DAT_004be2e8;
            DAT_004fe920.blur_reset();
            bgm_clear_sub();
            if (!(DAT_004ea16c & 0x40000000)) {
                DAT_00503b40.fade_out(30, 0, 0x40000, 255, 0xfffffd);
            }
            break;
        case 1:
            if (DAT_004be2de >= 0 && DAT_00555680.bgm_play_ck_all()) {
                break;
            }
            if (DAT_00555680.bgm_fade_ck_all()) {
                break;
            }
            if (DAT_00503b40.fade_check()) {
                break;
            }
            DAT_004ea14b = 0;
            DAT_004ea16c &= ~0x20000;
            DAT_004ea188 &= 0x9e7fff;
            DAT_004ea184 = DAT_004ea188 | DAT_004ea18c | DAT_004ea190 | DAT_004ea194;
            DAT_004e7ce0.unit_unlink_model_check(1);
            DAT_005558d0.store_world();
            m1 = 0;
            m2 = 1;
            DAT_00551c00.Save_SaveData();
            if (mpModel0) {
                mpModel0->parts_disp_auto();
            }
            if (mpModel1) {
                mpModel1->parts_disp_auto();
            }
            movie_play_wait();
            break;
        }
    } else {
        switch (m3) {
        case 0:
            m3++;
            DAT_004be305 = 0;
            DAT_004b1bac = 0;
            if (!(DAT_004ea16c & 0x40000000)) {
                DAT_004f0830.queue_update(-1, 255);
                game_over_fade_set(0);
            }
            bgm_clear_sub();
            if (!(DAT_004ea16c & 0x800) || (DAT_004be2f9 != 2 && DAT_004be2f9 != 8)) {
                secall_clear(1);
            }
        case 1:
            if (DAT_00551140.background_load_main() > 0) {
                break;
            }
            if (DAT_00555680.bgm_fade_ck_all()) {
                break;
            }
            m3++;
            DAT_0055134c.mNum = 0;
            if (m2 == 3) {
                DAT_004ea16c &= ~0x20000;
                m0 = 1;
                m1 = 3;
                m2 = 0;
                m3 = 0;
                break;
            }
        case 2:
            m3++;
            DAT_004bf9c0.init(1);
            if (!(Get_area_fileid(DAT_004be2ea) & 0xf00)) {
                id = Get_area_fileid(DAT_004be2ea);
                if (DAT_0055134c.mNum < 16) {
                    BG_LOAD_QUEUE *q = &DAT_0055134c;
                    q->mFlag[q->mNum] = 0;
                    q->mId[q->mNum++] = id;
                }
            }
        case 3:
            if (DAT_00551140.background_load_main() == 0 && DAT_00503b40.fade_check() == 0 &&
                DAT_00555680.bgm_fade_ck_all() == 0) {
                DAT_004ea16c &= ~0x20000;
                m0 = 1;
                m1 = 3;
                m2 = 0;
                m3 = 0;
                DAT_00551c00.Save_SaveData();
                movie_play_wait();
            }
            break;
        }
    }
}

#endif
