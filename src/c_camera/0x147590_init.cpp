// classCAMERA::init  0x147590  (168 B)  from c_camera.cpp
// Resets the camera matrix and projection.  Writes the two 4x4 blocks at
// +0x40..+0x5c and +0x00..+0x1c (identity columns with -1.0f at +0x44/+0x58),
// clears the three shorts at +0x20/+0x22/+0x24, then computes
// +0x3c = 224.0f / f(0.4101524f), where f is the 0x11f798 float helper, and
// finishes with set(0).
//
// The store order matters: +0x40 block first, then +0x00 block, then the
// shorts.  The divisor constant is 0x43600000 = 224.0f, not 360.0f.
// Verified byte-exact.

class classCAMERA {
public:
    char pad[0x100];
    void set(unsigned short);
    void init();
};

extern "C" float g_11f798(float);

void classCAMERA::init()
{
    char *p = (char *)this;
    *(float *)(p + 0x40) = 0.0f;
    *(float *)(p + 0x44) = -1.0f;
    *(float *)(p + 0x48) = 0.0f;
    *(float *)(p + 0x4c) = 1.0f;
    *(float *)(p + 0x50) = 0.0f;
    *(float *)(p + 0x54) = 0.0f;
    *(float *)(p + 0x58) = -1.0f;
    *(float *)(p + 0x5c) = 1.0f;
    *(float *)(p + 0x00) = 0.0f;
    *(float *)(p + 0x04) = 0.0f;
    *(float *)(p + 0x08) = 0.0f;
    *(float *)(p + 0x0c) = 1.0f;
    *(float *)(p + 0x10) = 0.0f;
    *(float *)(p + 0x14) = 0.0f;
    *(float *)(p + 0x18) = 0.0f;
    *(float *)(p + 0x1c) = 1.0f;
    *(unsigned short *)(p + 0x20) = 0;
    *(unsigned short *)(p + 0x22) = 0;
    *(unsigned short *)(p + 0x24) = 0;
    float s = g_11f798(0.4101524f);
    *(float *)(p + 0x3c) = 224.0f / s;
    set(0);
}
