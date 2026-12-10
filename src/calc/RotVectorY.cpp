extern "C" void retail_Vu0_make_matrix_Y__FPA4_fs(void*, short);
extern "C" void ext_00103000(void*, void*, void*);
extern "C" void ext_00103030(void*, void*, void*);

void RotVectorY(float* out, float* in, short angle)
{
    unsigned char matrix[64];
    retail_Vu0_make_matrix_Y__FPA4_fs(matrix, angle);
    ext_00103000(out, matrix, in);
}
