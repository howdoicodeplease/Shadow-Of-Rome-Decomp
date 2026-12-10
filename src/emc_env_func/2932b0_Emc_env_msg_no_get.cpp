class classEM_CONTROLLER;
short Emc_env_msg_no_get(classEM_CONTROLLER* pCtrl)
{
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        return 0;
    case 1:
        return *(short *)(*(int *)(((char*)pCtrl + 0x640)) + 0x758);
    }
    return 0;
}
