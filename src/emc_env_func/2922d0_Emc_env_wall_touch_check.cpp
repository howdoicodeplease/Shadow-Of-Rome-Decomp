class classEM_CONTROLLER;
int Emc_env_wall_touch_check(classEM_CONTROLLER* pCtrl)
{
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        break;
    case 1:
        return (unsigned int)(*(int *)(*(int *)(((char*)pCtrl + 0x640)) + 0x4c4) != 0);
    }
    return 0;
}
