// Recovered from c_physics.cpp: physics_jnt_enable at 0x32c340, 764 bytes.
// small clean C

#ifndef RECOVERED_PHYSICS_JNT_ENABLE_CPP
#define RECOVERED_PHYSICS_JNT_ENABLE_CPP

// classPHYSICS::physics_jnt_enable(unsigned int, float *, float)  0x32c340  (764 bytes)
// Overload taking a random rotation power: fills the static wg vector with
// three random rotation speeds (each a Mersenne Twister draw, bit 14 only,
// recentred and scaled by rot_random_power) and enables joint jnt_no with
// speed and wg.

#ifndef RECOVERED_PHYSICS_JNT_ENABLE_RND_CPP
#define RECOVERED_PHYSICS_JNT_ENABLE_RND_CPP

class classRANDOM {
public:
    unsigned int mt[624];          // +0x000
    unsigned int mti;              // +0x9c0
};

struct PHYSICS_DATA {
    unsigned char _pad_0[0x6a];
    unsigned short jnt_num;
};

class classPHYSICS {
public:
    PHYSICS_DATA *pData;
    void physics_jnt_enable(unsigned int jnt_no, float *speed, float rot_random_power);
    void physics_jnt_enable(unsigned int jnt_no, float *speed, float *rot_speed);
};

extern classRANDOM DAT_00544840;
// physics_jnt_enable's static sceVu0FVECTOR wg.
extern float DAT_00558530[4];

extern "C" void next_table(classRANDOM *);

inline unsigned int rand_uint(classRANDOM *pRnd)
{
    unsigned int y;

    if (pRnd->mti >= 624) {
        next_table(pRnd);
    }
    y = pRnd->mt[pRnd->mti++];
    y ^= y >> 11;
    y ^= (y << 7) & 0x9d2c5680;
    y ^= (y << 15) & 0xefc60000;
    y ^= y >> 18;
    return y;
}

void classPHYSICS::physics_jnt_enable(unsigned int jnt_no, float *speed, float rot_random_power)
{
    if (jnt_no >= pData->jnt_num)
        return;
    DAT_00558530[0] = rot_random_power * (0.00125f * ((float)(rand_uint(&DAT_00544840) & 0x4000) - 8172.0f));
    DAT_00558530[1] = rot_random_power * (0.00125f * ((float)(rand_uint(&DAT_00544840) & 0x4000) - 8172.0f));
    DAT_00558530[2] = rot_random_power * (0.00125f * ((float)(rand_uint(&DAT_00544840) & 0x4000) - 8172.0f));
    physics_jnt_enable(jnt_no, speed, DAT_00558530);
}

#endif

#endif
