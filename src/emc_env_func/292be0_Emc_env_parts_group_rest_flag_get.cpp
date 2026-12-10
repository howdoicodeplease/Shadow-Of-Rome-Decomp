class classEM_CONTROLLER;
int Emc_env_parts_group_rest_flag_get(classEM_CONTROLLER* pCtrl)
{
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        return 0;
    case 1:
        return *(int *)(*(int *)(((char*)pCtrl + 0x640)) + 0x6e8);
    }
    return 0;
}
