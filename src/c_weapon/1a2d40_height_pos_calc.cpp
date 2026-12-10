// height_pos_calc  0x1a2d40  (112 B)  from c_weapon.cpp
// If m397 == 2 and the m384 work byte at +0x4c8 is set, skip the floor
// test and fail; otherwise call classADJ_SCR_LINE::floor_check_pos on
// the +0x3f0 subobject.  Failure stores 0xff7fffff through b and returns
// 0; success returns 1.  Verified byte-exact.

extern "C" int floor_check_pos(void *, float *, float *);

class classWEAPON {
public:
    char pad[0x1000];
    int height_pos_calc(float *a, float *b);
};

int classWEAPON::height_pos_calc(float *a, float *b)
{
    unsigned char *q = (unsigned char *)this;
    if (*(signed char *)(q + 0x397) == 2) {
        unsigned char *w = *(unsigned char **)(q + 0x384);
        if (*(signed char *)(w + 0x4c8) != 0)
            goto zero;
    }
    if (floor_check_pos(q + 0x3f0, a, b) != 0)
        return 1;
zero:
    *(unsigned int *)b = 0xff7fffff;
    return 0;
}
