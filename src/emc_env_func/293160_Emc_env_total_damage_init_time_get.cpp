class classEM_CONTROLLER;
int Emc_env_total_damage_init_time_get(classEM_CONTROLLER* pCtrl)
{
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        return 0;
    case 1:
        return (int)*(short *)(*(int *)(((char*)pCtrl + 0x640)) + 0x72a);
    }
    return 0;
}
