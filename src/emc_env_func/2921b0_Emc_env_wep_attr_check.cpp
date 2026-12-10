extern "C" int retail_flag_bit_test__16classEM_CTRLCODEFlli(void*, long, long, int);

class classEM_CONTROLLER;

int Emc_env_wep_attr_check(classEM_CONTROLLER* pCtrl, int hold, long attr, int cond)
{
    long flag = 0;

    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        break;
    default:
        break;
    case 1:
        {
            int* p = *(int **)(((char*)pCtrl + 0x640));
            int* w = ((int **)(((char*)p + 0x51c)))[hold];
            if (w != 0) {
                flag = *(long *)(((char*)w + 0x4e8));
            }
        }
        if (retail_flag_bit_test__16classEM_CTRLCODEFlli((void*)(pCtrl), (long)(flag), (long)(attr), (int)(cond)) != 0) {
            return 1;
        }
        break;
    }
    return 0;
}
