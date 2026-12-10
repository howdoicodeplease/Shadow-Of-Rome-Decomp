// Recovered from area053.cpp: area053_prog at 0x2a3f40, 768 bytes.
// GAME_FLAG struct form for the stage bytes; && chain for the door step

// Recovered from area053.cpp: area053_prog at 0x2a3f40, 768 bytes.
// Area 053. The entry sets the lock-on model and the door attribute; entry 0
// also clears the door's open bit and advances the story stage to 18/1.
// Entry 0's updates open the door once its attribute is touched and replay
// the ambient sound every 600 frames. Entries 0 and 2 run the torch sounds.

#ifndef RECOVERED_AREA053_PROG_CPP
#define RECOVERED_AREA053_PROG_CPP

struct ACT_ATR_PARAM {
    unsigned char _pad_0[4];
    unsigned short mFlag;           // +0x4
};

class classAREA;
class classACT_ATR;
class classLOCKON_MAN;

extern classLOCKON_MAN DAT_004e7080;
extern classACT_ATR DAT_004e8080;
extern int DAT_005558d0;
extern short DAT_004be2e0;
struct GAME_FLAG {
    unsigned int mFlag[0xb5];       // +0x0
    unsigned char m2d4;             // +0x2d4
    unsigned char m2d5;             // +0x2d5
};

extern GAME_FLAG DAT_00552230;
#define FLAG (DAT_00552230.mFlag)
#define DAT_00552504 (DAT_00552230.m2d4)
#define DAT_00552505 (DAT_00552230.m2d5)
extern unsigned char DAT_004ea0d0;
extern unsigned int DAT_004ea16c;
extern int DAT_004b1d4c __attribute__((section(".sdata")));

extern "C" void pl_check_model_set(classLOCKON_MAN *, int);
extern "C" ACT_ATR_PARAM * data_get(classACT_ATR *, unsigned char, unsigned char, unsigned char);
extern "C" ACT_ATR_PARAM * act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
void Torch_SE_Controler_053(int rno);

void area053_prog(classAREA * pArea, int rno)
{
    ACT_ATR_PARAM * ptr;

    if (rno == 0) {
        pl_check_model_set(&DAT_004e7080, 0);
        if ((ptr = data_get(&DAT_004e8080, 5, 0, 255))) ptr->mFlag |= 2;
        switch (DAT_004be2e0) {
        case 0:
            DAT_005558d0 = 1;
            if ((ptr = data_get(&DAT_004e8080, 5, 0, 255))) ptr->mFlag &= ~2;
            if (DAT_00552505 == 18) {
                FLAG[1] |= 0x100000;
            }
            if (DAT_00552505 < 18) {
                DAT_00552505 = 18;
                DAT_00552504 = 1;
                FLAG[1] &= ~0x100000;
                FLAG[1] &= ~0x200000;
                FLAG[1] &= ~0x400000;
                FLAG[1] &= ~0x800000;
                FLAG[1] &= ~0x1000000;
                FLAG[1] &= ~0x2000000;
            } else if (DAT_00552505 == 18) {
                if (DAT_00552504 <= 0) {
                    DAT_00552504 = 1;
                    FLAG[1] &= ~0x2000000;
                }
            }
        case 2:
            Torch_SE_Controler_053(rno);
            break;
        case 1:
            break;
        }
    } else {
        switch (DAT_004be2e0) {
        case 0:
            if (!DAT_004ea0d0) {
                DAT_004ea0d0++;
            } else if (DAT_004ea0d0 == 1 && act_atr_check(&DAT_004e8080, 0, 5, 0, 255)) {
                DAT_004ea0d0++;
                DAT_004ea16c |= 0x8000;
            }
            if (DAT_004b1d4c == 0) {
                se_call(0x60c00, 1328, 0, 0, 0, 0);
                DAT_004b1d4c = 600;
            }
            DAT_004b1d4c--;
        case 2:
            Torch_SE_Controler_053(rno);
            break;
        }
    }
}

#endif
