extern "C" int retail_Dir_diff_get__Fii(int, int);

class classEM_CONTROLLER;
class classWORK_CORE;

int Emc_env_target_dir_diff_calc(classEM_CONTROLLER* pCtrl, classWORK_CORE* pWork)
{
    int sub;

    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        break;
    default:
        break;
    case 1:
        sub = *(int *)(((char*)pCtrl + 0x640));
        if (pWork != 0) {
            return retail_Dir_diff_get__Fii((int)(*(short *)(((char*)sub + 0xb2))),
                                            (int)(*(short *)(((char*)pWork + 0xb2))));
        }
        break;
    }
    return 0;
}
