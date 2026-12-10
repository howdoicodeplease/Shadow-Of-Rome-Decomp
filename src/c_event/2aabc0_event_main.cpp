// Recovered from c_event.cpp: event_main at 0x2aabc0, 3636 bytes.
// big10 clean C

#ifndef RECOVERED_EVENT_MAIN_CPP
#define RECOVERED_EVENT_MAIN_CPP

class classSNDDRV {
public:
    void se_kill(unsigned int no, unsigned int id);
};

void se_call(unsigned int no, unsigned int id, float *pos, unsigned int a3, signed char a4, unsigned char a5);

extern classSNDDRV DAT_00504cc0;
extern unsigned int DAT_004ea19c;

class classEVENT;
extern signed char DAT_004b1d78 __attribute__((section(".sdata")));

class classEVENT {
public:
    unsigned char _pad_0[0x284];
    unsigned int mFlag;             // +0x284
    unsigned char _pad_288[0x28f - 0x288];
    unsigned char mCut_no;          // +0x28f
    unsigned char _pad_290[2];
    unsigned char mCut_min;         // +0x292
    unsigned char mCut_max;         // +0x293
    unsigned char _pad_294[0x29c - 0x294];
    void *mpEvcam;                  // +0x29c
    unsigned short mFrame;          // +0x2a0
    unsigned short mFrame_old;      // +0x2a2
    unsigned char _pad_2a4[2];
    unsigned short mCut_frame_cnt;  // +0x2a6
    unsigned short mCut_frame_old;  // +0x2a8
    unsigned char _pad_2aa[0x2b0 - 0x2aa];
    unsigned char *mpScript;        // +0x2b0
    unsigned char _pad_2b4[0x2bc - 0x2b4];
    short m2bc;                     // +0x2bc
    unsigned char _pad_2be[0x3c4 - 0x2be];
    unsigned short m3c4;            // +0x3c4
    unsigned char _pad_3c6[2];
    unsigned char mSe_num;          // +0x3c8
    unsigned char _pad_3c9[7];
    unsigned int mSe_no[32];        // +0x3d0
    short mSe_frame[16];            // +0x450

    int ev_nop(void);
    int ev_sleep(void);
    int ev_script_end(void);
    int ev_work_pull(void);
    int ev_mess_set(void);
    int ev_camera_wait(void);
    int ev_bgm_play(void);
    int ev_om_work_set(void);
    int ev_camera(void);
    int ev_effect_set(void);
    int ev_cap_mot_set(void);
    int ev_work_set(void);
    int ev_cross_fade(void);
    int ev_script_call(void);
    int ev_work_except(void);
    int ev_work_mem_set(void);
    int ev_no_set(void);
    int ev_telop_jmp(void);
    int ev_bg_parts_set(void);
    int ev_work_pull_id(void);
    int ev_work_pull_wep_id(void);
    int ev_frame_base_set(void);
    int ev_work_pull_sp_id(void);
    int ev_fade_set(void);
    int ev_set_begin_cut(void);
    int ev_set_end_cut(void);
    int ev_area_jmp(void);
    int ev_sleep_until(void);
    int ev_scene_chg(void);
    int ev_camera_d(void);
    int ev_story_jmp(void);
    int ev_camera_adj(void);
    int ev_area_return(void);
    int ev_cpsave_jmp(void);
    int ev_player_change(void);
    int ev_event_jmp(void);
    int ev_scene_set(void);
    int ev_movie_play(void);
    int ev_mot_set(void);
    int ev_sp_work_pull(void);
    int ev_scissor_set(void);
    int ev_se_call(void);
    int ev_parts_set(void);
    int ev_status_set(void);
    int ev_parent_set(void);
    int ev_voice_set(void);
    int ev_mapselect_jmp(void);
    int ev_light_set(void);
    int ev_result_jmp(void);
    int ev_camera_spd(void);
    int ev_roll_jmp(void);
    int ev_focus_set(void);
    void ev_camera_move(void);
    int event_main(void);
};

extern int (classEVENT::*event_jmp_tbl[52])(void);

