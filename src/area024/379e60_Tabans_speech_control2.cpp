// Recovered from area024.cpp: Tabans_speech_control2 at 0x379e60, 780 bytes.

// Recovered from area024.cpp: Tabans_speech_control2 at 0x379e60, 780 bytes.
// Plays the second Tabans speech in three lines. Each line plays its voice at
// a fixed point in the arena and, when the camera point is within 500 units
// of it, shows its subtitle (mode 4 when the subtitle flag is set, else 1).
// The next line follows after a fixed wait. The last subtitle is cleared when
// the speech ends; returns 0 then and 1 while it is still running. Type 0
// resets it.

#ifndef RECOVERED_TABANS_SPEECH_CONTROL2_CPP
#define RECOVERED_TABANS_SPEECH_CONTROL2_CPP

#include "include/vu0.h"

class classMESSAGE {
public:
    void set(short no, unsigned char mode, unsigned int flag);
    void queue_update(short no, unsigned char mode);
};

extern unsigned char DAT_004b1ecc __attribute__((section(".sdata")));
extern unsigned char DAT_004b1ed0 __attribute__((section(".sdata")));
extern classMESSAGE DAT_004f0830;
extern float * DAT_00507e20;
extern unsigned char DAT_0055140f;

extern "C" void se_call(unsigned int, int, float *, unsigned int, signed char, unsigned char);
float Fpu_distance(float *, float *);

extern "C" unsigned char Tabans_speech_control2(unsigned char type)
{
    sceVu0FVECTOR pos;
    sceVu0FVECTOR cam_pos;
    float distance;

    if (type == 0) {
        DAT_004b1ecc = 0;
        DAT_004b1ed0 = 0;
        return 1;
    }
    pos[0] = 616.997f;
    pos[1] = 86.875f;
    pos[2] = -2062.415f;
    pos[3] = 1.0f;
    switch (DAT_004b1ecc) {
    case 0:
        se_call(0x1030f00, 580, pos, 0, 0, 0);
        sceVu0CopyVector(cam_pos, DAT_00507e20);
        cam_pos[3] = 1.0f;
        distance = Fpu_distance(cam_pos, pos);
        if (distance < 500.0f) {
            DAT_004f0830.set(33, DAT_0055140f ? 4 : 1, 0);
        }
        DAT_004b1ecc = 1;
        DAT_004b1ed0 = 189;
        break;
    case 1:
        DAT_004b1ed0--;
        if (DAT_004b1ed0 == 0) {
            se_call(0x2030f00, 581, pos, 0, 0, 0);
            sceVu0CopyVector(cam_pos, DAT_00507e20);
            cam_pos[3] = 1.0f;
            distance = Fpu_distance(cam_pos, pos);
            if (distance < 500.0f) {
                DAT_004f0830.set(34, DAT_0055140f ? 4 : 1, 0);
            }
            DAT_004b1ecc = 2;
            DAT_004b1ed0 = 199;
        }
        break;
    case 2:
        DAT_004b1ed0--;
        if (DAT_004b1ed0 == 0) {
            se_call(0x3030f00, 582, pos, 0, 0, 0);
            sceVu0CopyVector(cam_pos, DAT_00507e20);
            cam_pos[3] = 1.0f;
            distance = Fpu_distance(cam_pos, pos);
            if (distance < 500.0f) {
                DAT_004f0830.set(35, DAT_0055140f ? 4 : 1, 0);
            }
            DAT_004b1ecc = 3;
            DAT_004b1ed0 = 187;
        }
        break;
    case 3:
        DAT_004b1ed0--;
        if (DAT_004b1ed0 == 0) {
            DAT_004f0830.queue_update(35, 255);
            DAT_004b1ecc = 0;
            DAT_004b1ed0 = 0;
            return 0;
        }
        break;
    }
    return 1;
}

#endif
