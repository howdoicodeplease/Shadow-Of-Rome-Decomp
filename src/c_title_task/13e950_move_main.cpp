// Recovered from c_title_task.cpp: move_main at 0x13e950, 3376 bytes.
// classTITLE_TASK::move_main; title state machine, two jump tables

// classTITLE_TASK::move_main at 0x13e950 (c_title_task.cpp), 3376 bytes.
// Title screen state machine: logo fade, press-start wait, main menu,
// options, load/continue, difficulty select and the extra mode select.

#ifndef RECOVERED_MOVE_MAIN_CPP
#define RECOVERED_MOVE_MAIN_CPP

class classBGM_TASK;
class classFADE_TASK;
class classSAVELOAD;
class classPAD;
class classOPTION;

class classTITLE_TASK {
public:
    unsigned char mRno0;       // +0x0
    unsigned char mRno1;       // +0x1
    unsigned char mRno2;       // +0x2
    unsigned char mRno3;       // +0x3
    unsigned char _pad_4[24];
    short mTimer;              // +0x1c
    unsigned char _pad_1e[4];
    signed char mCursor;       // +0x22
    signed char mCursor_old;   // +0x23
    signed char mDfc_num;      // +0x24
    unsigned char m25;         // +0x25
    signed char mMenu_num;     // +0x26
    signed char mSelect;       // +0x27
    signed char mMenu_tbl[7];  // +0x28
    signed char mDfc_tbl[4];   // +0x2f
    void move_main(void);
    int mc_difficulty_select();
};

extern classBGM_TASK DAT_00555680;
extern classFADE_TASK DAT_00503b40;
extern classSAVELOAD DAT_00558580;
extern classPAD DAT_004bc400;
extern classOPTION DAT_00550140;
extern unsigned int DAT_004bd318;
extern unsigned int DAT_004bd31c;
extern unsigned int DAT_004bd2f4;
extern unsigned int DAT_004ea170;
extern unsigned char DAT_00551413;
extern unsigned int DAT_00551418;
extern unsigned char DAT_004be304;
extern unsigned char DAT_00559ee8;
extern unsigned char DAT_004ea14b;
extern unsigned char DAT_005528c3;
extern signed char DAT_005528c1;

