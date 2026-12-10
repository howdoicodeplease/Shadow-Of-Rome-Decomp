class classEM_CONTROLLER;
int Emc_env_map_color_get(classEM_CONTROLLER* pCtrl)
{
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        return (int)*(char *)(*(int *)(((char*)pCtrl + 0x640)) + 0x87);
    case 1:
        return (int)*(char *)(*(int *)(((char*)pCtrl + 0x640)) + 0x4d3);
    }
    return 0;
}
