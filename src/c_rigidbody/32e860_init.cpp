// Recovered from c_rigidbody.cpp: init at 0x32e860, 156 bytes.
// group 2; data 0x46eb30

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

// Recovered from c_rigidbody.cpp: classRIGIDBODY::init at 0x32e860, 156 bytes.
// init
// Verified byte-exact. The two 0.5 multiplies must stay as separate
// statements through locals h and a: one nested expression lets MWCC
// commute the first mul.s. Build with --data 0x46eb30 and gp 0x4b8a70.

#ifndef RECOVERED_RIGIDBODY_INIT_CPP
#define RECOVERED_RIGIDBODY_INIT_CPP

#include "include/vu0.h"

class classRIGIDBODY {
public:
    float m0;                      // +0x00
    unsigned char _pad_4[0x10 - 4];
    float m10;                     // +0x10
    float m14;                     // +0x14
    float m18;                     // +0x18
    int m1c;                       // +0x1c
    void init(void);
};

extern "C" void set_posture(classRIGIDBODY *, float *, void *);

void classRIGIDBODY::init(void)
{
    float r;

    m0 = 294.52432f;
    float h = 0.5f;
    r = m0 * h;
    float a = h * r;
    r = a;
    float s = 0.4f * r;
    m10 = s;
    m14 = s;
    m18 = s;
    m1c = 0;
    sceVu0FVECTOR pos = {0.0f, 0.0f, 0.0f, 1.0f};
    sceVu0FMATRIX rot = {
        {1.0f, 0.0f, 0.0f, 0.0f},
        {0.0f, 1.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 1.0f, 0.0f},
        {0.0f, 0.0f, 0.0f, 1.0f}
    };
    set_posture(this, pos, rot);
}

#endif

#endif
