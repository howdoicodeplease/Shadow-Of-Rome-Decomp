// Recovered from c_rigidbody.cpp: set_posture at 0x32e740, 288 bytes.

// set_posture at 0x32e740, 288 bytes.

#ifndef RECOVERED_SET_POSTURE_CPP
#define RECOVERED_SET_POSTURE_CPP

#include "include/vu0.h"

class classRIGIDBODY {
public:
    void set_posture(float * pos, float (*rot)[4]);
};

void classRIGIDBODY::set_posture(float * pos, float (*rot)[4])
{
    sceVu0FVECTOR clear_vec = {0.0f, 0.0f, 0.0f, 0.0f};

    sceVu0CopyVector((float *)((char *)this + 0x20), pos);
    sceVu0CopyMatrix((float (*)[4])((char *)this + 0x30), rot);

    sceVu0CopyVector((float *)((char *)this + 0x70), clear_vec);
    sceVu0CopyVector((float *)((char *)this + 0x90), clear_vec);
    sceVu0CopyVector((float *)((char *)this + 0xa0), clear_vec);
    sceVu0CopyVector((float *)((char *)this + 0xb0), clear_vec);
    sceVu0CopyVector((float *)((char *)this + 0x80), clear_vec);

    sceVu0CopyMatrix((float (*)[4])((char *)this + 0xc0),
                     (float (*)[4])((char *)this + 0x30));

    *(float *)((char *)this + 0xf0) = *(float *)((char *)this + 0x20);
    *(float *)((char *)this + 0xf4) = *(float *)((char *)this + 0x24);
    *(float *)((char *)this + 0xf8) = *(float *)((char *)this + 0x28);
    *(float *)((char *)this + 0xfc) = 1.0f;
    *(float *)((char *)this + 0x100) = 0.0f;
    *(float *)((char *)this + 0x104) = 0.0f;
}

#endif
