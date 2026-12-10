extern "C" void retail_Vu0_make_matrix_Y__FPA4_fs(void*, short);
extern "C" void ext_00103000(void*, void*, void*);
extern "C" void ext_00103030(void*, void*, void*);

void Vu0_rot_matrix_Y(float out[4][4], float in[4][4], short angle)
{
    unsigned char matrix[64];
    retail_Vu0_make_matrix_Y__FPA4_fs(matrix, angle);
    ext_00103030(out, matrix, in);
}
