class classEM_CONTROLLER;
int Emc_env_stolen_info_get(classEM_CONTROLLER* pCtrl)
{
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        return 0;
    case 1:
        return (int)*(char *)(*(int *)(((char*)pCtrl + 0x640)) + 0x773) << 1 |
            (int)*(char *)(*(int *)(((char*)pCtrl + 0x640)) + 0x772);
    }
    return 0;
}
