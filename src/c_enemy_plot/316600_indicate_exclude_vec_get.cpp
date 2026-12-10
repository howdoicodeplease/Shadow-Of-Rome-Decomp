extern "C" int FUN_00103000(float*, void*, float*);

class EMPLOT_INDICATE_AREA_WORK;

class classENEMY_PLOT {
public:
    int indicate_exclude_vec_get(EMPLOT_INDICATE_AREA_WORK* work, float* out);
};

int classENEMY_PLOT::indicate_exclude_vec_get(EMPLOT_INDICATE_AREA_WORK* work, float* out)
{
    unsigned char* w = (unsigned char *)work;
    if (*(unsigned char *)(w + 1) != 2 || *(unsigned char *)(w + 2) != 3) {
        return 0;
    }
    float v[4];
    v[1] = 0;
    v[0] = 0;
    v[2] = *(float *)(w + 0x28) * 2.0f;
    v[3] = 0;
    FUN_00103000(out, w + 0x30, v);
    return 1;
}