int classEVENT::event_main(void)
{
    int result;
    int cnt;
    if (!DAT_004b1d78) {
        event_jmp_tbl[0] = &classEVENT::ev_nop;
        event_jmp_tbl[1] = &classEVENT::ev_sleep;
        event_jmp_tbl[2] = &classEVENT::ev_script_end;
        event_jmp_tbl[3] = &classEVENT::ev_work_pull;
        event_jmp_tbl[4] = &classEVENT::ev_mess_set;
        event_jmp_tbl[5] = &classEVENT::ev_camera_wait;
        event_jmp_tbl[6] = &classEVENT::ev_bgm_play;
        event_jmp_tbl[7] = &classEVENT::ev_om_work_set;
        event_jmp_tbl[8] = &classEVENT::ev_camera;
        event_jmp_tbl[9] = &classEVENT::ev_effect_set;
        event_jmp_tbl[10] = &classEVENT::ev_cap_mot_set;
        event_jmp_tbl[11] = &classEVENT::ev_work_set;
        event_jmp_tbl[12] = &classEVENT::ev_cross_fade;
        event_jmp_tbl[13] = &classEVENT::ev_script_call;
        event_jmp_tbl[14] = &classEVENT::ev_work_except;
        event_jmp_tbl[15] = &classEVENT::ev_work_mem_set;
        event_jmp_tbl[16] = &classEVENT::ev_no_set;
        event_jmp_tbl[17] = &classEVENT::ev_telop_jmp;
        event_jmp_tbl[18] = &classEVENT::ev_bg_parts_set;
        event_jmp_tbl[19] = &classEVENT::ev_work_pull_id;
        event_jmp_tbl[20] = &classEVENT::ev_work_pull_wep_id;
        event_jmp_tbl[21] = &classEVENT::ev_frame_base_set;
        event_jmp_tbl[22] = &classEVENT::ev_work_pull_sp_id;
        event_jmp_tbl[23] = &classEVENT::ev_fade_set;
        event_jmp_tbl[24] = &classEVENT::ev_set_begin_cut;
        event_jmp_tbl[25] = &classEVENT::ev_set_end_cut;
        event_jmp_tbl[26] = &classEVENT::ev_area_jmp;
        event_jmp_tbl[27] = &classEVENT::ev_sleep_until;
        event_jmp_tbl[28] = &classEVENT::ev_scene_chg;
        event_jmp_tbl[29] = &classEVENT::ev_camera_d;
        event_jmp_tbl[30] = &classEVENT::ev_story_jmp;
        event_jmp_tbl[31] = &classEVENT::ev_camera_adj;
        event_jmp_tbl[32] = &classEVENT::ev_area_return;
        event_jmp_tbl[33] = &classEVENT::ev_cpsave_jmp;
        event_jmp_tbl[34] = &classEVENT::ev_player_change;
        event_jmp_tbl[35] = &classEVENT::ev_event_jmp;
        event_jmp_tbl[36] = &classEVENT::ev_scene_set;
        event_jmp_tbl[37] = &classEVENT::ev_movie_play;
        event_jmp_tbl[38] = &classEVENT::ev_mot_set;
        event_jmp_tbl[39] = &classEVENT::ev_sp_work_pull;
        event_jmp_tbl[40] = &classEVENT::ev_scissor_set;
        event_jmp_tbl[41] = &classEVENT::ev_se_call;
        event_jmp_tbl[42] = &classEVENT::ev_parts_set;
        event_jmp_tbl[43] = &classEVENT::ev_status_set;
        event_jmp_tbl[44] = &classEVENT::ev_parent_set;
        event_jmp_tbl[45] = &classEVENT::ev_voice_set;
        event_jmp_tbl[46] = &classEVENT::ev_mapselect_jmp;
        event_jmp_tbl[47] = &classEVENT::ev_light_set;
        event_jmp_tbl[48] = &classEVENT::ev_result_jmp;
        event_jmp_tbl[49] = &classEVENT::ev_camera_spd;
        event_jmp_tbl[50] = &classEVENT::ev_roll_jmp;
        event_jmp_tbl[51] = &classEVENT::ev_focus_set;
        DAT_004b1d78 = 1;
    }

    for (;;) {
        if (!(mFlag & 0x802)) {
            result = (this->*event_jmp_tbl[*mpScript])();
            if (mCut_no && mCut_min > mCut_no) mFlag |= 2;
            if (mCut_no && mCut_max < mCut_no) mFlag |= 2;
            if (!(mFlag & 2) && result != 1) break;
        } else {
            result = (this->*event_jmp_tbl[*mpScript])();
            if (mCut_no && mCut_min <= mCut_no && mCut_max >= mCut_no) mFlag &= ~2;
            if ((mFlag & 0x802) && result == 2) break;
            if (m2bc < 0) break;
        }
        if (result == 0) {
            mFrame++;
            mCut_frame_cnt++;
            m3c4++;
        }
    }
    if (!(mFlag & 0x802)) {
        if (!(DAT_004ea19c & 0x40000000) && mpEvcam) {
            ev_camera_move();
        }
        if (!(mFlag & 8)) {
            for (cnt = 0; cnt < mSe_num; cnt++) {
                if (mFrame == mSe_frame[cnt]) {
                    se_call(mSe_no[cnt], 0xfd00, 0, 0, 0, 0);
                }
            }
        }
    } else {
        for (cnt = 0; cnt < mSe_num; cnt++) {
            DAT_00504cc0.se_kill(mSe_no[cnt], 0xfd00);
        }
    }
    mFrame_old = mFrame;
    mCut_frame_old = mCut_frame_cnt;
    return result;
}

#endif
