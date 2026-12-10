extern "C" int retail_em_mainly_attack_weapon_hold_check__15classEMNPC_COREFP15classEMNPC_CORE(void*, void*);
extern "C" int retail_flag_bit_test__16classEM_CTRLCODEFlli(void*, long, long, int);

class classEM_CONTROLLER;

int Emc_env_attack_wep_check(classEM_CONTROLLER* pCtrl, int idx, int arg2)
{
    switch (*(signed char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        break;
    default:
        break;
    case 1:
        {
            int* sub = *(int **)(((char*)pCtrl + 0x640));
            int hold = retail_em_mainly_attack_weapon_hold_check__15classEMNPC_COREFP15classEMNPC_CORE(
                (void*)(sub), (void*)(sub));
            if (retail_flag_bit_test__16classEM_CTRLCODEFlli(
                    (void*)(pCtrl), (long)(hold), (long)(idx), (int)(arg2)) != 0) {
                return 1;
            }
        }
        break;
    }
    return 0;
}
