#ifndef RECOVERED_C_CHARACTER_COM_MOTION_RATE_SET_CPP
#define RECOVERED_C_CHARACTER_COM_MOTION_RATE_SET_CPP

// Recovered from c_character.cpp: classCHARACTER::com_motion_rate_set at
// 0x1babb0, 132 bytes.  Clamps rate to [0.0f, 1.0f], then forwards it to
// mpMotion->blend_rate_set(rate, attr) (0x23e6f0) and to the second
// virtual method of the same object (vtable+0xc) with attr.

class classMOTION_SPLINE {
public:
    virtual int check0(int mode);
    virtual int check1(int mode);
    void blend_rate_set(float rate, unsigned int work_attr);
};

class classCHARACTER {
public:
    char pad0[0x21c];
    classMOTION_SPLINE *mpMotion;

    void com_motion_rate_set(float rate, unsigned int attr);
};

void classCHARACTER::com_motion_rate_set(float rate, unsigned int attr)
{
    if (rate < 0.0f)
        rate = 0.0f;
    else if (rate > 1.0f)
        rate = 1.0f;
    mpMotion->blend_rate_set(rate, attr);
    mpMotion->check1(attr);
}

#endif
