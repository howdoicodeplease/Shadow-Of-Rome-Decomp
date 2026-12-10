// Recovered from area0f0.cpp: Survival_move at 0x3fcad0, 544 bytes.
// big10 clean C

#ifndef RECOVERED_SURVIVAL_MOVE_CPP
#define RECOVERED_SURVIVAL_MOVE_CPP

// Survival_move  0x3fcad0  (544 bytes)
// from area0f0.cpp.  Survival mode round control: totals the score, and when
// the colosseum round ends either jumps to a random next arena (bases switch
// after five rounds) or, on defeat, records the rank and leaves.

class classENEMY_MAN {
public:
    int scene_kill_char_cnt_get(int no);
};

class classCOLOSSEUM {
public:
    int move(int no);
};

class classAUDIENCE {
public:
    unsigned char omake_rank_check(unsigned short area, int value);
};

class classPLAYER {
public:
    char pad0[0x382];
    short m382;                     // +0x382
};

class classAREA {
public:
    char pad0[0x10];
    unsigned int mScore;            // +0x10
    int area_jump_req_set(unsigned char req_id, unsigned short area_no, unsigned char door_no, unsigned char scene_no);
};

extern unsigned short DAT_004be2e8;
extern short DAT_004be31a;
extern int DAT_004be31c;
extern classPLAYER *DAT_004e6e60;
extern unsigned int DAT_004ec270;
extern unsigned char DAT_00552656;
extern int DAT_00552660;
extern int DAT_00552664;
extern classENEMY_MAN DAT_004e7ce0;
extern classCOLOSSEUM DAT_0055f830;
extern classAUDIENCE DAT_004fe920;

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

void Survival_move(classAREA *pArea, unsigned short scene_base0, unsigned short scene_base1)
{
    unsigned char next_scene;
    signed char ret;
    short area;

    DAT_004be31c = pArea->mScore + DAT_004e7ce0.scene_kill_char_cnt_get(0);
    if (DAT_004be31c > 99999)
        DAT_004be31c = 99999;
    ret = DAT_0055f830.move(0);
    if (ret > 0) {
        pArea->mScore += DAT_004e7ce0.scene_kill_char_cnt_get(0);
        if (pArea->mScore > 99999)
            pArea->mScore = 99999;
        if (++DAT_004be31a >= 6)
            next_scene = scene_base1;
        else
            next_scene = scene_base0;
        next_scene += (unsigned char)(RAND_STEP() % 5);
        area = DAT_004be2e8 + 1;
        if (area > 242)
            area = 240;
        pArea->area_jump_req_set(1, area, 0, next_scene);
        if (DAT_004be31a > 9998)
            DAT_004be31a = 9998;
    } else if (ret < 0) {
        DAT_004e6e60->m382 = 0;
        DAT_00552656 = DAT_004fe920.omake_rank_check(DAT_004be2e8, DAT_004be31c);
        DAT_00552660 = 0;
        DAT_00552664 = 0;
        pArea->area_jump_req_set(4, 7, 34, 255);
    }
}

#endif
