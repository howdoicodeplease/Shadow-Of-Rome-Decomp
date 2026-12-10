// Recovered from area0e7.cpp: area0e7_prog at 0x3be9b0, 952 bytes.
// single-case switches on get_scene_no

// Recovered from area0e7.cpp: area0e7_prog at 0x3be9b0, 952 bytes.
// Area 0e7. The entry advances the story stage by the day counter, picks
// the door state from the scene number, closes the door attribute and, on
// the first visit, starts the ambient sounds. Later updates (first visit
// only) handle the exit and the rumour voice, then keep the sounds running.

#ifndef RECOVERED_AREA0E7_PROG_CPP
#define RECOVERED_AREA0E7_PROG_CPP

struct ACT_ATR_PARAM {
    unsigned char _pad_0[4];
    unsigned short mFlag;           // +0x4
};

class classAREA;
class classACT_ATR;
class classSAVEDATA;

struct GAME_FLAG {
    unsigned int mFlag[0xb5];       // +0x0
    unsigned char m2d4;             // +0x2d4
    unsigned char m2d5;             // +0x2d5
};

extern GAME_FLAG DAT_00552230;
#define FLAG (DAT_00552230.mFlag)
#define DAT_00552504 (DAT_00552230.m2d4)
#define DAT_00552505 (DAT_00552230.m2d5)

extern classACT_ATR DAT_004e8080;
extern classSAVEDATA DAT_00551c00;
extern unsigned short DAT_00552b30;
extern unsigned short DAT_004be2e8;
extern unsigned char DAT_004e74a5;
extern short DAT_004e7cf4;
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_004b1f78 __attribute__((section(".sdata")));

extern "C" unsigned short get_scene_no(classSAVEDATA *, unsigned short);
extern "C" ACT_ATR_PARAM * data_get(classACT_ATR *, unsigned char, unsigned char, unsigned char);
extern "C" ACT_ATR_PARAM * act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
void Torch_SE_Controler_0e7(int rno);
void Roman_Soldier_Rumor_voice_control(unsigned char flag);

void area0e7_prog(classAREA * pArea, int rno)
{
    float pos[4] __attribute__((aligned(16)));
    ACT_ATR_PARAM * ptr;

    pos[0] = 6637.0f;
    pos[1] = 15.0f;
    pos[2] = -280.0f;
    pos[3] = 1.0f;

    if (rno == 0) {
        if (DAT_00552b30 >= 416) {
            if (DAT_00552505 < 57) {
                DAT_00552504 = 0;
                DAT_00552505 = 57;
                FLAG[1] &= ~0x100000;
                FLAG[1] &= ~0x200000;
                FLAG[1] &= ~0x400000;
                FLAG[1] &= ~0x800000;
                FLAG[1] &= ~0x1000000;
                FLAG[1] &= ~0x2000000;
            } else if (DAT_00552505 == 57) {
                if (DAT_00552504 < 0) {
                    DAT_00552504 = 0;
                    FLAG[1] &= ~0x2000000;
                }
            }
        } else if (DAT_00552b30 >= 380) {
            if (DAT_00552505 == 54) {
                FLAG[1] |= 0x200000;
            }
        }
        if (get_scene_no(&DAT_00551c00, DAT_004be2e8) > 0) {
            DAT_004e74a5 = 1;
        } else {
            DAT_004e74a5 = 254;
        }
        if ((ptr = data_get(&DAT_004e8080, 5, 1, 255))) ptr->mFlag &= ~2;
        DAT_004b1f78 = 0;
        switch (get_scene_no(&DAT_00551c00, DAT_004be2e8)) {
        case 0:
            se_call(0x210c00, 3696, 0, 0, 0, 0);
            Torch_SE_Controler_0e7(rno);
            se_call(0x100c00, 3697, pos, 0, 0, 0);
            break;
        }
    } else switch (get_scene_no(&DAT_00551c00, DAT_004be2e8)) {
    case 0:
        if (act_atr_check(&DAT_004e8080, 0, 5, 0, 255)) {
            DAT_004ea16c |= 0x8000;
        }
        if (act_atr_check(&DAT_004e8080, 0, 5, 1, 255)) {
            if ((ptr = data_get(&DAT_004e8080, 5, 1, 255))) ptr->mFlag |= 2;
            DAT_004b1f78 = 1;
        }
        if (DAT_004b1f78) {
            Roman_Soldier_Rumor_voice_control(DAT_004b1f78);
            DAT_004b1f78 = 127;
        }
        if (DAT_004e7cf4 == 3) {
            DAT_004b1f78 = 0;
            Roman_Soldier_Rumor_voice_control(0);
        }
        Torch_SE_Controler_0e7(rno);
        se_call(0x100c00, 3697, pos, 4, 0, 0);
        break;
    }
}

#endif
