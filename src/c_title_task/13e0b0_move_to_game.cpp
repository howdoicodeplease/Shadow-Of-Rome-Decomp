// Recovered from c_title_task.cpp: move_to_game at 0x13e0b0, 704 bytes.
// classTITLE_TASK::move_to_game; case labels inside if blocks, file_load inline

#ifndef RECOVERED_MOVE_TO_GAME_CPP
#define RECOVERED_MOVE_TO_GAME_CPP

class classBGM_TASK;
class classFADE_TASK;
class classFREE_MAN;
struct CMS_BGM_STREAM;

class classTITLE_TASK {
public:
    unsigned char mRno0;       // +0x0
    unsigned char mRno1;       // +0x1
    unsigned char mRno2;       // +0x2
    unsigned char mRno3;       // +0x3
    unsigned char _pad_4[12];
    unsigned char *mpSel;      // +0x10
    unsigned char _pad_14[8];
    short m1c;                 // +0x1c
    void move_to_game(void);
};

extern unsigned char DAT_00555680[];
extern unsigned char DAT_00503b40[];
extern unsigned char DAT_00551140[];
extern CMS_BGM_STREAM *DAT_004be2d0;
extern unsigned char *DAT_004ecd44;
extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be2f4;
extern unsigned char DAT_004be2f7;

extern "C" void game_sys_init(classTITLE_TASK *, unsigned char);
extern "C" int fade_out(classFADE_TASK *, unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
extern "C" void bgm_play_end_all(classBGM_TASK *, int, float);
extern "C" unsigned int Dvd_load_sub_end_check(CMS_BGM_STREAM *);
int Get_player_fileid(unsigned char, unsigned char);
int Get_stage_fileid(unsigned short);
extern "C" int free_man_sort(classFREE_MAN *, unsigned char *, int, int, int);
extern "C" unsigned char *free_mem_load(classFREE_MAN *, int, char *, unsigned char);
extern "C" unsigned int fade_check(classFADE_TASK *);
extern "C" void title_trans(classTITLE_TASK *, unsigned char, unsigned char);

inline int file_load(int id)
{
    int ret = -1;

    if (id >= 0) {
        free_man_sort((classFREE_MAN *)DAT_00551140, DAT_004ecd44, id, 1, 1);
        if (free_mem_load((classFREE_MAN *)DAT_00551140, id, 0, 0)) {
            ret = 0;
        }
    }
    return ret;
}

void classTITLE_TASK::move_to_game(void)
{
    switch (mRno2) {
    case 0:
        game_sys_init(this, 0);
        mRno2 = 1;
        fade_out((classFADE_TASK *)DAT_00503b40, 300, 0, 0, 0, 0xfffffd);
        bgm_play_end_all((classBGM_TASK *)DAT_00555680, 1, 0.5f);
        mRno2 = 5;
        break;
    case 1:
        if (!Dvd_load_sub_end_check(DAT_004be2d0)) {
            break;
        }
        mRno2 = 2;
        if (file_load(Get_player_fileid(mpSel[6], 0)) >= 0) {
    case 2:
            if (!Dvd_load_sub_end_check(DAT_004be2d0)) {
                break;
            }
        }
        mRno2 = 3;
        if ((*(unsigned short *)(mpSel + 6) >> 4) == 1) {
            if (file_load(513) >= 0) {
    case 3:
                if (!Dvd_load_sub_end_check(DAT_004be2d0)) {
                    break;
                }
            }
        }
        mRno2 = 4;
        if (file_load(Get_stage_fileid(*(unsigned short *)mpSel >> 4)) >= 0) {
    case 4:
            if (!Dvd_load_sub_end_check(DAT_004be2d0)) {
                break;
            }
        }
        mRno2 = 5;
    case 5:
        if (!fade_check((classFADE_TASK *)DAT_00503b40)) {
            DAT_004be2f8 = 3;
            mRno0 = 2;
            mRno1 = 0;
            mRno2 = 0;
            mRno3 = 0;
            m1c = 0;
            DAT_004be2f7 = DAT_004be2f4;
        }
        break;
    }
    title_trans(this, 0, 0);
}

#endif
