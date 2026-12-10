extern "C" void retail_Vu0_make_matrix_Y__FPA4_fs(void*, short);
extern "C" void retail_Vu0_make_matrix_X__FPA4_fs(void*, short);
extern "C" void retail_Vu0_make_matrix_Z__FPA4_fs(void*, short);
extern "C" void ext_00103030(void*, void*, void*);

void Vu0_make_matrix_YXZ(float out[4][4], short* ang)
{
    unsigned char m[64];
    retail_Vu0_make_matrix_Y__FPA4_fs((void *)out, ang[1]);
    retail_Vu0_make_matrix_X__FPA4_fs(m, ang[0]);
    ext_00103030((void *)out, (void *)out, m);
    retail_Vu0_make_matrix_Z__FPA4_fs(m, ang[2]);
    ext_00103030((void *)out, (void *)out, m);
}
