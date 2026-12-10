#ifndef RECOVERED_C_ADJ_SCR_FLOOR_CHECK_CPP
#define RECOVERED_C_ADJ_SCR_FLOOR_CHECK_CPP

// Recovered from c_adj_scr.cpp: classADJ_SCR_CYLINDER::floor_check at
// 0x1562c0, 28 bytes. Forwards to the cylinder floor test with a scratch
// height local.

class classADJ_SCR_CYLINDER {
public:
    int floor_check(float* pHeight);
};

extern "C" int Adj_scr_cylinder_floor_check(classADJ_SCR_CYLINDER* pScr,
                                            float* pHeight, float* pLocal);

int classADJ_SCR_CYLINDER::floor_check(float* pHeight)
{
    double local[2];
    return Adj_scr_cylinder_floor_check(this, pHeight, (float*)&local[0]);
}

#endif
