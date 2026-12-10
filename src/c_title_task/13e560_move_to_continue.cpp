// Recovered from c_title_task.cpp: move_to_continue at 0x13e560, 336 bytes.
// move_to_continue

#ifndef RECOVERED_MOVE_TO_CONTINUE_CPP
#define RECOVERED_MOVE_TO_CONTINUE_CPP

// classTITLE_TASK::move_to_continue at 0x13e560 (336 bytes, c_title_task.cpp).

class classBGM_TASK;
class classFADE_TASK;
class classSAVELOAD;

class classTITLE_TASK {
public:
    unsigned char mRno0;       // +0x0
    unsigned char mRno1;       // +0x1
    unsigned char mRno2;       // +0x2
    unsigned char mRno3;       // +0x3
    unsigned char _pad_4[33];
    unsigned char m25;         // +0x25
    void move_to_continue(void);
};

extern unsigned char DAT_00555680[];
extern unsigned char DAT_00503b40[];
extern unsigned char DAT_00558580[];
extern unsigned char DAT_004be304;
extern unsigned char DAT_004be307;
extern unsigned char DAT_00559ee8;
extern unsigned char DAT_004ea14b;
extern unsigned char DAT_005528c3;

extern "C" void continue_data_set(classSAVELOAD *);
extern "C" void bgm_play_end_all(classBGM_TASK *, int, float);
extern "C" int fade_out(classFADE_TASK *, unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
extern "C" int bgm_fade_ck_all(classBGM_TASK *);
extern "C" unsigned int fade_check(classFADE_TASK *);
extern "C" void game_sys_init(classTITLE_TASK *, unsigned char);
extern "C" int fade_in(classFADE_TASK *, unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
extern "C" void title_trans(classTITLE_TASK *, unsigned char, unsigned char);

void classTITLE_TASK::move_to_continue(void)
{
    switch (mRno2) {
    case 0:
        mRno2 = 1;
        DAT_004be307 = 1;
        continue_data_set((classSAVELOAD *)DAT_00558580);
        DAT_004be304 = DAT_00559ee8;
        bgm_play_end_all((classBGM_TASK *)DAT_00555680, 0, 1.0f);
        DAT_004ea14b = 1;
        fade_out((classFADE_TASK *)DAT_00503b40, 240, 0, 0, 0, 0xfffffd);
        break;
    case 1:
        if (!bgm_fade_ck_all((classBGM_TASK *)DAT_00555680) && !fade_check((classFADE_TASK *)DAT_00503b40)) {
            game_sys_init(this, 1);
            if (DAT_005528c3) {
                DAT_004ea14b = 0;
                fade_in((classFADE_TASK *)DAT_00503b40, 30, 0, 0, 255, 0xfffffd);
                mRno0 = 1;
                mRno1 = 1;
                mRno2 = 4;
                mRno3 = 3;
                m25 = 0;
            }
        }
        break;
    }
    title_trans(this, 0, 0);
}

#endif
