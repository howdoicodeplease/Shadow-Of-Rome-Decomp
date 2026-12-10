// Recovered from ctrl02.cpp: ctrl02_move_main at 0x2a4b90, 6384 bytes.

// Recovered from ctrl02.cpp: ctrl02_move_main at 0x2a4b90, 6384 bytes.
// Per-frame race controller: runs the opening countdown, the race itself
// (tutorial messages, scarecrow timer, lap and final-straight flags), and
// the win/lose demos; then tracks each chariot's route node and lap,
// re-sorts the chariots by distance into ranks, and checks the win/lose
// condition for the current race type.

#ifndef RECOVERED_CTRL02_MOVE_MAIN_CPP
#define RECOVERED_CTRL02_MOVE_MAIN_CPP

#include "include/vu0.h"

#define ABS(x) (((x) < 0) ? -(x) : (x))

class classAUDIENCE;
class classBGM_TASK;
class classMESSAGE;
class classRACE_ROUTE;
class classEMNPC_CORE;
class classOM;
class classOBJ_MODEL;
class classWEAPON;

class classCHARACTER {
public:
    unsigned char _pad_0;
    unsigned char mType;            // +0x01
    unsigned char _pad_2[0x13];
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char _pad_17[0x79];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x2e2];
    short mLife;                    // +0x382
};

class classCTRL {
public:
    unsigned char _pad_0[0x15];
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x78];
    float mPos[4];                  // +0x90
    float mOld_pos[4];              // +0xa0
    unsigned char _pad_b0[0x198];
    float mSpd;                     // +0x248
    unsigned char _pad_24c[0x158];
    void *mpFree;                   // +0x3a4
};

class RACE_ROUTE_NODE {
public:
    short order_id;
};

class CTRL01_FREE {
public:
    classCTRL *pRace_ctrl;
    classCHARACTER *pChar;
    classEMNPC_CORE *(pEm[2]);
    classOM *pOm;
    classCTRL *pTarget_ctrl;
    classOBJ_MODEL *pTarget_char;
    classWEAPON *pGet_wep;
    float spd_max_z;
    float spd_adj_x;
    float route_dist;
    signed char mode;
    signed char rank;
    signed char level;
    signed char chariot_kind;
    int life_max;
    int life_r;
    int life_l;
    int stamina_max;
    int stamina;
    short spd_timer;
    short lap_count;
    signed char node_count;
    signed char node_count_old;
    short life_body;
    float node_dist;
    unsigned char push_timer;
    unsigned char dummy[3];
    short slide_dir;
    signed char slide_timer;
    unsigned char hosei_rank;
    unsigned char push_group;
    unsigned char chariot_color;
    unsigned char attacked_timer;
    unsigned char straight_flg;
    float slide_spd_x;
    float slide_spd_xx;
    RACE_ROUTE_NODE *pNode;
    float total_dist;
    unsigned char wheel_sound_cnt;
    unsigned char foot_sound_cnt;
    unsigned char wheel_sound_tgl;
    unsigned char wheel_break_sound;
    unsigned char vib_body_cnt;
    unsigned char no_battle_flg;
    unsigned char o_vs_s_muteki_timer;
    unsigned char wheel_cure_timer;
    unsigned char no_last_timer;
    unsigned char slave_hit_bit;
    signed char round;
    unsigned char top_keep_time;
    unsigned char node_old_id;
    unsigned char _pad1_3[3];
};

class CTRL02_FREE {
public:
    classCTRL *(pChariot_ctrl[8]);
    classEMNPC_CORE *(pSlave[4]);
    classCTRL *pTop_chariot;
    unsigned int kakashi_timer;
    signed char ctrl_num;
    signed char lap_max;
    unsigned char pl_rank;
    unsigned char race_abort_flg;
    short wait_flg;
    short disp_timer;
    short timer;
    unsigned char demo_rno;
    unsigned char demo_type;
    classCTRL *pPlayer;
    signed char chariot_live_num;
    unsigned char battle_flg;
    unsigned char final_straight;
    unsigned char final_lap;
    unsigned char final_lap_timer;
    unsigned char completed_flg;
    unsigned short completed_timer;
    unsigned short total_time;
    unsigned short total_time_old;
    unsigned short lap_time;
    unsigned char mes_battle;
    unsigned char mes_wep;
    unsigned char mes_stamina;
    unsigned char lap_no;
    unsigned char top_run_count;
    unsigned char slave_hit_bit;
    unsigned char last_keep_time;
    unsigned char kakashi_break_num;
    unsigned char fastest_flg;
    signed char race_no;
};

