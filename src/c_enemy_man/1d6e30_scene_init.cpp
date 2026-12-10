// Recovered from c_enemy_man.cpp: scene_init at 0x1d6e30, 468 bytes.
// classENEMY_MAN::scene_init: unrolled count resets + EM sharing list walks

#ifndef RECOVERED_SCENE_INIT_CPP
#define RECOVERED_SCENE_INIT_CPP

class classOBJ_MODEL;

class classEM_SHARING {
public:
    void init(classOBJ_MODEL *);
};

class classEM_SHARING_MAN {
public:
    void *reentry(classEM_SHARING *);
};

class classEMNPC_CORE {
public:
    char pad0[0x42];
    short m42;
    char pad44[0xd00 - 0x44];
    classEM_SHARING mSharing;
};

struct EM_LIST {
    EM_LIST *next;
    classEMNPC_CORE *pEm;
};

class classENEMY_MAN {
public:
    signed char mInit_set_enemy_num;
    signed char mWatch_enemy_num;
    signed char mAppend_set_enemy_num;
    signed char mAppend_set_enemy_cnt;
    unsigned int mAttack_ctrl_flag;
    unsigned int mAttack_ctrl_flag_old;
    signed char mTalk_disable_char_group;
    signed char mFull_damage_flag;
    short mDead_erase_time;
    unsigned int mArea_pl_kill_cnt;
    short mSuspicion;
    short mSuspicion_timer;
    int mSuspicion_max_bit;
    short mAlert_off_timer;
    signed char mAlert_off_timer_flag;
    signed char mAlert_off_req_flag;
    signed char mAlear_timer_draw_flag;
    signed char mAlear_timer_draw_cancel_timer;
    signed char emman_reserved0[3];
    unsigned char _pad1_3[3];
    classEMNPC_CORE *mpErase_enemy;
    char pad2c[0x1be - 0x2c];
    signed char mPl_target_req_num;
    char pad1bf[0x274 - 0x1bf];
    int mScene_set_num[6];
    int mScene_die_cnt[6];
    int mScene_kill_cnt[6];
    int mScene_vanish_cnt[6];
    int mScene_kill_char_cnt[6];
    int mLive_num[6];
    int mScene_kill_cnt_old[6];
    int mScene_vanish_cnt_old[6];
    int mAppend_num[6];
    int mAppend_rest_num[6];
    int mSupply_cnt[6];
    int mScene_set_fail_cnt[6];
    classEMNPC_CORE *mpView_camera_work;
    unsigned char _pad3_8[8];
    void scene_init(void);
};

extern classEM_SHARING_MAN DAT_00558540;
extern EM_LIST *DAT_00526aa4;
extern EM_LIST *DAT_00526aa8;

void classENEMY_MAN::scene_init(void)
{
    int i;
    EM_LIST *p;
    classEMNPC_CORE *pEm;

    for (i = 0; i < 6; i++)
        mScene_set_num[i] = 0;
    for (i = 0; i < 6; i++) {
        mScene_kill_cnt[i] = 0;
        mScene_kill_cnt_old[i] = 0;
    }
    for (i = 0; i < 6; i++)
        mScene_die_cnt[i] = 0;
    for (i = 0; i < 6; i++) {
        mScene_vanish_cnt[i] = 0;
        mScene_vanish_cnt_old[i] = 0;
    }
    for (i = 0; i < 6; i++)
        mScene_kill_char_cnt[i] = 0;
    for (i = 0; i < 6; i++)
        mScene_set_fail_cnt[i] = 0;
    for (i = 0; i < 6; i++)
        mLive_num[i] = 0;
    p = DAT_00526aa8;
    while (p) {
        pEm = p->pEm;
        p = p->next;
        if (pEm->m42 >= 0)
            DAT_00558540.reentry(&pEm->mSharing);
        else
            pEm->mSharing.init(0);
    }
    p = DAT_00526aa4;
    while (p) {
        pEm = p->pEm;
        p = p->next;
        if (pEm->m42 >= 0)
            DAT_00558540.reentry(&pEm->mSharing);
        else
            pEm->mSharing.init(0);
    }
    mTalk_disable_char_group &= ~0xe;
    mpView_camera_work = 0;
    mpErase_enemy = 0;
    mSuspicion = 0;
    mSuspicion_timer = 0;
    mSuspicion_max_bit = 0;
    mAlert_off_timer = 0;
    mAlert_off_timer_flag = 0;
    mAlert_off_req_flag = 0;
    mAlear_timer_draw_flag = 0;
    mPl_target_req_num = 0;
}

#endif
