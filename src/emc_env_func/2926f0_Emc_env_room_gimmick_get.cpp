class classEM_CONTROLLER;
unsigned int Emc_env_room_gimmick_get(classEM_CONTROLLER* pCtrl)
{
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        break;
    case 1:
        return *(unsigned int *)(*(int *)(((char*)pCtrl + 0x640)) + 0x7d8);
    }
    return 0;
}
