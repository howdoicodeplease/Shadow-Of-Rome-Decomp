#ifndef RECOVERED_C_EMNPC_CORE_EMNPC_DAMAGE_BLOOD_TYPE_GET_CPP
#define RECOVERED_C_EMNPC_CORE_EMNPC_DAMAGE_BLOOD_TYPE_GET_CPP

// Recovered from c_emnpc_core.cpp: Emnpc_damage_blood_type_get at 0x24b2d0,
// 144 bytes.  Maps damage ids 0..25 to a blood type: 1, 2, 3, 3, 3, 4 for
// 0..5, 3 for 15 and 25, -1 otherwise; then forces 0 when bit 32 of the
// 64-bit HIT_WORK field at +0x78 is set.
//
// The switch must list every label 0..25 (empty groups for the -1 entries) so
// MWCC emits the 26-entry jump table at 0x49fbf0; omitting the empty labels
// makes it fall back to a compare chain.  Cases 2/3/4 and 15/25 must repeat the
// assignment per label to reproduce the separate case bodies.

struct HIT_WORK {
    char pad0[0x78];
    unsigned long long m78;
};

extern "C" int Emnpc_damage_blood_type_get__FiP8HIT_WORK(
    int dmg_id, HIT_WORK *pHit_wk)
{
    int blood_type = -1;

    switch (dmg_id) {
    case 0:
        blood_type = 1;
        break;
    case 1:
        blood_type = 2;
        break;
    case 2:
        blood_type = 3;
        break;
    case 3:
        blood_type = 3;
        break;
    case 4:
        blood_type = 3;
        break;
    case 5:
        blood_type = 4;
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
        break;
    case 15:
        blood_type = 3;
        break;
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
        break;
    case 25:
        blood_type = 3;
        break;
    }
    if (pHit_wk->m78 & 0x100000000LL)
        blood_type = 0;
    return blood_type;
}

#endif
