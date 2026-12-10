extern float DAT_004232f0[];



void Vu0_make_matrix_Z(float (*m)[4], short angle)
{
    int a = angle & 0xfff;
    float s = DAT_004232f0[a];
    float c = DAT_004232f0[(angle + 0x400) & 0xfff];
    m[0][0] = c; m[0][1] = s; m[0][2] = 0.0f; m[0][3] = 0.0f;
    m[1][0] = -s; m[1][1] = c; m[1][2] = 0.0f; m[1][3] = 0.0f;
    m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
    m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
}