extern int DAT_004b1d64 __attribute__((section(".sdata")));
extern int DAT_004b1d68 __attribute__((section(".sdata")));
extern int DAT_004b1d6c __attribute__((section(".sdata")));
extern classBGM_TASK DAT_00555680;
extern classMESSAGE DAT_004f0830;
extern classRACE_ROUTE DAT_00545210;
extern classAUDIENCE DAT_004fe920;
extern volatile int DAT_00552548;
extern unsigned char DAT_005233ae;
extern unsigned char DAT_005233af;
extern int DAT_005233b8;
extern int DAT_004c8a54;
extern unsigned char DAT_004c8a58;
extern int DAT_004ff5b8;
extern int DAT_004ff5bc;
extern int DAT_004be334;
extern int DAT_004be330;
extern unsigned short DAT_004be2e8;
extern unsigned char DAT_00551402;
extern unsigned int DAT_004ecd34;
extern unsigned char DAT_00552656;
extern int DAT_00552660;
extern int DAT_00552664;
extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be2f9;
extern unsigned char DAT_004be2fa;
extern unsigned char DAT_004be319;
extern int DAT_004ea16c;

extern "C" void bgm_play_start(classBGM_TASK *, unsigned char, unsigned char, unsigned short, float, unsigned short, char *);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void bgm_play_end(classBGM_TASK *, unsigned char, unsigned char, float);
extern "C" void Se_kill(unsigned int, unsigned int);
extern "C" int queue(classMESSAGE *, short, unsigned char, unsigned int);
extern "C" void Disp_moji_info_to_chariot(unsigned char);
extern "C" void Colosseum_Ext_Cockpit(unsigned char, unsigned int, unsigned int, unsigned int);
extern "C" float near_dist_calc(classRACE_ROUTE *, float *);
extern "C" unsigned char omake_rank_check(classAUDIENCE *, unsigned short, int);
extern "C" int cheer_cnt_add(classAUDIENCE *, int, int, int, unsigned char);
extern "C" int node_num_get(classRACE_ROUTE *);
extern "C" RACE_ROUTE_NODE * near_node_get(classRACE_ROUTE *, float *, float *);

