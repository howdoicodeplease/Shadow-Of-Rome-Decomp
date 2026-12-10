// Recovered from c_em_sharing.cpp: classEM_SHARING::sight_search_entry at
// Clean C: sight_search plus the target pointer and the mode byte.

#include "include/vu0.h"
class classOBJ_MODEL;
class classEM_SHARING {
public:
    char pad0[0x70];
    unsigned char mSight_flag;          // +0x70
    char pad71[2];
    unsigned char mSight_mode;          // +0x73
    classOBJ_MODEL* mpSight_target;     // +0x74
    char pad78[4];
    short mSight_ang_x;                 // +0x7c
    short mSight_ang;                   // +0x7e
    float mSight_pos[4];                // +0x80
    float mSight_rad;                   // +0x90
    short mSight_dir;                   // +0x94
    void sight_search_entry(float* null_pos, classOBJ_MODEL* pTarget, float sight_rad, short sight_ang, short sight_ang_x, int sight_dir);
};

void classEM_SHARING::sight_search_entry(float* null_pos, classOBJ_MODEL* pTarget, float sight_rad, short sight_ang, short sight_ang_x, int sight_dir)
{
    sceVu0CopyVector(mSight_pos, null_pos);
    mpSight_target = pTarget;
    mSight_rad = sight_rad;
    mSight_ang_x = sight_ang_x;
    mSight_ang = sight_ang;
    mSight_dir = sight_dir;
    mSight_flag = 1;
    mSight_mode = 5;
}
