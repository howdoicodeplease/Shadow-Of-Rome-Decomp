class classEM_CONTROLLER;
int Emc_env_damage_point_rate_get(classEM_CONTROLLER* pCtrl)
{
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        return 0x100;
    case 1:
        return (int)*(short *)(*(int *)(((char*)pCtrl + 0x640)) + 0x662);
    }
    return 0;
}
