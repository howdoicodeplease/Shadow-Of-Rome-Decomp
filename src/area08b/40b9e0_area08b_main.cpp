// Recovered from area08b.cpp: area08b_main at 0x40b9e0, 360 bytes.
// area08b_main: switch, same inline in both cases

#ifndef RECOVERED_AREA08B_MAIN_CPP
#define RECOVERED_AREA08B_MAIN_CPP

class classAREA;

class classPL_WORK {
public:
    char pad0[0x6c3];
    unsigned char m6c3;
};

class classENEMY_MAN {
public:
    int scene_set_num_get(int);
    int scene_kill_cnt_get(int);
};

class classWORK_MAN {
public:
    classPL_WORK *get_pl_work_adr(int, float (*)[4]);
};

class classSAVEDATA {
public:
    void gain_career(int, int);
};

class classCOLOSSEUM {
public:
    void move(int);
};

extern classENEMY_MAN DAT_004e7ce0;
extern classWORK_MAN DAT_004e69e0;
extern classSAVEDATA DAT_00551c00;
extern classCOLOSSEUM DAT_0055f830;
extern short DAT_004be2e0;
extern unsigned char DAT_004c8a58;
extern unsigned int DAT_004ea16c;

void NPC_Gauge_off();
void secall_clear(unsigned char);

static inline void area08b_clear_check()
{
    if (DAT_004e7ce0.scene_set_num_get(1) == DAT_004e7ce0.scene_kill_cnt_get(1)) {
        if (DAT_004e69e0.get_pl_work_adr(0, 0)->m6c3 == 0)
            DAT_00551c00.gain_career(17, 1);
        DAT_004c8a58 = 0;
        DAT_004ea16c |= 0x8000;
        NPC_Gauge_off();
        secall_clear(1);
    }
    DAT_0055f830.move(0);
}

void area08b_main(classAREA *)
{
    switch (DAT_004be2e0) {
    case 1:
        area08b_clear_check();
        break;
    case 3:
        area08b_clear_check();
        break;
    }
}

#endif
