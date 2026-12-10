// Recovered from c_emnpc_core.cpp: pos_location_info_calc at 0x248890, 248 bytes.
// pos_location_info_calc

#ifndef RECOVERED_POS_LOCATION_INFO_CALC_CPP
#define RECOVERED_POS_LOCATION_INFO_CALC_CPP

// classEMNPC_CORE::pos_location_info_calc at 0x248890 (248 bytes, c_emnpc_core.cpp).

class classWORK_CORE;

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];             // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir;                // +0xb2
    int pos_location_info_calc(float * tg_pos, float * pDist, short * pDir, short * pAng);
};

extern "C" float Vu0_distance(float *, float *);
extern "C" short Dir_get(float, float, float, float);
extern "C" short Dir_diff_get(int, int);
extern "C" int Obstruct_check(classWORK_CORE *, float *, float *, unsigned int);

int classEMNPC_CORE::pos_location_info_calc(float * tg_pos, float * pDist, short * pDir, short * pAng)
{
    float dist;
    short dir;
    short ang;
    int sight;

    sight = 1;
    dist = Vu0_distance(mPos, tg_pos);
    dir = Dir_get(mPos[0], mPos[2], tg_pos[0], tg_pos[2]);
    ang = Dir_diff_get(mDir, dir);
    if (pDist)
        *pDist = dist;
    if (pDir)
        *pDir = dir;
    if (pAng)
        *pAng = ang;
    if (!Obstruct_check((classWORK_CORE *)this, tg_pos, mPos, 261))
        sight = 0;
    return sight;
}

#endif
