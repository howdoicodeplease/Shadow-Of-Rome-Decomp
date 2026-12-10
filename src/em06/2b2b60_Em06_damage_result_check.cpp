// Recovered from em06.cpp: Em06_damage_result_check at 0x2b2b60, 196 bytes.
// Em06_damage_result_check matched (group2)

#ifndef RECOVERED_EM06_DAMAGE_RESULT_CHECK_CPP
#define RECOVERED_EM06_DAMAGE_RESULT_CHECK_CPP

// Em06_damage_result_check at 0x2b2b60 (em06.cpp).

class classHIT;
class classEMNPC_EX;

struct HIT_WORK {
    unsigned char _pad_0[0x6a];
    unsigned short m6a;            // +0x6a
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x248];
    float m248;                    // +0x248
    unsigned char _pad_24c[0x430 - 0x24c];
    unsigned char mHit[0x4c4 - 0x430]; // +0x430
    void * m4c4;                   // +0x4c4
    unsigned char _pad_4c8[5];
    signed char m4cd;              // +0x4cd
    unsigned char _pad_4ce[0x738 - 0x4ce];
    int m738;                      // +0x738
};

extern "C" void damage_start(classEMNPC_CORE *, int, int);
extern "C" void Human_damage_set_prepare(classEMNPC_EX *);
extern "C" void Human_com_damage_set(classEMNPC_EX *, int, int, int, int, int);
extern "C" HIT_WORK * get_hit_work_adr(classHIT *, int);
extern "C" int Emnpc_damage_result_check(classEMNPC_CORE *);

int Em06_damage_result_check(classEMNPC_CORE * pEm)
{
    HIT_WORK * pHit;

    if (pEm->m4c4 && !pEm->m4cd) {
        if (pEm->m248 > 15.0f) {
            damage_start(pEm, -1, 0);
            damage_start(pEm, -1, 0);
            Human_damage_set_prepare((classEMNPC_EX *)pEm);
            Human_com_damage_set((classEMNPC_EX *)pEm, 27, 0, 0, 6, 0);
            pEm->m738 = 0;
        }
    } else {
        pHit = get_hit_work_adr((classHIT *)pEm->mHit, 0);
        if (pHit->m6a > 450) {
            pHit->m6a = 450;
        }
        Emnpc_damage_result_check(pEm);
    }
    return 0;
}

#endif
