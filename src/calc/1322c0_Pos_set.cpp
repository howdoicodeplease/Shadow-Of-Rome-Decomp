// Recovered from calc.cpp: Pos_set at 0x1322c0, 196 bytes.

#ifndef RECOVERED_POS_SET_CPP
#define RECOVERED_POS_SET_CPP

// Sibling clone of Pos_set2 (0x1321f0) onto Pos_set (0x1322c0) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// Recovered from calc.cpp: Pos_set at 0x1321f0, 196 bytes.
// Calc_vector plus one output vector: func_103328 builds the matrix, the 12-bit angle is wrapped and scaled by 2*pi/4096, func_103518 rotates it, func_103000 writes the transformed (spd_x, spd_y, spd_z, 0) vector to a 16-byte local, and func_103220(pos, pos, local) applies it. The extra local is what grows the frame from 144 to 160 bytes.

#ifndef RECOVERED_POS_SET2_CPP
#define RECOVERED_POS_SET2_CPP

extern "C" void func_103328(float *);
extern "C" void func_103518(float *, float *, float);
extern "C" void func_103000(float *, float *, float *);
extern "C" void func_103220(float (*)[4], float (*)[4], float *);

class classOBJ_MODEL {
public:
    unsigned char _pad_0[144];
    float mPos[4];
    unsigned char _pad_1[18];
    short mAng;
};

void Pos_set(classOBJ_MODEL *pObj, float spd_x, float spd_y, float spd_z)
{
    float spd_vector[4];
    float spd_out[4];
    float spd_matrix[16];
    int a;
    int ang = pObj->mAng;

    func_103328(spd_matrix);
    a = ang & 0xfff;
    if (a > 2048)
        a -= 4096;
    func_103518(spd_matrix, spd_matrix, (float)a * 0.0015339808f);
    spd_out[0] = spd_x;
    spd_out[1] = spd_y;
    spd_out[2] = spd_z;
    spd_out[3] = 0;
    func_103000(spd_vector, spd_matrix, spd_out);
    func_103220((float (*)[4])pObj->mPos, (float (*)[4])pObj->mPos, spd_vector);
}

#endif

#endif
