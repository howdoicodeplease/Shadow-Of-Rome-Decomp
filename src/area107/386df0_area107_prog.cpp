// Recovered from area107.cpp: area107_prog at 0x386df0, 720 bytes.
// clean C; area045_prog pattern (volatile scene mask, switch for the single case)

// area107_prog at 0x386df0 (area107.cpp)
// Colosseum area 107. The entry sets up the colosseum and, for the escort
// round, advances the scenario (scene 41, step 3), reserves the NPC work
// and shows the NPC gauge. Each update moves the colosseum (a result ends
// the area) or, in the escort round, moves the audience and ends the area
// once every enemy of the scene is killed.

#ifndef RECOVERED_AREA107_PROG_CPP
#define RECOVERED_AREA107_PROG_CPP

class classAREA;
struct COLOSSEUM_INFO;

class classCOLOSSEUM {
public:
    void area_init(COLOSSEUM_INFO *, int);
    signed char move(int);
};

class classAUDIENCE {
public:
    void move(void);
};

class classENEMY_MAN {
public:
    int scene_set_num_get(int);
    int scene_kill_cnt_get(int);
};

class classWORK_MAN {
public:
    void *malloc(unsigned int, unsigned int, unsigned int, unsigned int);
};

extern classCOLOSSEUM DAT_0055f830;
extern COLOSSEUM_INFO DAT_00478640;
extern classAUDIENCE DAT_004fe920;
extern classENEMY_MAN DAT_004e7ce0;
extern classWORK_MAN DAT_004e69e0;
extern short DAT_004be2e0;
extern unsigned char DAT_004c8a58;
extern short DAT_0055f8f4;
extern unsigned char DAT_0055f8e7;
extern unsigned char DAT_00552504;
extern volatile unsigned char DAT_00552505;
extern volatile unsigned int DAT_00552234;
extern unsigned int DAT_004ea16c;

void NPC_Gauge_on(unsigned char);
void secall_clear(unsigned char);

void area107_prog(classAREA *pArea, int rno)
{
    signed char ret;

    if (rno == 0) {
        if (DAT_004be2e0 == 0) {
            DAT_0055f830.area_init(&DAT_00478640, 1);
        }
        if (DAT_004be2e0 == 2) {
            DAT_0055f830.area_init(&DAT_00478640, 0);
            DAT_004c8a58 = 1;
        }
        DAT_0055f8f4 = 0;
        DAT_0055f8e7 = 0;
        switch (DAT_004be2e0) {
        case 2:
            unsigned char scene = DAT_00552505;
            if (scene < 41) {
                DAT_00552505 = 41;
                DAT_00552504 = 3;
                DAT_00552234 &= ~0x00100000;
                DAT_00552234 &= ~0x00200000;
                DAT_00552234 &= ~0x00400000;
                DAT_00552234 &= ~0x00800000;
                DAT_00552234 &= ~0x01000000;
                DAT_00552234 &= ~0x02000000;
            } else if (scene == 41 && DAT_00552504 < 3) {
                DAT_00552504 = 3;
                DAT_00552234 &= ~0x02000000;
            }
            DAT_004e69e0.malloc(12, 51, 2, 0);
            DAT_0055f8e7 = 0;
            DAT_0055f8f4 = 1;
            NPC_Gauge_on(13);
            break;
        }
    } else {
        switch (DAT_004be2e0) {
        case 0:
            ret = DAT_0055f830.move(0);
            if (ret) {
                DAT_004ea16c |= 0x8000;
                secall_clear(1);
            }
            break;
        case 2:
            DAT_004fe920.move();
            if (DAT_004e7ce0.scene_set_num_get(1) == DAT_004e7ce0.scene_kill_cnt_get(1)) {
                DAT_004c8a58 = 0;
                DAT_004ea16c |= 0x8000;
                secall_clear(1);
            }
            break;
        }
    }
}

#endif
