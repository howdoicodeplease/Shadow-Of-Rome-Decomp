// Recovered from area062.cpp: area062_prog at 0x39b2b0, 408 bytes.
// big10 clean C

// area062_prog at 0x39b2b0, 408 bytes.
// Area 062 per-frame program. On the first frame it starts the area's
// ambient sound and, once the play time counter reaches 360, raises the
// story stage to 53. Then it runs the snorer (asleep while the counter is
// under 360) and the torch sounds.

#ifndef RECOVERED_AREA062_PROG_CPP
#define RECOVERED_AREA062_PROG_CPP

class classAREA;

extern unsigned short DAT_00552b30;
extern volatile unsigned int DAT_00552234;
extern unsigned char DAT_00552504;
extern unsigned char DAT_00552505;

extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
void Snorer_move_062(int routine, unsigned char check_no);
void Torch_SE_Controler_062(int);

#define STAGE_SET(stage, sub) \
    if (DAT_00552505 < (stage)) { \
        DAT_00552504 = (sub); \
        DAT_00552505 = (stage); \
        DAT_00552234 &= ~0x100000; \
        DAT_00552234 &= ~0x200000; \
        DAT_00552234 &= ~0x400000; \
        DAT_00552234 &= ~0x800000; \
        DAT_00552234 &= ~0x1000000; \
        DAT_00552234 &= ~0x2000000; \
    } else if (DAT_00552505 == (stage) && DAT_00552504 < (sub)) { \
        DAT_00552504 = (sub); \
        DAT_00552234 &= ~0x2000000; \
    }

static inline void stage_set(unsigned char stage, unsigned char sub)
{
    STAGE_SET(stage, sub)
}

void area062_prog(classAREA *pArea, int init)
{
    unsigned short time;

    time = DAT_00552b30;
    if (init == 0) {
        init = 1;
        se_call(0x200c00, 1568, 0, 0, 0, 0);
        if (time >= 360) {
            stage_set(53, 0);
        }
    }
    Snorer_move_062(init, time >= 360);
    Torch_SE_Controler_062(init);
}

#endif
