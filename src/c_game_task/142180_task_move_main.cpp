// Recovered from c_game_task.cpp: task_move_main at 0x142180, 1488 bytes.
// group3 clean C

#ifndef RECOVERED_TASK_MOVE_MAIN_CPP
#define RECOVERED_TASK_MOVE_MAIN_CPP

// classGAME_TASK::task_move_main at 0x142180, 1488 bytes (c_game_task.cpp).
// One frame of the in-game task. When the task is stopped (mMode == 0xff)
// only the event scheduler and the clear check run. Otherwise it moves the
// shadow, background loader and managers, then either runs the event frame
// (area flag 0x40000000) or the normal frame of players, enemies, NPCs,
// objects and weapons, then the light, effects, cockpit, shadows and each
// screen's OT and fog, and finally the clear check and sub task check.

struct QWORD {
    unsigned int w[4];
};

class classSCR {
public:
    void entry(unsigned int no);
    void set_scene_fog_c();
};

struct GAME_TASK_SCR {
    unsigned char _pad_0[0x10];
    classSCR Scr;                  // +0x10
    unsigned char _pad_11[0x200 - 0x11];
    QWORD Ot[2][0x101];            // +0x200
};

class classGAME_TASK {
public:
    unsigned char _pad_0[2];
    unsigned char mMode;           // +0x02
    unsigned char _pad_3[6];
    unsigned char mScr_num;        // +0x09
    unsigned char _pad_a[0x44a4 - 0xa];
    int mPlay_time;                // +0x44a4
    signed char mPlay_time_on;     // +0x44a8

    void task_move_main();
    int game_clear_check();
    void sub_task_exec_check();
    void suspiction_bgm_check();
    void pl_weapon_backup();
};

class classEVENT { public: int ev_scheduler_main(); };
class classSHADOW { public: void move(); void draw(); };
class classFREE_MAN { public: int background_load_main(); };
class classENEMY_MAN {
public:
    void suspicion_history_make();
    void em_flag_frame_init();
    void append_manage();
    void battle_manage_prev();
    void battle_manage_after();
    void view_camera_move();
    void suspicion_check();
    void alert_timer_draw();
};
class classWORK_MAN {
public:
    void update(int no);
    void ctrl_move(unsigned char mode);
    void player_move();
    void player_after_move();
    void enemy_move();
    void npc_move();
    void om_move();
    void weapon_move();
    void act_move();
    void player_recalc();
    void enemy_recalc();
    void npc_recalc();
};
class classADJ_SCR_MAN { public: void prepare(int mode); };
class classEFC_SYS_COMMON { public: void move(unsigned int mode); void entry(); };
class classEFC_SYS : public classEFC_SYS_COMMON {
public:
    void move_ready();
    void move_before();
    void entry_after();
};
class classPARTICLE { public: void init(); void draw(); };
class classSCR_BLOOD { public: void ready(); void draw(); };
class classCOCKPIT { public: void move_ready(); void move(); void entry(); };
class classHIT_MAN { public: void que_clear(); void hit_check(); };
class classSCREEN_EFFECT { public: void prepare(); };
class classAREA { public: void area_main(); };
class classLOCKON_MAN { public: void que_clear(); };
class classAVOID_OBJ_MAN { public: void prepare(); };
class classWEAPON_SUPPLY { public: void weapon_supply_main(); };
class classEM_SHARING_MAN { public: void scheduler(); };
class classWORLD_UNIT_MAN { public: void enemy_move(); void npc_move(); };
class classSALVO_CHECK { public: void move(); };
class classENEMY_PLOT { public: void indicate_area_manage(); };
class classCAMERA_CTRL { public: void move(); };
class classNOISE_SPOT_MAN { public: void move(); };
class classMESS_SEQ { public: int seq_move(int no, unsigned short id, unsigned char lang); };
class classMESSAGE { public: int set(short no, unsigned char col, unsigned int flag); };
class classLIGHT { public: int move(); };
class classACT_ATR { public: int pl_hit_check(); };
class classSHADOW_CTRL { public: void move(); };
class classSCREFC { public: int move(); };
class classWATER_CTRL { public: void move(); };
class classMD_SYS { public: void clut_changer(); void tex_mover(); };

void Dma_ot_init(QWORD *pOt, unsigned int num);

extern classEVENT DAT_0053e080;
extern classSHADOW DAT_00564980;
extern classFREE_MAN DAT_00551140;
extern classENEMY_MAN DAT_004e7ce0;
extern classWORK_MAN DAT_004e69e0;
extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern classEFC_SYS DAT_004e7490;
extern classPARTICLE DAT_00560970;
extern classSCR_BLOOD DAT_0055f960;
extern classCOCKPIT DAT_004ff610;
extern classHIT_MAN DAT_004b1c08 __attribute__((section(".sdata")));
extern classSCREEN_EFFECT DAT_004e6980;
extern classAREA DAT_004ea0d0;
extern classLOCKON_MAN DAT_004e7080;
extern classAVOID_OBJ_MAN DAT_00556c50;
extern classWEAPON_SUPPLY DAT_0055f8e0;
extern classEM_SHARING_MAN DAT_00558540;
extern classWORLD_UNIT_MAN DAT_00526aa0;
extern classSALVO_CHECK DAT_0055fd00;
extern classENEMY_PLOT DAT_00556a10;
extern classCAMERA_CTRL DAT_00523230;
extern classNOISE_SPOT_MAN DAT_00503af0;
extern classMESS_SEQ DAT_004f57d0;
extern classMESSAGE DAT_004f0830;
extern classLIGHT DAT_00503b80;
extern classACT_ATR DAT_004e8080;
extern classSHADOW_CTRL DAT_00568960;
extern classSCREFC DAT_00547280;
extern classWATER_CTRL DAT_0055f7d0;
extern classMD_SYS DAT_004d3b70;

extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004ea170;
extern unsigned char DAT_004ea14a;
extern unsigned short DAT_0053e320;
extern unsigned char DAT_00551407;

void classGAME_TASK::task_move_main()
{
    int i;
    int no;

    if (mMode == 0xff) {
        DAT_0053e080.ev_scheduler_main();
        game_clear_check();
        return;
    }
    DAT_00564980.move();
    DAT_00551140.background_load_main();
    DAT_004e7ce0.suspicion_history_make();
    DAT_004e69e0.update(-1);
    DAT_004c8a60.prepare(1);
    DAT_004c8ad0.prepare(1);
    DAT_004e7ce0.em_flag_frame_init();
    DAT_004e7490.move_ready();
    DAT_00560970.init();
    DAT_0055f960.ready();
    if ((DAT_004ea16c & 0x40000000) == 0) {
        if ((DAT_004ea16c & 0x4000) == 0) {
            DAT_004ff610.move_ready();
        }
        if ((DAT_004ea170 & 0x40000000) == 0 && (DAT_004ea170 & 0x80000000) == 0) {
            DAT_004b1c08.que_clear();
        }
        DAT_004e6980.prepare();
        DAT_004e69e0.ctrl_move(0);
    }
    if ((DAT_004ea170 & 0x200000) == 0) {
        DAT_004ea0d0.area_main();
    }
    if ((DAT_004ea170 & 0x200000) == 0 && mPlay_time_on != 0 && mPlay_time != 0x7fffffff) {
        mPlay_time++;
    }
    if ((DAT_004ea16c & 0x40000000) != 0) {
        if (DAT_0053e080.ev_scheduler_main() == 1) {
            goto end;
        }
        no = DAT_004f57d0.seq_move(0, DAT_0053e320, DAT_00551407);
        if (no >= 0) {
            DAT_004f0830.set(no, 0xff, 0);
        }
        DAT_004e69e0.ctrl_move(0);
        DAT_004e69e0.act_move();
        DAT_004e69e0.om_move();
        DAT_004e69e0.weapon_move();
        DAT_004e69e0.ctrl_move(1);
    } else {
        suspiction_bgm_check();
        if ((DAT_004ea170 & 0x40000000) == 0 && (DAT_004ea170 & 0x80000000) == 0) {
            DAT_004e7080.que_clear();
        }
        DAT_00556c50.prepare();
        DAT_0055f8e0.weapon_supply_main();
        DAT_004e69e0.player_move();
        DAT_004e69e0.player_after_move();
        DAT_004e69e0.ctrl_move(2);
        DAT_004e7ce0.append_manage();
        DAT_00558540.scheduler();
        DAT_004e7ce0.battle_manage_prev();
        DAT_00526aa0.enemy_move();
        DAT_004e69e0.enemy_move();
        DAT_004e7ce0.battle_manage_after();
        DAT_00526aa0.npc_move();
        DAT_004e69e0.npc_move();
        DAT_004e7ce0.view_camera_move();
        DAT_004e69e0.om_move();
        DAT_004e69e0.weapon_move();
        DAT_004e69e0.player_recalc();
        DAT_004e69e0.enemy_recalc();
        DAT_004e69e0.npc_recalc();
        if ((DAT_004ea16c & 0x1000000) == 0) {
            pl_weapon_backup();
        }
        DAT_004e69e0.ctrl_move(1);
        if ((DAT_004ea170 & 0x800000) == 0) {
            DAT_004e7ce0.suspicion_check();
            DAT_0055fd00.move();
            DAT_00556a10.indicate_area_manage();
        }
        DAT_004e7ce0.alert_timer_draw();
        DAT_00523230.move();
        if ((DAT_004ea170 & 0x40000000) == 0 && (DAT_004ea170 & 0x80000000) == 0) {
            DAT_004b1c08.hit_check();
        }
        DAT_00503af0.move();
    }
    DAT_00503b80.move();
    DAT_0055f960.draw();
    DAT_004e7490.move_before();
    DAT_004e7490.move(0);
    DAT_004e7490.entry();
    DAT_004e7490.entry_after();
    DAT_00560970.draw();
    DAT_004e8080.pl_hit_check();
    if ((DAT_004ea16c & 0x40000000) == 0) {
        if ((DAT_004ea170 & 0x8000) == 0) {
            DAT_004ff610.move();
        }
        if ((DAT_004ea16c & 0x4000) == 0) {
            DAT_004ff610.entry();
        }
    }
    DAT_00568960.move();
    DAT_00564980.draw();
    DAT_00547280.move();
    DAT_0055f7d0.move();
    for (i = 0; i < mScr_num; i++) {
        Dma_ot_init(((GAME_TASK_SCR *)this)[i].Ot[DAT_004ea14a], 0x101);
        ((GAME_TASK_SCR *)this)[i].Scr.entry(i);
        ((GAME_TASK_SCR *)this)[i].Scr.set_scene_fog_c();
    }
    DAT_004d3b70.clut_changer();
    DAT_004d3b70.tex_mover();
end:
    if (game_clear_check() == 0) {
        sub_task_exec_check();
    }
}

#endif
