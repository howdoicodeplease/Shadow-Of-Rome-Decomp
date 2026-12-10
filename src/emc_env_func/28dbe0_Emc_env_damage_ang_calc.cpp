extern "C" int retail_Dir_diff_get__Fii(int, int);

class classEM_CONTROLLER;

int Emc_env_damage_ang_calc(classEM_CONTROLLER* pCtrl)
{
    int sub;

    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        return 0;
    case 1:
    sub = *(int *)(((char*)pCtrl + 0x640));
    return retail_Dir_diff_get__Fii((int)(*(short *)(((char*)sub + 0xb2))),
                                    (int)(*(unsigned short *)(((char*)sub + 0x468)) + 0x800));
    default:
        return 0;
    }
}
