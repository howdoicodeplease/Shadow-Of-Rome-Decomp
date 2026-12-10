class classEM_CONTROLLER;
int Emc_env_ctrl_attr_get(classEM_CONTROLLER* pCtrl)
{
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        return *(int *)(*(int *)(((char*)pCtrl + 0x640)) + 0xc60);
    case 1:
        return *(int *)(*(int *)(((char*)pCtrl + 0x640)) + 0x710);
    }
    return 0;
}
