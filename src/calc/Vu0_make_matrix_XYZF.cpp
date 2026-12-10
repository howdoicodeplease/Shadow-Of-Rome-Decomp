extern "C" void FUN_00103470(float (*m)[4], float *src, float angle);
extern "C" void FUN_00103518(float (*m)[4], float *src, float angle);
extern "C" void FUN_001033c8(float (*m)[4], float *src, float angle);
extern float DAT_004273f0[];

void Vu0_make_matrix_XYZF(float (*m)[4], float *ang)
{
    FUN_00103470(m, DAT_004273f0, ang[0]);
    FUN_00103518(m, (float *)m, ang[1]);
    FUN_001033c8(m, (float *)m, ang[2]);
}
