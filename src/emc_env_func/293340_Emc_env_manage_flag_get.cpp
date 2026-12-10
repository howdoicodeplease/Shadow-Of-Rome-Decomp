class classEM_CONTROLLER;
unsigned int Emc_env_manage_flag_get(classEM_CONTROLLER* pCtrl)
{
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        return *(unsigned int *)(*(int *)(((char*)pCtrl + 0x640)) + 0xc98);
    case 1:
        return *(unsigned int *)(*(int *)(((char*)pCtrl + 0x640)) + 0x734);
    }
    return 0;
}
