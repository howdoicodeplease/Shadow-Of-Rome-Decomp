extern "C" void retail_Vu0_make_matrix_XYZ__FPA4_fPs(void*, void*);
extern "C" void ext_00103000(void*, void*, void*);

class _JNT_WK;

void Om_make_virtual_matrix_XYZ(_JNT_WK* jnt, float* out)
{
    float m[4];
    retail_Vu0_make_matrix_XYZ__FPA4_fPs((void *)jnt, (char *)jnt + 192);
    ext_00103000(m, (void *)jnt, out);
    ((float *)((char *)jnt + 0x30))[0] = out[0] - m[0];
    ((float *)((char *)jnt + 0x30))[1] = out[1] - m[1];
    ((float *)((char *)jnt + 0x30))[2] = out[2] - m[2];
}
