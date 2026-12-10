// Emc_env_carry_wep_target_lost_check  0x28f4d0  (192 bytes)
// from emc_env_func.cpp
// Emc_env_carry_wep_target_lost_check.  Same shape as the sibling
// Emc_env_sight_target_lost_check but with the target at +0x6a8, the value at
// +0x640, bit 6 (0x40) of +0x708/+0x70a and the extra +0x384 dword compare.
// Case 1 marks the target lost when it is null, its byte at +0 is zero or has
// bit 3 set, or its signed mode at +0x397 is neither 0 nor 3-with-matching
// dword.  When lost, bit 6 of +0x708 raises bit 6 of +0x70a and
// target_unlock(p, 0x40) is called *outside* the mask test.  Always returns 0.

extern "C" void retail_target_unlock__18classEM_CONTROLLERFi(void *, int);

class classEM_CONTROLLER;

class CARRY_TARGET {
public:
    unsigned char m0;
    char pad1[0x384 - 1];
    int m384;
    char pad2[0x397 - 0x388];
    signed char m397;
};

int Emc_env_carry_wep_target_lost_check(classEM_CONTROLLER *pCtrl)
{
    int value;
    CARRY_TARGET *target;
    int found;

    switch (*(signed char *)((char *)pCtrl + 0x63c)) {
    case 0:
        break;
    default:
        break;
    case 1:
        target = *(CARRY_TARGET **)((char *)pCtrl + 0x6a8);
        value = *(int *)((char *)pCtrl + 0x640);
        found = 0;
        if (target == 0) {
            found = 1;
        } else {
            int c = target->m0;
            int mode = target->m397;
            if (c == 0 || ((unsigned char)c & 8) != 0 ||
                (mode != 0 &&
                 (mode != 3 ||
                  target->m384 != value))) {
                found = 1;
            }
        }
        if (found != 0) {
            if ((*(unsigned short *)((char *)pCtrl + 0x708) & 0x40) != 0) {
                *(unsigned short *)((char *)pCtrl + 0x70a) =
                    *(unsigned short *)((char *)pCtrl + 0x70a) | 0x40;
            }
            retail_target_unlock__18classEM_CONTROLLERFi((void *)pCtrl,
                                                         0x40);
        }
        break;
    }
    return 0;
}
