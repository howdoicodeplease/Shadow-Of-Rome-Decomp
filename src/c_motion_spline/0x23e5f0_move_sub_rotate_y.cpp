extern "C" void retail_Vu0_make_matrix_Y__FPA4_fs(void*, short);
extern "C" void ext_00103000(void*, void*, void*);

struct SPLINE_MOTION_WORK {
    unsigned char _pad[0x330];
};

class classMOTION_SPLINE {
public:
    void move_sub_rotate_y(short dir_y, unsigned int work_attr);
    unsigned char _pad0[0x1d0];
    SPLINE_MOTION_WORK* mpSpline_motion_work;
    unsigned char _pad1[0x24];
    signed char mMotion_work_no_tbl[4];
};

void classMOTION_SPLINE::move_sub_rotate_y(short dir_y, unsigned int work_attr)
{
    int idx = mMotion_work_no_tbl[work_attr & 3];
    SPLINE_MOTION_WORK* p;
    if (idx < 0) {
        p = 0;
    }
    else {
        p = &mpSpline_motion_work[idx];
    }
    if (p != 0) {
        unsigned char matrix[64];
        retail_Vu0_make_matrix_Y__FPA4_fs(matrix, dir_y);
        ext_00103000((void*)((char*)p + 0x20), matrix, (void*)((char*)p + 0x20));
    }
    return;
}
