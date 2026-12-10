class classEM_CONTROLLER;
int Emc_env_down_timer_get(classEM_CONTROLLER* pCtrl)
{
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        return 0;
    case 1:
        return (int)*(short *)(*(int *)(((char*)pCtrl + 0x640)) + 0x75a);
    }
    return 0;
}
