class classEM_CONTROLLER;
int Emc_env_couter_check_count_get(classEM_CONTROLLER* pCtrl)
{
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        return 0;
    case 1:
        return (int)*(char *)(*(int *)(((char*)pCtrl + 0x640)) + 0x72c);
    }
    return 0;
}
