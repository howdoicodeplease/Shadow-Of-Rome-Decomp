#ifndef RECOVERED_C_WEAPON_DAMAGE_CHECK_CPP
#define RECOVERED_C_WEAPON_DAMAGE_CHECK_CPP

// Recovered from c_weapon.cpp: classWEAPON::damage_check at 0x1a3dd0, 160 B.
// Reads hit work `id` through the classHIT at +0x4b0, and when damage_attr has
// bit 63 (or, with flag == 0, any of bits 34..39) reports damage_result;
// all_param_clear runs on the hit and the damage (0 if not reported) returns.

struct HIT_WORK {
    char pad0[0x6a];
    unsigned short damage_result;
    char pad1[0x78 - 0x6c];
    unsigned long damage_attr;
};

class classHIT {
public:
    int mWork_num;
    HIT_WORK *mpWork_adr;
    void *mpParent;

    HIT_WORK *get_hit_work_adr(int id);
    void all_param_clear();
};

class classWEAPON {
public:
    char pad0[0x4b0];
    classHIT mHit;

    int damage_check(unsigned int id, int flag);
};

int classWEAPON::damage_check(unsigned int id, int flag)
{
    HIT_WORK *pHit_wk;
    unsigned long attr;
    int damage = 0;

    pHit_wk = mHit.get_hit_work_adr(id);
    attr = pHit_wk->damage_attr;
    if ((attr & 0x8000000000000000UL) != 0) {
        if (flag != 0 || (attr & 0xfc00000000UL) != 0) {
            pHit_wk = mHit.get_hit_work_adr(id);
            damage = pHit_wk->damage_result;
        }
    }
    mHit.all_param_clear();
    return damage;
}

#endif