void ctrl02_move_main(classCTRL * pCtrl)
{
    RACE_ROUTE_NODE * node;
    CTRL02_FREE * pCf;
    CTRL01_FREE * pCf2;
    CTRL01_FREE * pCf_player;
    CTRL01_FREE * pCf_tbl[8];
    classCTRL * pCtrl_player;
    int node_max;
    int count;
    int kill_count;
    int opening_time;
    int d0;
    int d1;
    int pl_win_flg;
    int i;
    int j;

    pCf = (CTRL02_FREE *)pCtrl->mpFree;
    DAT_004b1d68 = DAT_004b1d64;
    DAT_004b1d64 = 0;
    pCf_player = 0;
    for (i = 0; i < pCf->ctrl_num; i++) {
        pCf_tbl[i] = (CTRL01_FREE *)pCf->pChariot_ctrl[i]->mpFree;
        if (pCf_tbl[i]->pChar && pCf_tbl[i]->pChar->mType == 0) {
            pCtrl_player = pCf->pChariot_ctrl[i];
            pCf_player = pCf_tbl[i];
        }
    }
    if (pCf_player == 0) return;

    switch (pCtrl->mRno2) {
    case 0:
        switch (pCtrl->mRno3) {
        case 0:
            bgm_play_start(&DAT_00555680, 1, 0, 260, 0.0f, 0xb500, 0);
            DAT_00552548 |= 1;
            DAT_00552548 |= 8;
            pCf->timer = 0;
            pCf->disp_timer = 120;
            pCtrl->mRno3++;
            se_call(0x8000c00, 4660, 0, 0, 0, 0);
            se_call(0x10000c00, 4660, 0, 0, 0, 0);
        case 1:
            opening_time = (pCf->race_no == 4) ? 0 : 380;
            pCf->timer++;
            if (pCf->timer > opening_time) {
                bgm_play_end(&DAT_00555680, 1, 1, 0.5f);
                pCtrl->mRno3++;
                pCf->demo_rno = 1;
                pCf->demo_type = 0;
                pCf->wait_flg = 180;
                pCf->timer = 0;
                DAT_005233ae = 2;
                DAT_005233b8 = 1;
                Se_kill(0x8000c00, 4660);
                Se_kill(0x10000c00, 4660);
                queue(&DAT_004f0830, 0, 255, 0);
            }
            break;
        case 2:
            if (pCf->wait_flg == 179 || pCf->wait_flg == 119 || pCf->wait_flg == 59) {
                se_call(0x1390c00, 32, 0, 0, 0, 0);
            }
            if (pCf->wait_flg < 60) {
                Disp_moji_info_to_chariot(2);
            } else if (pCf->wait_flg < 120) {
                Disp_moji_info_to_chariot(1);
            } else if (pCf->wait_flg < 180) {
                Disp_moji_info_to_chariot(0);
            }
            pCf->wait_flg--;
            if (pCf->wait_flg <= 0) {
                DAT_00552548 &= ~1;
                DAT_00552548 &= ~8;
                if (pCf->race_no == 4) {
                    bgm_play_start(&DAT_00555680, 0, 8, 252, 0.0f, 0xea00, 0);
                } else {
                    bgm_play_start(&DAT_00555680, 0, 8, 232, 0.0f, 0xf500, 0);
                }
                se_call(0x2390c00, 33, 0, 0, 0, 0);
                DAT_004c8a54 = 0;
                DAT_004c8a58 = 1;
                pCf->demo_rno = 2;
                pCf->demo_type = 0;
                pCtrl->mRno2++;
            }
            break;
        }
        if (pCf->race_no == 5) {
            if (DAT_00551402 == 2) {
                Colosseum_Ext_Cockpit(0, pCf->kakashi_timer * 5 / 6, 1739, 0);
            } else {
                Colosseum_Ext_Cockpit(0, pCf->kakashi_timer, 1739, 0);
            }
        }
        break;
    case 1:
        if (pCf->race_no == 0) {
            if (!pCf->mes_battle && pCf_player->mode) {
                pCf->mes_battle = 1;
                queue(&DAT_004f0830, 1, 255, 0);
            }
            if (!pCf->mes_wep && pCf_player->total_dist > 84000.0f) {
                pCf->mes_wep = 1;
                queue(&DAT_004f0830, 2, 255, 0);
            }
            if (!pCf->mes_stamina && pCf_player->stamina < 4096) {
                pCf->mes_stamina = 1;
                queue(&DAT_004f0830, 3, 255, 0);
            }
        }
        if (pCf->race_no == 5) {
            if (pCf->kakashi_timer) pCf->kakashi_timer--;
            if (DAT_00551402 == 2) {
                if (DAT_004ecd34 % 5 == 0 && pCf->kakashi_timer) pCf->kakashi_timer--;
                DAT_004be334 = 7800 - pCf->kakashi_timer;
                Colosseum_Ext_Cockpit(0, pCf->kakashi_timer * 5 / 6, 1739, 0);
            } else {
                DAT_004be334 = 6300 - pCf->kakashi_timer;
                Colosseum_Ext_Cockpit(0, pCf->kakashi_timer, 1739, 0);
            }
        }
        pCf->total_time++;
        if (pCf->disp_timer > 0) {
            pCf->disp_timer--;
            Disp_moji_info_to_chariot(3);
        }
        if (pCf_player->top_keep_time > 5) {
            if (pCf->ctrl_num > 2) {
                if (pCf_player->no_last_timer < 240) {
                    if (pCf_player->total_dist > 3000.0f) {
                        DAT_004b1d64 |= 0x200;
                        pCf_player->no_last_timer = 240;
                    }
                }
            }
            for (i = 0; i < pCf->ctrl_num; i++) {
                if (pCf_tbl[i]->rank == 1 && pCf_tbl[i]->level > 2) {
                    if (!pCf->fastest_flg) {
                        DAT_004b1d64 |= 0x400;
                        pCf->fastest_flg = 1;
                    }
                    break;
                }
            }
        } else {
            pCf->fastest_flg = 0;
        }
        if (pCf->race_no < 5) {
            if (!pCf->final_straight) {
                if (pCf_player->total_dist > 347700.0f &&
                    ((CTRL02_FREE *)((CTRL01_FREE *)pCtrl_player->mpFree)->pRace_ctrl->mpFree)->pl_rank < 4) {
                    pCf->final_straight = 1;
                    DAT_004ff5b8 = DAT_004ff5bc * 4 / 4;
                } else if (pCf->battle_flg != pCf_player->mode) {
                    pCf->battle_flg = pCf_player->mode;
                }
            }
            if (!pCf->final_lap && pCf_player->total_dist > (float)(pCf->lap_max * 91200 - 90700)) {
                pCf->final_lap = 1;
                pCf->final_lap_timer = 240;
            }
            if (pCf->final_lap_timer > 0) {
                pCf->final_lap_timer--;
                Disp_moji_info_to_chariot(9);
            }
        }
        break;
    case 2:
        if (pCf->race_no == 5) {
            Disp_moji_info_to_chariot(4);
            pCf->timer++;
        } else if (pCf->completed_timer > 0) {
            Disp_moji_info_to_chariot(4);
            pCf->completed_timer--;
        } else {
            Disp_moji_info_to_chariot(5);
            pCf->timer++;
        }
        if (near_dist_calc(&DAT_00545210, pCf_player->pChar->mPos) > 1300.0f) DAT_005233af = 1;
        DAT_00552548 |= 2;
        DAT_00552548 |= 8;
        if (pCf->race_no == 5) {
            if (pCtrl_player->mSpd > 0.0f) {
                pCf->demo_rno = 6;
                pCf->demo_type = 0;
            } else {
                pCf->demo_rno = 3;
                pCf->demo_type = 0;
            }
        } else {
            pCf->demo_rno = 3;
            pCf->demo_type = 1;
        }
        if (pCf->timer > 420) {
            if (pCf->race_no == 5) {
                DAT_00552656 = omake_rank_check(&DAT_004fe920, DAT_004be2e8, DAT_004be330);
                DAT_00552660 = 0;
                DAT_00552664 = 0;
            }
            pCtrl->mRno1 = 2;
            pCtrl->mRno2 = 0;
            pCtrl->mRno3 = 0;
        }
        break;
    case 3:
        Disp_moji_info_to_chariot(6);
        if (near_dist_calc(&DAT_00545210, pCf_player->pChar->mPos) > 1300.0f) DAT_005233af = 1;
        cheer_cnt_add(&DAT_004fe920, -1, 0, -1, 16);
        DAT_00552548 |= 4;
        DAT_00552548 |= 8;
        if (pCf->pPlayer->mRno1 == 2) {
            pCf->demo_rno = 5;
            pCf->demo_type = 0;
        } else {
            pCf->demo_rno = 4;
            pCf->demo_type = 0;
        }
        pCf->timer++;
        if (pCf->race_no == 5) {
            if (pCf->timer > 300) {
                DAT_004ea16c |= 0x800;
                DAT_004be2fa = 1;
                DAT_004be2f8 = 13;
                DAT_004be2f9 = 6;
            }
        } else if (pCf->timer > 420) {
            DAT_00552548 |= 0x20;
            pCf_player->pChar->mRno1 = 68;
            pCf_player->pChar->mRno2 = 3;
        }
        break;
    case 4:
        Disp_moji_info_to_chariot(7);
        if (near_dist_calc(&DAT_00545210, pCf_player->pChar->mPos) > 1300.0f) DAT_005233af = 1;
        cheer_cnt_add(&DAT_004fe920, -1, 0, -1, 16);
        DAT_00552548 |= 4;
        DAT_00552548 |= 8;
        if (pCtrl_player->mSpd > 0.0f) {
            pCf->demo_rno = 6;
            pCf->demo_type = 0;
        } else {
            pCf->demo_rno = 4;
            pCf->demo_type = 1;
        }
        pCf->timer++;
        if (pCf->timer > 300) {
            DAT_004ea16c |= 0x800;
            DAT_004be2fa = 1;
            DAT_004be2f8 = 13;
            DAT_004be2f9 = 6;
        }
        break;
    }

    node_max = node_num_get(&DAT_00545210) - 1;
    for (i = 0; i < pCf->ctrl_num; i++) {
        pCf2 = pCf_tbl[i];
        node = near_node_get(&DAT_00545210, pCf->pChariot_ctrl[i]->mPos, &pCf2->node_dist);
        if (node == 0) break;
        if (pCf2->node_count_old == node_max && node->order_id == 0) pCf2->round++;
        if (pCf2->node_count_old == 0 && node->order_id == node_max) pCf2->round--;
        if (pCf2->node_count == node_max) {
            if ((pCf2->node_count = node->order_id) == 0) {
                if (pCf2->lap_count + 1 <= pCf->lap_max) pCf2->lap_count++;
            }
        } else if (pCf2->lap_count == 0 && pCf2->node_count == 0 && node->order_id == node_max) {
            pCf2->node_count--;
        } else {
            if (ABS(pCf2->node_count - node->order_id) < 2) pCf2->node_count = node->order_id;
        }
        pCf2->node_count_old = node->order_id;
    }

    for (i = 0; i < pCf->ctrl_num - 1; i++) {
        for (j = 0; j < pCf->ctrl_num - i - 1; j++) {
            pCf2 = pCf_tbl[j];
            node = (RACE_ROUTE_NODE *)pCf_tbl[j + 1];
            if (pCf2->total_dist < ((CTRL01_FREE *)node)->total_dist) {
                pCf_tbl[j] = (CTRL01_FREE *)node;
                pCf_tbl[j + 1] = pCf2;
            }
        }
    }
    for (i = 0; i < pCf->ctrl_num; i++) {
        if (pCf_tbl[i]->pChar->mType == 0) pCf->pl_rank = i;
    }
    for (i = 0; i < pCf->ctrl_num; i++) {
        pCf_tbl[i]->rank = i;
    }
    for (i = 0; i < pCf->ctrl_num; i++) {
        if (((CTRL01_FREE *)pCf->pChariot_ctrl[i]->mpFree)->rank == 0) {
            pCf->pTop_chariot = pCf->pChariot_ctrl[i];
            break;
        }
    }

    if (pCf_player->rank == pCf->ctrl_num - 1) {
        if (pCf->last_keep_time > 4) {
            pCf_player->no_last_timer = 0;
        } else {
            if (pCf->last_keep_time < 255) pCf->last_keep_time++;
            if (pCf_player->no_last_timer < 255) pCf_player->no_last_timer++;
        }
    } else {
        if (pCf_player->no_last_timer < 255) pCf_player->no_last_timer++;
        pCf->last_keep_time = 0;
    }

    if (pCf_player->node_count >= 0 && pCf_player->total_dist > 0.0f &&
        pCf_player->lap_count == pCf->lap_no &&
        pCf_player->total_dist > (float)(pCf->lap_no * 91200 + 500)) {
        pCf->lap_no++;
        pCf->lap_time = pCf->total_time - pCf->total_time_old;
        pCf->total_time_old = pCf->total_time;
        if (pCf->lap_time < 3000) DAT_004b1d64 |= 0x80;
        if (pCf->pl_rank == 0) {
            DAT_004b1d64 |= 0x100;
            pCf->top_run_count++;
        }
        if (pCf->top_run_count == pCf->lap_max) DAT_004b1d6c |= 0x1000;
    }
    pCf->chariot_live_num = -1;

    switch (pCf->race_no) {
    case 0:
    case 1:
    case 2:
    case 3:
        switch (pCtrl->mRno2) {
        case 1:
        count = 0;
        kill_count = 0;
        for (i = 0; i < pCf->ctrl_num; i++) {
            pCf2 = pCf_tbl[i];
            if (pCf2->pChar && pCf2 != pCf_player) {
                if (pCf2->pChar->mLife < 0) kill_count++;
                if (pCf2->pChar->mLife < 0 || pCf2->life_r <= 0 || pCf2->life_l <= 0) {
                    count++;
                } else if (pCf->lap_max == pCf2->lap_count) {
                    count = -1;
                    break;
                }
            }
        }
        if (count >= 0) pCf->chariot_live_num = pCf->ctrl_num - count - 1;
        if (pCtrl->mRno2 == 1) {
        if (pCf_player && pCf_player->rank == 0 && pCf_player->lap_count == pCf->lap_max) {
            pCf->completed_flg = 1;
            pCf->completed_timer = 210;
        }
        if (!pCf->race_abort_flg && pCf_player->pChar->mLife >= 0 &&
            (count == pCf->ctrl_num - 1 || pCf->completed_flg)) {
            pCtrl->mRno1 = 1;
            pCtrl->mRno2 = 2;
            pCtrl->mRno3 = 0;
            DAT_005233ae = 3;
            DAT_005233b8 = 1;
            pCf->timer = 0;
            if (kill_count == pCf->ctrl_num - 1) DAT_004b1d64 |= 0x800;
            DAT_004ea16c |= 0x2000000;
            bgm_play_end(&DAT_00555680, 0, 1, 0.5f);
            bgm_play_start(&DAT_00555680, 1, 0, 261, 0.0f, 0xfff0, 0);
            DAT_004ff5b8 = DAT_004ff5bc * 4 / 4;
            DAT_004c8a58 = 0;
            {
                CTRL02_FREE *p = (CTRL02_FREE *)pCtrl->mpFree;
                if (p->total_time < p->lap_max * 2940) DAT_004b1d6c |= 0x4000;
                if (p->slave_hit_bit == (1 << p->lap_max) - 1) DAT_004b1d6c |= 0x2000;
            }
        } else if (count < 0 || pCf_player->pChar->mLife < 0 || pCf->race_abort_flg) {
            pCtrl->mRno1 = 1;
            pCtrl->mRno2 = 3;
            pCtrl->mRno3 = 0;
            DAT_005233ae = 3;
            DAT_005233b8 = 1;
            pCf->timer = 0;
            DAT_004ea16c |= 0x2000000;
            bgm_play_end(&DAT_00555680, 0, 1, 0.5f);
            bgm_play_start(&DAT_00555680, 1, 0, 262, 0.0f, 0xd000, 0);
            DAT_004ff5b8 = 0;
            DAT_004c8a58 = 0;
        }
        }
        }
        break;
    case 4:
        pl_win_flg = -1;
        for (j = 0; j < pCf->ctrl_num; j++) {
            if (pCf_tbl[j]->pChar && pCf_tbl[j] != pCf_player) {
                if (pCf_tbl[j]->pChar->mLife < 0 || (pCf_tbl[j]->life_r <= 0 && pCf_tbl[j]->life_l <= 0)) pl_win_flg = 1;
            } else {
                if (pCf_tbl[j]->pChar->mLife < 0 || (pCf_tbl[j]->life_r <= 0 && pCf_tbl[j]->life_l <= 0) || pCf->race_abort_flg) pl_win_flg = 0;
            }
        }
        if (pCtrl->mRno2 != 1) break;
        if (pl_win_flg == 1) {
            pCtrl->mRno1 = 1;
            pCtrl->mRno2 = 2;
            pCtrl->mRno3 = 0;
            DAT_005233ae = 3;
            DAT_005233b8 = 1;
            pCf->timer = 0;
            DAT_004b1d64 |= 0x800;
            DAT_004ea16c |= 0x2000000;
            bgm_play_end(&DAT_00555680, 0, 1, 0.5f);
            bgm_play_start(&DAT_00555680, 1, 0, 261, 0.0f, 0xfff0, 0);
            DAT_004ff5b8 = DAT_004ff5bc * 4 / 4;
            DAT_004c8a58 = 0;
        } else if (pl_win_flg == 0 || pCf_player->lap_count == pCf->lap_max || pCf_tbl[0]->lap_count == pCf->lap_max) {
            pCtrl->mRno1 = 1;
            pCtrl->mRno2 = 3;
            pCtrl->mRno3 = 0;
            DAT_005233ae = 3;
            DAT_005233b8 = 1;
            pCf->timer = 0;
            DAT_004ea16c |= 0x2000000;
            bgm_play_end(&DAT_00555680, 0, 1, 0.5f);
            bgm_play_start(&DAT_00555680, 1, 0, 262, 0.0f, 0xd000, 0);
            DAT_004ff5b8 = 0;
            DAT_004c8a58 = 0;
        }
        break;
    case 5:
        if (pCtrl_player->mPos[2] > -1500.0f) {
            if (!(pCtrl_player->mPos[0] < -9300.0f) && pCtrl_player->mOld_pos[0] < -9300.0f) pCf_player->lap_count--;
            if (pCtrl_player->mPos[0] < -9300.0f && !(pCtrl_player->mOld_pos[0] < -9300.0f)) pCf_player->lap_count++;
        }
        if (pCtrl->mRno2 != 1) break;
        if (pCf_player->lap_count >= 2) {
            pCtrl->mRno1 = 1;
            pCtrl->mRno2 = 2;
            pCtrl->mRno3 = 0;
            DAT_005233ae = 3;
            DAT_005233b8 = 1;
            pCf->timer = 0;
            pCf->completed_flg = 1;
            pCf->completed_timer = 421;
            DAT_004be319 = 1;
            DAT_004ea16c |= 0x2000000;
            bgm_play_end(&DAT_00555680, 0, 1, 0.5f);
            bgm_play_start(&DAT_00555680, 1, 0, 261, 0.0f, 0xfff0, 0);
            DAT_004ff5b8 = DAT_004ff5bc * 4 / 4;
            DAT_004c8a58 = 0;
        } else {
            if (pCf->kakashi_timer == 0) {
                pCtrl->mRno1 = 1;
                pCtrl->mRno2 = 4;
                pCtrl->mRno3 = 0;
                DAT_005233ae = 3;
                DAT_005233b8 = 1;
                pCf->timer = 0;
                DAT_004ea16c |= 0x2000000;
                bgm_play_end(&DAT_00555680, 0, 1, 0.5f);
                bgm_play_start(&DAT_00555680, 1, 0, 262, 0.0f, 0xd000, 0);
                DAT_004ff5b8 = 0;
                DAT_004c8a58 = 0;
            }
            if (pCf_player->pChar->mLife < 0 || (pCf_player->life_r <= 0 && pCf_player->life_l <= 0)) {
                pCtrl->mRno1 = 1;
                pCtrl->mRno2 = 3;
                pCtrl->mRno3 = 0;
                DAT_005233ae = 3;
                DAT_005233b8 = 1;
                pCf->timer = 0;
                DAT_004ea16c |= 0x2000000;
                bgm_play_end(&DAT_00555680, 0, 1, 0.5f);
                bgm_play_start(&DAT_00555680, 1, 0, 262, 0.0f, 0xd000, 0);
                DAT_004ff5b8 = 0;
                DAT_004c8a58 = 0;
            }
        }
        break;
    }
}

#endif
