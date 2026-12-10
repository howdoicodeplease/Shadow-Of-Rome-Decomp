class classEM_CONTROLLER;
int Emc_env_wep_equip_req_set(classEM_CONTROLLER* pCtrl, int req)
{
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        break;
    case 1:
        *(char *)(*(int *)(((char*)pCtrl + 0x640)) + 0x72f) = (char)req;
        break;
    }
    return 0;
}
