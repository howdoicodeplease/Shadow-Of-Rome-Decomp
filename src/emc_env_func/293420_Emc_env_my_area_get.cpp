class classEM_CONTROLLER;
int Emc_env_my_area_get(classEM_CONTROLLER* pCtrl)
{
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        return *(unsigned int *)(*(int *)(((char*)pCtrl + 0x640)) + 0x44);
    case 1:
        return (unsigned int)*(unsigned short*)0x4be2e8;
    }
    return 0;
}
