class classEM_CONTROLLER;
int Emc_env_wep_equip_req_check(classEM_CONTROLLER* pCtrl)
{
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        break;
    case 1:
        return (int)*(char *)(*(int *)(((char*)pCtrl + 0x640)) + 0x72f);
    }
    return 0;
}
