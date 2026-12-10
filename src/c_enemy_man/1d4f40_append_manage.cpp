// Recovered from c_enemy_man.cpp: append_manage at 0x1d4f40, 2808 bytes.
// Fable clean C

#ifndef RECOVERED_APPEND_MANAGE_CPP
#define RECOVERED_APPEND_MANAGE_CPP

#include "include/vu0.h"

class classCHARACTER;
class classOBJ_MODEL;
class classWORK_MAN;

struct EM_APPEND_SCHEDULE_TBL {
    short id;
    short time;
    int pad;
};

class classENEMY_MAN {
public:
    unsigned char _pad_0[577];
    signed char mAppend_type; // +0x241
    unsigned char _pad_242[1];
    signed char mRoom_limit_num; // +0x243
    signed char mAppend_scene_no; // +0x244
    unsigned char _pad_245[3];
    int mAppend_timer; // +0x248
    unsigned char _pad_24c[4];
    EM_APPEND_SCHEDULE_TBL *mpSchedule; // +0x250
    unsigned int mAppend_set_flag; // +0x254
    unsigned int mAppend_set_req_flag; // +0x258
    unsigned int m25c[6];
    int m274[6];
    int m28c[6];
    int m2a4[6];
    int m2bc[6];
    int m2d4[6];
    int m2ec[6];
    int m304[6];
    int m31c[6];
    int m334[6];
    int m34c[6];
    int m364[6];
    int m37c[6];
    void append_manage(void);
    classCHARACTER *append_character_set(EM_APPEND_SCHEDULE_TBL *);
    int append_pos_get(float *, EM_APPEND_SCHEDULE_TBL *);
    int alive_num(void) {
        int n = 0;
        for (int i = 0; i < 6; i++) n += m2ec[i];
        int a = m2ec[4]; int b = m2ec[5]; return n - a - b;
    }
};

class classWORK_MAN {
public:
    classOBJ_MODEL *set_no_work_get(int, unsigned int);
};

struct PLW { unsigned char pad[0x90]; float pos[4]; };

extern short DAT_004be2e0;
extern classWORK_MAN DAT_004e69e0;
extern PLW *DAT_004e6e60;
extern unsigned int DAT_00552548[];
extern unsigned int DAT_00552230[];

extern "C" float Vu0_distance(float *, float *);

