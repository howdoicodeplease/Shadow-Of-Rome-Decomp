class classEM_CONTROLLER;
int Emc_env_life_max_get(classEM_CONTROLLER* pCtrl)
{
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        return (int)*(short *)(*(int *)(((char*)pCtrl + 0x640)) + 0x40);
    case 1:
        return (int)*(short *)(*(int *)(((char*)pCtrl + 0x640)) + 0x380);
    }
    return 0;
}
