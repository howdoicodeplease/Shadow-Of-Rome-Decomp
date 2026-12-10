class classEM_CONTROLLER;
int Emc_env_dir_get(classEM_CONTROLLER* pCtrl)
{
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        return (int)*(short *)(*(int *)(((char*)pCtrl + 0x640)) + 0x60);
    case 1:
        return (int)*(short *)(*(int *)(((char*)pCtrl + 0x640)) + 0xb2);
    }
    return 0;
}
