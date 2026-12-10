#ifndef RECOVERED_CALC_VECTOR_CPP
#define RECOVERED_CALC_VECTOR_CPP

// Recovered from calc.cpp: Calc_vector at 0x1320d0, 180 bytes.
// Builds a rotation matrix (0x103328), wraps the 12-bit angle to [-2048,2048)
// and scales it by 2*pi/4096 (0x3ac90fdb), rotates in place (0x103518), then
// transforms the (spd_x, spd_y, spd_z, 0) vector by the matrix into ret
// (0x103000).  The wrap must be written if (a > 2048) a -= 4096; so the
// slti lands in at.

extern "C" void func_103328(float *);
extern "C" void func_103518(float *, float *, float);
extern "C" void func_103000(float *, float *, float *);

void Calc_vector(float (*ret)[4], int ang, float spd_x,
                 float spd_y, float spd_z)
{
    float spd_vector[4];
    float spd_matrix[16];
    int a;

    func_103328(spd_matrix);
    a = ang & 0xfff;
    if (a > 2048)
        a -= 4096;
    func_103518(spd_matrix, spd_matrix, (float)a * 0.0015339808f);
    spd_vector[0] = spd_x;
    spd_vector[1] = spd_y;
    spd_vector[2] = spd_z;
    spd_vector[3] = 0;
    func_103000((float *)ret, spd_matrix, spd_vector);
}

#endif
