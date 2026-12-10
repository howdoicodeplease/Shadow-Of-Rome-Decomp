class classEM_CONTROLLER;
int Emc_env_suspicion_level_get(classEM_CONTROLLER* pCtrl)
{
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        return (int)*(char *)(*(int *)(((char*)pCtrl + 0x640)) + 0xcc0);
    case 1:
        return (int)*(char *)(*(int *)(((char*)pCtrl + 0x640)) + 0x75f);
    }
    return 0;
}
