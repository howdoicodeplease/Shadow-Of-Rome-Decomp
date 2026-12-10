// Recovered from c_character.cpp: hold_pos_dist_check at 0x1b4180, 140 bytes.
// sqrtf() is the sqrt.s intrinsic; the |dis0-dis1| must be a ternary inside the comparison, cast to bool (andi 0xff)

#ifndef RECOVERED_HOLD_POS_DIST_CHECK_CPP
#define RECOVERED_HOLD_POS_DIST_CHECK_CPP

extern "C" float sqrtf(float);

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x90];
    float pos[3];
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    float pos[3];
    int hold_pos_dist_check(classOBJ_MODEL* pBase, float* ofs, float ck_dist);
};

int classCHARACTER::hold_pos_dist_check(classOBJ_MODEL* pBase, float* ofs, float ck_dist)
{
    float dis0 = sqrtf((pos[0] - pBase->pos[0]) * (pos[0] - pBase->pos[0]) +
                       (pos[1] - pBase->pos[1]) * (pos[1] - pBase->pos[1]) +
                       (pos[2] - pBase->pos[2]) * (pos[2] - pBase->pos[2]));
    float dis1 = sqrtf(ofs[0] * ofs[0] + ofs[1] * ofs[1] + ofs[2] * ofs[2]);
    float dis = dis0 - dis1;
    return (bool)(((dis < 0.0f) ? -dis : dis) <= ck_dist);
}

#endif
