// Recovered from c_wind.cpp: move at 0x2451c0, 620 bytes.
// classWIND::move; rad_round(r, a) inline with r += a

#ifndef RECOVERED_MOVE_CPP
#define RECOVERED_MOVE_CPP

class classWIND {
public:
    float mSpd_x;
    float mSpd_y;
    float mSpd_z;
    float mSpd_w;
    float mAdd_x;
    float mAdd_y;
    float mAdd_z;
    float mAdd_w;
    unsigned char mBe_flag;
    unsigned char mDir_range;
    unsigned short mDir_base;
    float mDir_cycle_add;
    float mSpd_base;
    float mSpd_range;
    float mSpd_cycle_add;
    float mAcl;
    float mDir_rand;
    float mDir_timer;
    float mSpd_rand;
    float mSpd_timer;
    float mDirection;
    float mSpeed;
    void move();
};

extern unsigned int DAT_004ea170;

extern "C" float FUN_0011f6b0(float);
extern "C" float FUN_0011f410(float);

inline float rad_round(float r, float a)
{
    r += a;
    if (!(r <= 6.2831855f)) {
        r -= 6.2831855f;
    } else if (r < 0.0f) {
        r += 6.2831855f;
    }
    return r;
}

void classWIND::move()
{
    float rate_x;
    float rate_z;

    if (mBe_flag == 0 || (DAT_004ea170 & 0x10000000)) {
        return;
    }
    mDir_rand = 3.96f * mDir_rand * (1.0f - mDir_rand);
    mDir_timer = rad_round(mDir_timer, mDir_cycle_add * mDir_rand);
    rate_x = 6.2831855f * mDir_range / 360.0f * mDir_rand;
    mDirection = 3.1415927f * mDir_base / 2048.0f + rate_x * FUN_0011f6b0(mDir_timer);
    mSpd_rand = 3.96f * mSpd_rand * (1.0f - mSpd_rand);
    mSpd_timer = rad_round(mSpd_timer, mSpd_cycle_add * mSpd_rand);
    mSpeed = mSpd_base + mSpd_range * mSpd_rand * FUN_0011f6b0(mSpd_timer);
    rate_x = FUN_0011f6b0(mDirection);
    rate_z = FUN_0011f410(mDirection);
    mSpd_x = rate_x * mSpeed;
    mSpd_z = rate_z * mSpeed;
    mAdd_x = rate_x * mAcl;
    mAdd_z = rate_z * mAcl;
}

#endif
