class classEM_CONTROLLER;
int Emc_env_set_no_get(classEM_CONTROLLER* pCtrl)
{
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        return (unsigned int)*(unsigned char *)(*(int *)(((char*)pCtrl + 0x640)) + 5);
    case 1:
        return (unsigned int)*(unsigned char *)(*(int *)(((char*)pCtrl + 0x640)) + 5);
    }
    return 0;
}