extern "C" {
int fade_in(classFADE_TASK *, unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
int fade_out(classFADE_TASK *, unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
unsigned int fade_check(classFADE_TASK *);
void bgm_play_start(classBGM_TASK *, int, int, int, int, int, float);
void bgm_play_end_all(classBGM_TASK *, int, float);
int bgm_fade_ck_all(classBGM_TASK *);
void title_trans(classTITLE_TASK *, unsigned char, unsigned char);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
int input_data(classPAD *, int, int, int, int, int, int, int, long);
int exec(classOPTION *, int);
int load(classSAVELOAD *);
void game_sys_init(classTITLE_TASK *, unsigned char);
int mc_difficulty_select(classTITLE_TASK *);
}

void classTITLE_TASK::move_main(void)
{
    int dfc_id;
    unsigned int trg = DAT_004bd318;
    unsigned int rep = DAT_004bd31c;

    switch (mRno2) {
    case 0:
        switch (mRno3) {
        case 0:
            mRno3 = 1;
            fade_in(&DAT_00503b40, 30, 0, 0, 0, 0xfffffd);
            bgm_play_start(&DAT_00555680, 0, 8, 238, 0xf000, 0, 0.0f);
            if (DAT_00551413 & 0x20) {
                DAT_00551413 &= 0xd1;
                mRno0 = 1;
                mRno1 = 1;
                mRno2 = 2;
                mRno3 = 0;
            }
            break;
        case 1:
            if (!fade_check(&DAT_00503b40)) {
                mRno0 = 1;
                mRno1 = 1;
                mRno2 = 1;
                mRno3 = 0;
            }
            break;
        }
        title_trans(this, 1, 0);
        break;
    case 1:
        switch (mRno3) {
        case 0:
            if (!(DAT_004ea170 & -0x8000)) {
                mTimer++;
                if (DAT_004bd2f4 & 8) {
                    mRno0 = 1;
                    mRno1 = 1;
                    mRno2 = 2;
                    mRno3 = 0;
                    mTimer = 0;
                    mCursor = 0;
                    se_call(0xe00, (unsigned int)this, 0, 0, 0, 0);
                } else if (mTimer > 1800) {
                    mRno3++;
                    bgm_play_end_all(&DAT_00555680, 0, 0.5f);
                    fade_out(&DAT_00503b40, 35, 0, 0, 255, 0xfffffd);
                }
            }
            break;
        case 1:
            if (!bgm_fade_ck_all(&DAT_00555680) && !fade_check(&DAT_00503b40)) {
                mRno0 = 1;
                mRno1 = 2;
                mRno2 = 0;
                mRno3 = 0;
                mTimer = 0;
            }
            break;
        }
        title_trans(this, 1, 0);
        break;
    case 2:
        switch (mRno3) {
        case 0:
            mRno3++;
            mCursor = mCursor_old;
        case 1:
            if (!(DAT_004ea170 & -0x8000)) {
                if (rep & 0x30) {
                    mCursor = input_data(&DAT_004bc400, mCursor, 16, 32, mMenu_num - 1, 0, 1, 0, 0);
                    se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
                } else if (trg & 0x41) {
                    mCursor_old = mCursor;
                    mSelect = mMenu_tbl[mCursor];
                    switch (mSelect) {
                    case 0:
                        if (mDfc_num > 1) {
                            mRno0 = 1;
                            mRno1 = 1;
                            mRno2 = 5;
                            mRno3 = 0;
                            se_call(0x4000400, (unsigned int)this, 0, 0, 0, 0);
                        } else {
                            se_call(0xe00, (unsigned int)this, 0, 0, 0, 0);
                            mRno0 = 1;
                            mRno1 = 6;
                            mRno2 = 0;
                            mRno3 = 0;
                        }
                        break;
                    case 1:
                        se_call(0x2000e00, (unsigned int)this, 0, 0, 0, 0);
                        mRno0 = 1;
                        mRno1 = 4;
                        mRno2 = 0;
                        mRno3 = 0;
                        break;
                    case 2:
                        se_call(0xe00, (unsigned int)this, 0, 0, 0, 0);
                        mRno0 = 1;
                        mRno1 = 1;
                        mRno2 = 4;
                        mRno3 = 0;
                        break;
                    case 3:
                        se_call(0x4000400, (unsigned int)this, 0, 0, 0, 0);
                        mRno0 = 1;
                        mRno1 = 1;
                        mRno2 = 3;
                        mRno3 = 0;
                        break;
                    case 4:
                        if (mDfc_num > 1) {
                            mRno0 = 1;
                            mRno1 = 1;
                            mRno2 = 5;
                            mRno3 = 0;
                            se_call(0x4000400, (unsigned int)this, 0, 0, 0, 0);
                        } else {
                            se_call(0xe00, (unsigned int)this, 0, 0, 0, 0);
                            mRno0 = 1;
                            mRno1 = 8;
                            mRno2 = 0;
                            mRno3 = 0;
                        }
                        break;
                    case 5:
                        se_call(0x4000400, (unsigned int)this, 0, 0, 0, 0);
                        mRno0 = 1;
                        mRno1 = 9;
                        mRno2 = 0;
                        mRno3 = 0;
                        break;
                    case 6:
                        se_call(0x4000400, (unsigned int)this, 0, 0, 0, 0);
                        mRno0 = 1;
                        mRno1 = 7;
                        mRno2 = 0;
                        mRno3 = 0;
                        break;
                    }
                }
            }
            break;
        }
        title_trans(this, 2, mCursor);
        break;
    case 3:
        switch (mRno3) {
        case 0:
            mRno3 = 1;
            fade_out(&DAT_00503b40, 10, 0, 0, 255, 0xfffffd);
        case 1:
            if (!fade_check(&DAT_00503b40)) {
                mRno3 = 2;
            }
            title_trans(this, 2, mCursor);
            break;
        case 2:
            mRno3 = 3;
            fade_in(&DAT_00503b40, 0, 0, 0, 255, 0xfffffd);
        case 3:
            if (exec(&DAT_00550140, 2) == 1) {
                se_call(0x7000400, (unsigned int)this, 0, 0, 0, 0);
                mRno0 = 1;
                mRno1 = 1;
                mRno2 = 2;
                mRno3 = 0;
            }
            break;
        }
        break;
    case 4:
        switch (mRno3) {
        case 0:
            switch (load(&DAT_00558580)) {
            case 1:
                mRno3 = 2;
                DAT_004be304 = DAT_00559ee8;
                bgm_play_end_all(&DAT_00555680, 0, 1.0f);
                DAT_004ea14b = 1;
                fade_out(&DAT_00503b40, 60, 0, 0, 255, 0xfffffd);
                break;
            case -1:
                mRno3++;
                mTimer = 0;
                mCursor = 0;
                DAT_004ea14b = 1;
                fade_out(&DAT_00503b40, 60, 0, 0, 255, 0xfffffd);
                break;
            }
            break;
        case 1:
            if (!fade_check(&DAT_00503b40)) {
                fade_in(&DAT_00503b40, 30, 0, 0, 0, 0xfffffd);
                DAT_004ea14b = 0;
                mRno0 = 1;
                mRno1 = 1;
                mRno2 = 2;
                mRno3 = 0;
            }
            break;
        case 2:
            if (!bgm_fade_ck_all(&DAT_00555680) && !fade_check(&DAT_00503b40)) {
                game_sys_init(this, 1);
                if (DAT_005528c3) {
                    DAT_004ea14b = 0;
                    fade_in(&DAT_00503b40, 30, 0, 0, 255, 0xfffffd);
                    mRno0 = 1;
                    mRno1 = 1;
                    mRno2 = 4;
                    mRno3 = 3;
                    m25 = 0;
                }
            }
            break;
        case 3:
            if (!mc_difficulty_select()) {
                DAT_005528c3 = 0;
                fade_out(&DAT_00503b40, 30, 0, 0, 255, 0xfffffd);
                mRno3++;
            }
            break;
        case 4:
            if (!bgm_fade_ck_all(&DAT_00555680) && !fade_check(&DAT_00503b40)) {
                mRno0 = 2;
                mRno1 = 0;
                mRno2 = 0;
                mRno3 = 0;
            }
            break;
        }
        break;
    case 5:
        switch (mRno3) {
        case 0:
            mRno3++;
            mCursor = 0;
            for (dfc_id = 0; dfc_id < mDfc_num; dfc_id++) {
                if (mDfc_tbl[dfc_id] == 0) {
                    mCursor = dfc_id;
                    break;
                }
            }
        case 1:
            if (rep & 0x30) {
                mCursor = input_data(&DAT_004bc400, mCursor, 16, 32, mDfc_num - 1, 0, 1, 0, 0);
                se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
            } else if (trg & 2) {
                mRno0 = 1;
                mRno1 = 1;
                mRno2 = 2;
                mRno3 = 0;
                se_call(0x6000400, (unsigned int)this, 0, 0, 0, 0);
            } else if (trg & 0x41) {
                DAT_004be304 = mDfc_tbl[mCursor];
                if (DAT_00551418 & 0x8000) {
                    se_call(0x4000400, (unsigned int)this, 0, 0, 0, 0);
                    mRno0 = 1;
                    mRno1 = 1;
                    mRno2 = 6;
                    mRno3 = 0;
                } else if (mSelect == 4) {
                    se_call(0xe00, (unsigned int)this, 0, 0, 0, 0);
                    mRno0 = 1;
                    mRno1 = 8;
                    mRno2 = 0;
                    mRno3 = 0;
                } else {
                    se_call(0x2000e00, (unsigned int)this, 0, 0, 0, 0);
                    mRno0 = 1;
                    mRno1 = 6;
                    mRno2 = 0;
                    mRno3 = 0;
                }
            }
            break;
        }
        title_trans(this, 3, mCursor);
        break;
    case 6:
        switch (mRno3) {
        case 0:
            mRno3++;
            mCursor = 0;
        case 1:
            if (rep & 0x30) {
                mCursor = input_data(&DAT_004bc400, mCursor, 16, 32, 1, 0, 1, 0, 0);
                se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
            } else if (trg & 2) {
                mRno0 = 1;
                mRno1 = 1;
                mRno2 = 5;
                mRno3 = 0;
                se_call(0x6000400, (unsigned int)this, 0, 0, 0, 0);
            } else if (trg & 0x41) {
                DAT_005528c1 = mCursor;
                if (mSelect == 4) {
                    se_call(0xe00, (unsigned int)this, 0, 0, 0, 0);
                    mRno0 = 1;
                    mRno1 = 8;
                    mRno2 = 0;
                    mRno3 = 0;
                } else {
                    se_call(0x2000e00, (unsigned int)this, 0, 0, 0, 0);
                    DAT_005528c3 = 0;
                    mRno0 = 1;
                    mRno1 = 6;
                    mRno2 = 0;
                    mRno3 = 0;
                }
            }
            break;
        }
        title_trans(this, 4, mCursor);
        break;
    }
}

#endif