inline int flag_check(unsigned int *tbl, unsigned int no) { unsigned int *p = tbl + (no >> 5); return *p & (1 << (no & 0x1f)); }
void classENEMY_MAN::append_manage(void)
{
    EM_APPEND_SCHEDULE_TBL * pSch;
    unsigned int set_flag;
    int i;
    int cnt;
    int sec;
    sceVu0FVECTOR set_pos;

    if (mAppend_timer != 0x7fffffff) mAppend_timer++;
    if (mAppend_scene_no != -1 && mAppend_scene_no != DAT_004be2e0) return;

    switch (mAppend_type) {
    case 1:
        sec = mAppend_timer / 60;
        if (alive_num() < mRoom_limit_num) {
            for (pSch = mpSchedule, set_flag = 1; pSch->id != -1; set_flag <<= 1, pSch++) {
                if (!(mAppend_set_flag & set_flag)) {
                    if (pSch->time <= sec) {
                        if (append_character_set(pSch)) mAppend_set_flag |= set_flag;
                    }
                }
            }
        }
        break;
    case 10:
        for (i = 0; i < 6; i++) {
            if (m334[i] != 0 && m34c[i] == 0) {
                mAppend_set_flag &= ~m25c[i];
                m34c[i] = m334[i];
            }
        }
    case 2:
        if (alive_num() < mRoom_limit_num) {
            for (i = 0; i < 6; i++) m364[i] += m2a4[i] - m304[i];
            for (pSch = mpSchedule, set_flag = 1; pSch->id != -1; set_flag <<= 1, pSch++) {
                if (!(mAppend_set_flag & set_flag)) {
                    if (m364[pSch->time] > 0) {
                        if (append_character_set(pSch)) mAppend_set_flag |= set_flag;
                    }
                }
            }
        }
        break;
    case 3:
    case 5:
        if (alive_num() < mRoom_limit_num) {
            if (mAppend_type == 3) {
                for (i = 0; i < 6; i++) {
                    if (m364[i] == 0 && m2ec[i] == 0) m364[i] = m34c[i];
                }
            } else {
                for (i = 0; i < 6; i++) {
                    if (m364[i] == 0 && m2a4[i] == m274[i]) m364[i] = m34c[i];
                }
            }
            cnt = 0;
            for (i = 0; i < 6; i++) cnt += m364[i];
            if (cnt > 0) {
                if (cnt > mRoom_limit_num) cnt = mRoom_limit_num;
                for (pSch = mpSchedule, set_flag = 1; pSch->id != -1; set_flag <<= 1, pSch++) {
                    if (!(mAppend_set_flag & set_flag)) {
                        if (m364[pSch->time] > 0) {
                            if (append_character_set(pSch)) {
                                mAppend_set_flag |= set_flag;
                                cnt--;
                                if (cnt <= 0) break;
                            }
                        }
                    }
                }
            }
        }
        break;
    case 11:
        for (i = 0; i < 6; i++) {
            if (m334[i] != 0 && m34c[i] == 0) {
                mAppend_set_flag &= ~m25c[i];
                m34c[i] = m334[i];
            }
        }
    case 4:
        if (alive_num() < mRoom_limit_num) {
            for (i = 0; i < 6; i++) {
                m364[i] += m2bc[i] - m31c[i];
                m364[i] += m37c[i];
            }
            for (pSch = mpSchedule, set_flag = 1; pSch->id != -1; set_flag <<= 1, pSch++) {
                if (!(mAppend_set_flag & set_flag)) {
                    if (m364[pSch->time] > 0) {
                        if (append_character_set(pSch)) {
                            mAppend_set_flag |= set_flag;
                            m37c[pSch->time] = 0;
                        }
                    }
                }
            }
        }
        break;
    case 6:
        if (alive_num() < mRoom_limit_num) {
            for (pSch = mpSchedule; pSch->id != -1; pSch++) {
                if (DAT_004e69e0.set_no_work_get(2, pSch->id) == 0) {
                    append_character_set(pSch);
                }
            }
        }
        break;
    case 7:
        if (alive_num() < mRoom_limit_num) {
            cnt = mRoom_limit_num - alive_num();
            for (pSch = mpSchedule, set_flag = 1; pSch->id != -1; set_flag <<= 1, pSch++) {
                if (!(mAppend_set_req_flag & set_flag)) {
                    if (append_pos_get(set_pos, pSch)) {
                        if (Vu0_distance(DAT_004e6e60->pos, set_pos) <= Vu0IntToFloat(pSch->time)) {
                            mAppend_set_req_flag |= set_flag;
                        }
                    }
                }
                if (mAppend_set_req_flag & set_flag) {
                    if (!(mAppend_set_flag & set_flag)) {
                        if (append_character_set(pSch)) {
                            mAppend_set_flag |= set_flag;
                            cnt--;
                            if (cnt <= 0) break;
                        }
                    }
                }
            }
        }
        break;
    case 8:
        if (alive_num() < mRoom_limit_num) {
            cnt = mRoom_limit_num - alive_num();
            for (pSch = mpSchedule, set_flag = 1; pSch->id != -1; set_flag <<= 1, pSch++) {
                if (!(mAppend_set_flag & set_flag)) {
                    if (flag_check(DAT_00552548, pSch->time) && append_character_set(pSch)) {
                        mAppend_set_flag |= set_flag;
                        cnt--;
                        if (cnt <= 0) break;
                    }
                }
            }
        }
        break;
    case 9:
        if (alive_num() < mRoom_limit_num) {
            cnt = mRoom_limit_num - alive_num();
            for (pSch = mpSchedule, set_flag = 1; pSch->id != -1; set_flag <<= 1, pSch++) {
                if (!(mAppend_set_flag & set_flag)) {
                    if (flag_check(DAT_00552230, pSch->time) && append_character_set(pSch)) {
                        mAppend_set_flag |= set_flag;
                        cnt--;
                        if (cnt <= 0) break;
                    }
                }
            }
        }
        break;
    }

    for (i = 0; i < 6; i++) {
        m304[i] = m2a4[i];
        m31c[i] = m2bc[i];
    }
}

#endif
