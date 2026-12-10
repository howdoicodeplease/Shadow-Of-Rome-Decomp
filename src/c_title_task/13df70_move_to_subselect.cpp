// Recovered from c_title_task.cpp: move_to_subselect at 0x13df70, 316 bytes.
// move_to_subselect

#ifndef RECOVERED_MOVE_TO_SUBSELECT_CPP
#define RECOVERED_MOVE_TO_SUBSELECT_CPP

// classTITLE_TASK::move_to_subselect at 0x13df70 (316 bytes, c_title_task.cpp).

class classBGM_TASK;
class classFADE_TASK;

class classTITLE_TASK {
public:
    unsigned char mRno0;       // +0x0
    unsigned char mRno1;       // +0x1
    unsigned char mRno2;       // +0x2
    unsigned char mRno3;       // +0x3
    unsigned char _pad_4[28];
    unsigned char mMenu;       // +0x20
    void move_to_subselect(unsigned char jump_id);
};

extern unsigned char DAT_00503b40[];
extern unsigned char DAT_00555680[];
extern unsigned char DAT_004be2f8;

extern "C" int fade_out(classFADE_TASK *, unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
extern "C" void bgm_play_end_all(classBGM_TASK *, int, float);
extern "C" int bgm_fade_ck_all(classBGM_TASK *);
extern "C" unsigned int fade_check(classFADE_TASK *);
extern "C" void title_trans(classTITLE_TASK *, unsigned char, unsigned char);

void classTITLE_TASK::move_to_subselect(unsigned char jump_id)
{
    switch (mRno2) {
    case 0:
        mRno2 = 1;
        fade_out((classFADE_TASK *)DAT_00503b40, 30, 0, 0, 255, 0xfffffd);
        if (jump_id != 11)
            bgm_play_end_all((classBGM_TASK *)DAT_00555680, 1, 0.5f);
    case 1:
        if (!bgm_fade_ck_all((classBGM_TASK *)DAT_00555680) && !fade_check((classFADE_TASK *)DAT_00503b40)) {
            mRno0 = 2;
            mRno1 = 0;
            mRno2 = 0;
            mRno3 = 0;
            DAT_004be2f8 = jump_id;
            switch (jump_id) {
            case 12:
                mMenu = 6;
                break;
            case 9:
                mMenu = 4;
                break;
            case 11:
                mMenu = 5;
                break;
            }
        }
        break;
    }
    title_trans(this, 0, 0);
}

#endif
