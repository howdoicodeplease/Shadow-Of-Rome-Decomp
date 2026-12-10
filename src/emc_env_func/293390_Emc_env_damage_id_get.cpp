class classEM_CONTROLLER;
int Emc_env_damage_id_get(classEM_CONTROLLER* pCtrl)
{
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        break;
    case 1:
        return (int)*(char *)(*(int *)(((char*)pCtrl + 0x640)) + 0x753);
    }
    return 0;
}
