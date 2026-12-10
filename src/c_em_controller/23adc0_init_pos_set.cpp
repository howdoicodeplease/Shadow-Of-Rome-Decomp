// Recovered from c_em_controller.cpp: classEM_CONTROLLER::init_pos_set at
// Clean C: copies pos to +0x820 and stores dir/area_no as shorts at +0x830/+0x832.

#include "include/vu0.h"
class classEM_CONTROLLER {
public:
    char pad0[0x820];
    float mInit_pos[4];     // +0x820
    short mInit_dir;        // +0x830
    short mInit_area_no;    // +0x832
    void init_pos_set(float* pos, int dir, int area_no);
};

void classEM_CONTROLLER::init_pos_set(float* pos, int dir, int area_no)
{
    sceVu0CopyVector(mInit_pos, pos);
    mInit_dir = dir;
    mInit_area_no = area_no;
}
