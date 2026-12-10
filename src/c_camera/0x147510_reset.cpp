extern "C" float FUN_0011f798(float);

class classCAMERA {
public:
    void reset();
};

void classCAMERA::reset()
{
    unsigned int* self = (unsigned int*)this;

    self[0] = 0;
    self[1] = 0;
    self[2] = 0;
    self[3] = 0x3f800000;
    self[4] = 0;
    self[5] = 0;
    self[6] = 0;
    self[7] = 0x3f800000;
    *(unsigned short *)(((char*)self + 0x20)) = 0;
    *(unsigned short *)(((char*)self + 0x22)) = 0;
    *(unsigned short *)(((char*)self + 0x24)) = 0;
    float f = FUN_0011f798(0.4101524f);
    *(float *)(((char*)self + 0x3c)) = 224.0f / f;
    return;
}
