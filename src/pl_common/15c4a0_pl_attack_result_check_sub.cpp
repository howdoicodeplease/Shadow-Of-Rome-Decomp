// Recovered from pl_common.cpp: pl_attack_result_check_sub at 0x15c4a0, 212 bytes.
// pl_attack_result_check_sub

#ifndef RECOVERED_PL_ATTACK_RESULT_CHECK_SUB_CPP
#define RECOVERED_PL_ATTACK_RESULT_CHECK_SUB_CPP

// pl_attack_result_check_sub  0x15c4a0  (212 bytes)
// Classifies a hit on the player: 0 = none, 1 = strong result, -2 = guarded
// or repelled, -1 = plain hit.

#include "include/vu0.h"

class classPLAYER;

struct HIT_WORK {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x70 - 1];
    unsigned long mAttr1;           // +0x70
    unsigned long mAttr0;           // +0x78
};

int Attack_result_check(unsigned long attr1, unsigned long attr0, unsigned int flag);

int pl_attack_result_check_sub(classPLAYER *pPl, HIT_WORK *pHit)
{
    unsigned long attr1;
    unsigned long attr0;
    int flag;
    int result;

    result = 0;
    if (pHit->mFlag) {
        attr0 = pHit->mAttr0;
        attr1 = pHit->mAttr1;
        if ((attr0 & 0x8000000000000000) && (attr0 & 0x00f0000000000000)) {
            flag = Attack_result_check(attr1, attr0, 0);
            if (flag < 2) {
                if (flag == 0 && !(attr1 & 0x0000100000000000)
                    && ((attr1 & 0x0000000400000000) || !(attr0 & 0x0008000000000000)))
                    result = -1;
                else
                    result = -2;
            } else {
                result = 1;
            }
        }
    }
    return result;
}

#endif
