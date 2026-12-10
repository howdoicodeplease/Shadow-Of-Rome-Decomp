// Recovered from c_om.cpp: damage_check at 0x1988e0, 220 bytes.
// classOM::damage_check

#ifndef RECOVERED_DAMAGE_CHECK_CPP
#define RECOVERED_DAMAGE_CHECK_CPP

// classOM::damage_check  0x1988e0  (220 bytes)
// Reads the damage hit entry: on a valid damage copies the hit's attack
// direction words, sums the hit damage (flag & 1) and the object's extra
// damage (flag & 2), then clears the entry.

struct HIT_WORK {
    char pad0[0x6a];
    unsigned short damage_result;   // +0x6a
    char pad1[0x78 - 0x6c];
    unsigned long damage_attr;      // +0x78
    char pad2[0xa0 - 0x80];
    int mA0;                        // +0xa0
    int mA4;                        // +0xa4
};

class classHIT {
public:
    int mWork_num;
    HIT_WORK *mpWork_adr;
    void *mpParent;

    HIT_WORK *get_hit_work_adr(int id);
    void param_clear(int id);
};

class classCHARACTER {
public:
    char pad0[0x306];
    short mDamage_add;              // +0x306
    char pad1[0x430 - 0x308];
    classHIT mHit;                  // +0x430
    char pad2[0x47c - 0x43c];
    int m47c;                       // +0x47c
    int m480;                       // +0x480

    int com_damage_param_get(int id);
};

class classOM : public classCHARACTER {
public:
    int damage_check(unsigned int id, unsigned int flag);
};

int classOM::damage_check(unsigned int id, unsigned int flag)
{
    HIT_WORK *pHit_wk;
    int damage = 0;

    pHit_wk = mHit.get_hit_work_adr(id);
    if (pHit_wk) {
        if (pHit_wk->damage_attr & 0x8000000000000000UL) {
            com_damage_param_get(id);
            m47c = pHit_wk->mA0;
            m480 = pHit_wk->mA4;
            if (flag & 1)
                damage += mHit.get_hit_work_adr(id)->damage_result;
            if (flag & 2)
                damage += mDamage_add;
        }
        mHit.param_clear(id);
    }
    return damage;
}

#endif
