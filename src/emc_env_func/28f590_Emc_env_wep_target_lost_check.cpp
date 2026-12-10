// Emc_env_wep_target_lost_check  0x28f590  (216 bytes)  from emc_env_func.cpp
// Emc_env_wep_target_lost_check.  Same shape as the carry-wep sibling but the
// target is at +0x6a4, the mode successes are 0, 6 and 10 (plus 3 with a
// matching +0x384 dword), and bit 1 (0x2) of +0x708/+0x70a is used with
// target_unlock(p, 2).

extern "C" void retail_target_unlock__18classEM_CONTROLLERFi(void *, int);

class classEM_CONTROLLER;

class WEP_TARGET {
public:
    unsigned char m0;
    char pad1[0x384 - 1];
    int m384;
    char pad2[0x397 - 0x388];
    signed char m397;
};

int Emc_env_wep_target_lost_check(classEM_CONTROLLER *pCtrl)
{
    int value;
    WEP_TARGET *target;
    int found;

    switch (*(signed char *)((char *)pCtrl + 0x63c)) {
    case 0:
        break;
    default:
        break;
    case 1:
        value = *(int *)((char *)pCtrl + 0x640);
        target = *(WEP_TARGET **)((char *)pCtrl + 0x6a4);
        found = 0;
        if (target == 0) {
            found = 1;
        } else {
            int c = target->m0;
            int mode = target->m397;
            if (c == 0 || ((unsigned char)c & 8) != 0 ||
                (mode != 0 && mode != 6 && mode != 10 &&
                 (mode != 3 || target->m384 != value))) {
                found = 1;
            }
        }
        if (found != 0) {
            if ((*(unsigned short *)((char *)pCtrl + 0x708) & 0x2) != 0) {
                *(unsigned short *)((char *)pCtrl + 0x70a) =
                    *(unsigned short *)((char *)pCtrl + 0x70a) | 0x2;
            }
            retail_target_unlock__18classEM_CONTROLLERFi((void *)pCtrl, 2);
        }
        break;
    }
    return 0;
}
