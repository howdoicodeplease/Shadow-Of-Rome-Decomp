// Recovered from area024.cpp: Tabans_speech_control1 at 0x37a170, 780 bytes.

// Recovered from area024.cpp: Tabans_speech_control1 at 0x37a170, 780 bytes.
// Plays the first Tabans speech in three lines. Each line plays its voice at
// a fixed point in the arena and, when the camera point is within 500 units
// of it, shows its subtitle (mode 4 when the subtitle flag is set, else 1).
// The next line follows after a fixed wait. The last subtitle is cleared when
// the speech ends; returns 0 then and 1 while it is still running. Type 0
// resets it.

#ifndef RECOVERED_TABANS_SPEECH_CONTROL1_CPP
#define RECOVERED_TABANS_SPEECH_CONTROL1_CPP

#include "include/vu0.h"

class classMESSAGE {
public:
    void set(short no, unsigned char mode, unsigned int flag);
    void queue_update(short no, unsigned char mode);
};

extern unsigned char DAT_004b1ec4 __attribute__((section(".sdata")));
extern unsigned char DAT_004b1ec8 __attribute__((section(".sdata")));
extern classMESSAGE DAT_004f0830;
extern float * DAT_00507e20;
extern unsigned char DAT_0055140f;

extern "C" void se_call(unsigned int, int, float *, unsigned int, signed char, unsigned char);
float Fpu_distance(float *, float *);

extern "C" unsigned char Tabans_speech_control1(unsigned char type)
{
    sceVu0FVECTOR pos;
    sceVu0FVECTOR cam_pos;
    float distance;

    if (type == 0) {
        DAT_004b1ec4 = 0;
        DAT_004b1ec8 = 0;
        return 1;
    }
    pos[0] = 1083.808f;
    pos[1] = 96.0f;
    pos[2] = -2444.195f;
    pos[3] = 1.0f;
    switch (DAT_004b1ec4) {
    case 0:
        se_call(0x1020f00, 577, pos, 0, 0, 0);
        sceVu0CopyVector(cam_pos, DAT_00507e20);
        cam_pos[3] = 1.0f;
        distance = Fpu_distance(cam_pos, pos);
        if (distance < 500.0f) {
            DAT_004f0830.set(30, DAT_0055140f ? 4 : 1, 0);
        }
        DAT_004b1ec4 = 1;
        DAT_004b1ec8 = 80;
        break;
    case 1:
        DAT_004b1ec8--;
        if (DAT_004b1ec8 == 0) {
            se_call(0x2020f00, 578, pos, 0, 0, 0);
            sceVu0CopyVector(cam_pos, DAT_00507e20);
            cam_pos[3] = 1.0f;
            distance = Fpu_distance(cam_pos, pos);
            if (distance < 500.0f) {
                DAT_004f0830.set(31, DAT_0055140f ? 4 : 1, 0);
            }
            DAT_004b1ec4 = 2;
            DAT_004b1ec8 = 144;
        }
        break;
    case 2:
        DAT_004b1ec8--;
        if (DAT_004b1ec8 == 0) {
            se_call(0x3020f00, 579, pos, 0, 0, 0);
            sceVu0CopyVector(cam_pos, DAT_00507e20);
            cam_pos[3] = 1.0f;
            distance = Fpu_distance(cam_pos, pos);
            if (distance < 500.0f) {
                DAT_004f0830.set(32, DAT_0055140f ? 4 : 1, 0);
            }
            DAT_004b1ec4 = 3;
            DAT_004b1ec8 = 142;
        }
        break;
    case 3:
        DAT_004b1ec8--;
        if (DAT_004b1ec8 == 0) {
            DAT_004f0830.queue_update(32, 255);
            DAT_004b1ec4 = 0;
            DAT_004b1ec8 = 0;
            return 0;
        }
        break;
    }
    return 1;
}

#endif
