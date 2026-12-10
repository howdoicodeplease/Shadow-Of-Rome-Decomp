// Recovered from wep_opt.cpp: Wp07_prog at 0x2735e0, 416 bytes.
// Wp07_prog

#ifndef RECOVERED_WP07_PROG_CPP
#define RECOVERED_WP07_PROG_CPP

// Wp07_prog  0x2735e0  (416 bytes)  from c_weapon.cpp
// Weapon 07 per-frame program: mode 0 takes damage and keeps its hit entry
// alive, mode 9 breaks, mode 11 runs the fall sub-modes, any other mode
// sets the hit power (3000 for type 7) and marks the weapon done.
//
// Cases are listed in reverse of retail's compare order (the dispatcher
// probes them backwards) with the bodies in source order.

class classADJ_OBJ {
public:
    void prepare();
};

void Obj_adjust(classADJ_OBJ *pAdj, unsigned int flag);

struct HIT_WORK {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x82 - 1];
    short mPower;                   // +0x82
};

class classHIT {
public:
    HIT_WORK *get_hit_work_adr(int no);
};

class classHIT_MAN {
public:
    void hit_entry(classHIT *pHit);
};

extern classHIT_MAN Hit_man __attribute__((section(".sdata")));

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mType;            // +0x2
    unsigned char _pad_3[0x15 - 3];
    unsigned char mRno;             // +0x15
    unsigned char _pad_16[0x280 - 0x16];
    classADJ_OBJ mAdj;              // +0x280
    unsigned char _pad_281[0x28c - 0x281];
    unsigned int mFlag;             // +0x28c
    unsigned char _pad_290[0x382 - 0x290];
    short mLife;                    // +0x382
    unsigned char _pad_384[0x397 - 0x384];
    signed char mMode;              // +0x397
    unsigned char _pad_398;
    signed char mMode2;             // +0x399
    unsigned char _pad_39a[0x3e1 - 0x39a];
    unsigned char m3e1;             // +0x3e1
    unsigned char _pad_3e2[0x4b0 - 0x3e2];
    classHIT mHit;                  // +0x4b0
    int damage_check(unsigned int type, int flag);
    void life_set(int type, int val);
    void jnt_param_set(int no);
};

void wp07_prog_break(classWEAPON *pWep);
void wp07_prog_other_fall(classWEAPON *pWep);

void Wp07_prog(classWEAPON *pWep)
{
    int dmg;

    pWep->mAdj.prepare();
    switch (pWep->mMode) {
    case 0:
        pWep->mFlag &= ~1;
        if ((dmg = pWep->damage_check(1, 1)))
            pWep->life_set(0, -dmg);
        if (pWep->mLife > 0) {
            pWep->mHit.get_hit_work_adr(0)->mFlag = 0;
            Hit_man.hit_entry(&pWep->mHit);
            pWep->m3e1 = 0;
        }
        break;
    case 9:
        wp07_prog_break(pWep);
        pWep->mFlag |= 1;
        break;
    case 11:
        switch (pWep->mMode2) {
        case 0:
            switch (pWep->mRno) {
            case 0:
                pWep->jnt_param_set(2);
                pWep->mRno++;
                break;
            case 1:
                break;
            }
            break;
        case 6:
            wp07_prog_other_fall(pWep);
            break;
        }
        break;
    default:
        if (pWep->mType == 7)
            pWep->mHit.get_hit_work_adr(0)->mPower = 3000;
        else
            pWep->mHit.get_hit_work_adr(0)->mPower = 0;
        pWep->mFlag |= 1;
        break;
    }
    Obj_adjust(&pWep->mAdj, 0);
}

#endif
