// Recovered from area0cf.cpp: area0cf_prog at 0x3ebc70, 544 bytes.
// big10 clean C

#ifndef RECOVERED_AREA0CF_PROG_CPP
#define RECOVERED_AREA0CF_PROG_CPP

// area0cf_prog  0x3ebc70  (544 bytes)
// from area0cf.cpp.  Area 0cf script: on entry sets the area's colosseum
// table and story stage (69, sub 3); afterwards raises the clear flag once
// every enemy of scene 1 is killed.

class classAREA;
class classENEMY_MAN {
public:
    int scene_set_num_get(int scene);
    int scene_kill_cnt_get(int scene);
};

extern short DAT_004be2e0;
extern unsigned int DAT_004ea16c;
struct GAME_FLAG {
    unsigned int mFlag[0xb5];       // +0x0
    unsigned char m2d4;             // +0x2d4
    unsigned char m2d5;             // +0x2d5
};

extern GAME_FLAG DAT_00552230;
#define DAT_00552234 (DAT_00552230.mFlag[1])
#define DAT_00552504 (DAT_00552230.m2d4)
#define DAT_00552505 (DAT_00552230.m2d5)
extern short DAT_0055f8f4;
extern void *DAT_0055f8ec;
extern unsigned char DAT_0055f8e7;
extern char DAT_00476f70[];
extern classENEMY_MAN DAT_004e7ce0;

void NPC_Gauge_on(unsigned char);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

static inline void STAGE_SET_B(unsigned char stage, unsigned char sub)
{
    if (DAT_00552505 < stage) {
        DAT_00552505 = stage;
        DAT_00552504 = sub;
        DAT_00552234 &= ~0x100000;
        DAT_00552234 &= ~0x200000;
        DAT_00552234 &= ~0x400000;
        DAT_00552234 &= ~0x800000;
        DAT_00552234 &= ~0x1000000;
        DAT_00552234 &= ~0x2000000;
    } else if (DAT_00552505 == stage && DAT_00552504 < sub) {
        DAT_00552504 = sub;
        DAT_00552234 &= ~0x2000000;
    }
}

void area0cf_prog(classAREA *pArea, int rno)
{
    if (rno == 0) {
        DAT_0055f8f4 = 0;
        DAT_0055f8ec = DAT_00476f70;
        DAT_0055f8e7 = 0;
        switch (DAT_004be2e0) {
        case 0:
            NPC_Gauge_on(10);
            se_call(0x350c00, 3312, 0, 0, 0, 0);
            break;
        }
        if (DAT_00552505 == 69)
            DAT_00552234 |= 0x400000;
        STAGE_SET_B(69, 3);
    } else {
        switch (DAT_004be2e0) {
        case 0:
            if (DAT_004e7ce0.scene_set_num_get(1) == DAT_004e7ce0.scene_kill_cnt_get(1))
                DAT_004ea16c |= 0x8000;
            break;
        }
    }
}

#endif
